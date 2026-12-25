#include "MainWindow.h"
#include "../src/Dataset.h"
#include "../src/SearchStrategy.h"
#include "../src/LinearSearch.h"
#include "../src/BinarySearch.h"
#include "../src/MergeSort.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include <QTabWidget>
#include <QFrame>
#include <QAbstractItemView>
#include <QDateTime>
#include <QDesktopServices>
#include <QUrl>
#include <QStatusBar>
#include <QCoreApplication>
#include <QScrollArea>

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <random>
#include <limits>
#include <numeric>

using namespace std;
using namespace std::chrono;

namespace {

struct LocalMeasurement {
    double comparisons = 0.0;
    double averageTimeUs = 0.0;
};

vector<Song> makeSample(const vector<Song> &source,
                        int count,
                        mt19937 &rng) {
    vector<Song> sample;
    sample.reserve(static_cast<size_t>(count));

    if (count <= static_cast<int>(source.size())) {
        vector<size_t> indices(source.size());
        iota(indices.begin(), indices.end(), 0);
        shuffle(indices.begin(), indices.end(), rng);

        for (int i = 0; i < count; ++i) {
            sample.push_back(source[indices[static_cast<size_t>(i)]]);
        }
    } else {
        uniform_int_distribution<size_t> distribution(0, source.size() - 1);
        for (int i = 0; i < count; ++i) {
            sample.push_back(source[distribution(rng)]);
        }
    }

    return sample;
}

vector<string> makeAverageTargets(const vector<Song> &data) {
    vector<string> targets;
    if (data.empty()) return targets;

    const int count = min(30, static_cast<int>(data.size()));
    targets.reserve(static_cast<size_t>(count));

    for (int i = 0; i < count; ++i) {
        int index = 0;
        if (count > 1) {
            index = i * static_cast<int>(data.size() - 1) / (count - 1);
        }
        targets.push_back(data[static_cast<size_t>(index)].track_name);
    }

    return targets;
}

string makeMissingTarget(const vector<Song> &data) {
    string target = "__SPOTIFY_BENCHMARK_NOT_FOUND__";
    bool exists = true;

    while (exists) {
        exists = false;
        for (const Song &song : data) {
            if (song.track_name == target) {
                target += "_X";
                exists = true;
                break;
            }
        }
    }

    return target;
}

LocalMeasurement measureSearch(SearchStrategy &strategy,
                               vector<Song> &data,
                               const vector<string> &targets) {
    if (targets.empty()) return {};

    double totalComparisons = 0.0;

    // Hitung perbandingan di luar interval pengukuran waktu.
    for (const string &target : targets) {
        SearchResult result = strategy.search(data, target);
        totalComparisons += result.comparisons;
    }

    // Warm-up.
    volatile long long sink = 0;
    for (const string &target : targets) {
        SearchResult result = strategy.search(data, target);
        sink = sink + result.index + result.comparisons;
    }

    long long calls = 0;
    const auto start = steady_clock::now();

    do {
        for (const string &target : targets) {
            SearchResult result = strategy.search(data, target);
            sink = sink + result.index + result.comparisons;
            ++calls;
        }
    } while (duration<double, milli>(steady_clock::now() - start).count() < 50.0);

    const auto finish = steady_clock::now();
    const double elapsedUs = duration<double, micro>(finish - start).count();

    return {
        totalComparisons / static_cast<double>(targets.size()),
        elapsedUs / static_cast<double>(calls)
    };
}

QString csvField(const QString &value) {
    QString escaped = value;
    escaped.replace("\"", "\"\"");
    return "\"" + escaped + "\"";
}

QLabel *makeMutedLabel(const QString &text) {
    auto *label = new QLabel(text);
    label->setObjectName("mutedLabel");
    return label;
}

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("Pencarian Lagu");
    resize(1180, 820);
    setMinimumSize(980, 700);

    buildUi();
    applyStyle();
    loadDefaultDataset();
}

void MainWindow::buildUi() {
    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(24, 20, 24, 18);
    root->setSpacing(16);

    auto *header = new QHBoxLayout();
    auto *titleBox = new QVBoxLayout();
    auto *title = new QLabel("Pencarian Lagu");
    title->setObjectName("pageTitle");
    auto *subtitle = makeMutedLabel(
        "Perbandingan Linear Search dan Binary Search pada dataset Spotify"
    );
    titleBox->addWidget(title);
    titleBox->addWidget(subtitle);

    header->addLayout(titleBox);
    header->addStretch();
    root->addLayout(header);

    auto *statusCard = new QFrame();
    statusCard->setObjectName("statusCard");
    auto *statusLayout = new QHBoxLayout(statusCard);
    statusLayout->setContentsMargins(14, 10, 14, 10);
    auto *statusTitle = new QLabel("DATASET");
    statusTitle->setObjectName("eyebrow");
    datasetStatus_ = new QLabel("Belum ada dataset yang dimuat");
    datasetStatus_->setObjectName("datasetStatus");
    statusLayout->addWidget(statusTitle);
    statusLayout->addSpacing(12);
    statusLayout->addWidget(datasetStatus_, 1);
    root->addWidget(statusCard);

    auto *tabs = new QTabWidget();
    tabs->setDocumentMode(true);
    root->addWidget(tabs, 1);

    // Search tab.
    auto *searchTab = new QWidget();
    auto *searchLayout = new QVBoxLayout(searchTab);
    searchLayout->setContentsMargins(4, 16, 4, 4);
    searchLayout->setSpacing(14);

    auto *searchCard = new QGroupBox("Pencarian Lagu");
    auto *searchForm = new QGridLayout(searchCard);
    searchForm->setHorizontalSpacing(12);
    searchForm->setVerticalSpacing(12);

    searchForm->addWidget(makeMutedLabel("Algoritma pencarian"), 0, 0);
    algorithmCombo_ = new QComboBox();
    algorithmCombo_->addItem("Linear Search (Iteratif)");
    algorithmCombo_->addItem("Binary Search (Rekursif)");
    searchForm->addWidget(algorithmCombo_, 0, 1, 1, 2);

    searchForm->addWidget(makeMutedLabel("Judul lagu"), 1, 0);
    keywordInput_ = new QLineEdit();
    keywordInput_->setPlaceholderText("Contoh: Blinding Lights");
    searchForm->addWidget(keywordInput_, 1, 1, 1, 2);

    auto *searchButton = new QPushButton("Cari Lagu");
    searchButton->setObjectName("primaryButton");
    searchForm->addWidget(searchButton, 2, 1, 1, 2);
    connect(searchButton, &QPushButton::clicked,
            this, [this]() { performSearch(); });
    connect(keywordInput_, &QLineEdit::returnPressed,
            this, [this]() { performSearch(); });

    searchLayout->addWidget(searchCard);

    auto *resultCard = new QGroupBox("Hasil Pencarian");
    auto *resultLayout = new QVBoxLayout(resultCard);
    searchStatus_ = new QLabel("Masukkan judul lagu, lalu klik Cari Lagu.");
    searchStatus_->setObjectName("resultTitle");
    searchDetails_ = new QLabel(
        "Informasi lagu, jumlah perbandingan, dan running time akan tampil di sini."
    );
    searchDetails_->setObjectName("resultDetails");
    searchDetails_->setWordWrap(true);
    resultLayout->addWidget(searchStatus_);
    resultLayout->addWidget(searchDetails_);
    searchLayout->addWidget(resultCard);

    auto *note = makeMutedLabel(
        "Catatan: Binary Search mengurutkan dataset menggunakan Merge Sort "
        "sebelum pencarian pertama."
    );
    note->setWordWrap(true);
    searchLayout->addWidget(note);
    searchLayout->addStretch();

    tabs->addTab(searchTab, "Pencarian Lagu");

    // Benchmark tab.
    auto *benchmarkTab = new QWidget();
    auto *benchmarkLayout = new QVBoxLayout(benchmarkTab);
    benchmarkLayout->setContentsMargins(4, 16, 4, 8);
    benchmarkLayout->setSpacing(12);

    auto *controlsCard = new QGroupBox("Pengaturan Benchmark");
    auto *controls = new QGridLayout(controlsCard);
    controls->setHorizontalSpacing(12);
    controls->setVerticalSpacing(10);

    allStandardSizes_ = new QCheckBox(
        "Uji semua ukuran standar (100, 500, 1.000, 5.000, 10.000, 114.000)"
    );
    allStandardSizes_->setChecked(true);
    controls->addWidget(allStandardSizes_, 0, 0, 1, 3);

    controls->addWidget(makeMutedLabel("Ukuran input khusus"), 1, 0);
    datasetSizeSpin_ = new QSpinBox();
    datasetSizeSpin_->setRange(1, 1000000);
    datasetSizeSpin_->setValue(1000);
    datasetSizeSpin_->setSuffix(" lagu");
    datasetSizeSpin_->setEnabled(false);
    controls->addWidget(datasetSizeSpin_, 1, 1);

    allStandardSizes_->setToolTip(
        "Centang untuk menguji seluruh ukuran standar. Hapus centang untuk memilih satu ukuran khusus."
    );
    connect(allStandardSizes_, &QCheckBox::toggled,
            datasetSizeSpin_, &QSpinBox::setDisabled);

    auto *runButton = new QPushButton("Jalankan Benchmark");
    runButton->setObjectName("primaryButton");
    controls->addWidget(runButton, 1, 2);
    connect(runButton, &QPushButton::clicked,
            this, [this]() { runUiBenchmark(); });

    benchmarkLayout->addWidget(controlsCard);

    auto *tableCard = new QGroupBox("Tabel Perbandingan Runtime");
    auto *tableLayout = new QVBoxLayout(tableCard);
    tableLayout->setContentsMargins(12, 16, 12, 12);

    benchmarkTable_ = new QTableWidget(0, 7);
    benchmarkTable_->setHorizontalHeaderLabels({
        "Ukuran data", "Algoritma", "Skenario",
        "Perbandingan", "Sorting (µs)", "Search (µs)", "Total awal (µs)"
    });
    benchmarkTable_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    benchmarkTable_->verticalHeader()->setVisible(false);
    benchmarkTable_->verticalHeader()->setDefaultSectionSize(32);
    benchmarkTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    benchmarkTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    benchmarkTable_->setAlternatingRowColors(true);
    benchmarkTable_->setFixedHeight(
        benchmarkTable_->horizontalHeader()->sizeHint().height()
        + benchmarkTable_->verticalHeader()->defaultSectionSize() * 6
        + 2
    );
    benchmarkTable_->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    tableLayout->addWidget(benchmarkTable_);
    benchmarkLayout->addWidget(tableCard, 3);

    auto *chartCard = new QGroupBox("Grafik Running Time");
    auto *chartLayout = new QVBoxLayout(chartCard);
    chartLayout->setContentsMargins(12, 16, 12, 12);
    chartLayout->setSpacing(10);

    auto *chartControls = new QHBoxLayout();
    chartControls->addWidget(makeMutedLabel("Skenario grafik:"));
    scenarioCombo_ = new QComboBox();
    scenarioCombo_->addItems({"Best Case", "Average Case", "Worst Case"});
    scenarioCombo_->setMinimumWidth(140);
    chartControls->addWidget(scenarioCombo_);
    chartControls->addStretch();

    auto *exportButton = new QPushButton("Ekspor Grafik PNG");
    exportButton->setObjectName("secondaryButton");
    chartControls->addWidget(exportButton);
    connect(exportButton, &QPushButton::clicked,
            this, [this]() { exportChartImage(); });
    connect(scenarioCombo_, &QComboBox::currentTextChanged,
            this, [this]() { refreshChart(); });

    chartLayout->addLayout(chartControls);
    runtimeChart_ = new RuntimeChart();
    runtimeChart_->setMinimumHeight(240);
    chartLayout->addWidget(runtimeChart_, 1);
    benchmarkLayout->addWidget(chartCard, 3);

    auto *benchmarkScroll = new QScrollArea();
    benchmarkScroll->setWidgetResizable(true);
    benchmarkScroll->setFrameShape(QFrame::NoFrame);
    benchmarkScroll->setWidget(benchmarkTab);

    tabs->addTab(benchmarkScroll, "Benchmark & Grafik");

    setCentralWidget(central);
    statusBar()->showMessage("Siap. Muat dataset CSV untuk mulai.");
}

void MainWindow::applyStyle() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background: #f4f6fa;
            color: #192333;
            font-family: "Montserrat";
            font-size: 10pt;
        }
        QLabel, QCheckBox {
            background: transparent;
        }
        QLabel#pageTitle {
            color: #142033;
            font-size: 23pt;
            font-weight: 700;
        }
        QLabel#mutedLabel {
            color: #718096;
            font-size: 9pt;
        }
        QLabel#eyebrow {
            color: #64748b;
            font-size: 8pt;
            font-weight: 700;
            letter-spacing: 1px;
        }
        QLabel#datasetStatus {
            color: #1d4ed8;
            font-weight: 600;
        }
        QFrame#statusCard, QGroupBox {
            background: #ffffff;
            border: 1px solid #e2e8f0;
            border-radius: 12px;
        }
        QGroupBox {
            margin-top: 12px;
            padding: 18px 14px 14px 14px;
            font-weight: 700;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 14px;
            padding: 0 6px;
            color: #26364b;
        }
        QLineEdit, QComboBox, QSpinBox {
            background: #ffffff;
            border: 1px solid #d6deea;
            border-radius: 7px;
            padding: 9px 10px;
            min-height: 20px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus {
            border: 1px solid #2563eb;
        }
        QPushButton {
            border: 0;
            border-radius: 7px;
            padding: 9px 15px;
            font-weight: 600;
        }
        QPushButton#primaryButton {
            background: #2563eb;
            color: white;
        }
        QPushButton#primaryButton:hover {
            background: #1d4ed8;
        }
        QPushButton#secondaryButton {
            background: #eff6ff;
            color: #1d4ed8;
            border: 1px solid #bfdbfe;
        }
        QPushButton#secondaryButton:hover {
            background: #dbeafe;
        }
        QLabel#resultTitle {
            font-size: 14pt;
            font-weight: 700;
            color: #1d4ed8;
        }
        QLabel#resultDetails {
            background: #f8fafc;
            border: 1px solid #e8edf3;
            border-radius: 8px;
            padding: 14px;
            line-height: 1.5;
        }
        QTabWidget::pane {
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            background: #f4f6fa;
        }
        QTabBar::tab {
            background: #e9edf4;
            color: #596579;
            padding: 10px 20px;
            margin-right: 5px;
            border-top-left-radius: 7px;
            border-top-right-radius: 7px;
        }
        QTabBar::tab:selected {
            background: #ffffff;
            color: #1d4ed8;
            font-weight: 700;
        }
        QTableWidget {
            background: white;
            alternate-background-color: #f7f9fc;
            border: 1px solid #e5eaf1;
            border-radius: 7px;
            gridline-color: #edf1f5;
        }
        QTableWidget::item {
            padding: 4px 8px;
        }
        QHeaderView::section {
            background: #eef3f7;
            color: #425168;
            padding: 8px 6px;
            border: 0;
            border-bottom: 1px solid #e2e8f0;
            font-weight: 700;
        }
        QCheckBox { color: #39475c; spacing: 8px; }
        QStatusBar { background: #edf1f6; color: #5c687a; }
    )");
}

void MainWindow::loadDefaultDataset() {
    QString datasetPath = QDir::current().filePath(
        "dataset/dataset.csv"
    );

    if (!QFileInfo::exists(datasetPath)) {
        datasetPath = QCoreApplication::applicationDirPath()
            + "/../dataset/dataset.csv";
    }

    if (QFileInfo::exists(datasetPath)) {
        loadDatasetFromPath(datasetPath);
    } else {
        datasetStatus_->setText("Dataset tidak ditemukan!");
        statusBar()->showMessage(
            "Letakkan dataset.csv di folder dataset."
        );

        QMessageBox::warning(
            this,
            "Dataset Tidak Ditemukan",
            "File dataset.csv tidak ditemukan.\n"
            "Pastikan file berada di folder dataset."
        );
    }
}

bool MainWindow::loadDatasetFromPath(const QString &path) {
    vector<Song> loaded;
    string errorMessage;

    if (!loadDataset(path.toStdString(), loaded, errorMessage)) {
        QMessageBox::critical(
            this,
            "Gagal Membaca Dataset",
            QString::fromStdString(errorMessage)
        );
        return false;
    }

    songs_ = std::move(loaded);
    sortedSongs_.clear();
    binaryReady_ = false;
    binarySortTimeUs_ = 0.0;
    datasetPath_ = QFileInfo(path).absoluteFilePath();

    datasetStatus_->setText(
        QString("%1 lagu dimuat • %2")
            .arg(songs_.size())
            .arg(QFileInfo(datasetPath_).fileName())
    );

    datasetSizeSpin_->setMaximum(1000000);
    datasetSizeSpin_->setValue(qMin(1000, static_cast<int>(songs_.size())));

    statusBar()->showMessage("Dataset berhasil dimuat.");
    return true;
}

void MainWindow::browseDataset() {
    const QString path = QFileDialog::getOpenFileName(
        this,
        "Pilih Spotify Tracks Dataset",
        QDir::currentPath(),
        "CSV files (*.csv)"
    );

    if (!path.isEmpty()) {
        loadDatasetFromPath(path);
    }
}

void MainWindow::performSearch() {
    if (songs_.empty()) {
        QMessageBox::warning(this, "Dataset Belum Dimuat",
                             "Pastikan file dataset.csv tersedia di folder dataset.");
        return;
    }

    const QString keyword = keywordInput_->text().trimmed();
    if (keyword.isEmpty()) {
        QMessageBox::information(this, "Input Kosong",
                                 "Masukkan judul lagu yang ingin dicari.");
        return;
    }

    LinearSearch linear;
    BinarySearch binary;
    SearchStrategy *strategy = nullptr;
    vector<Song> *activeData = nullptr;
    QString algorithmName;
    double sortTime = 0.0;

    if (algorithmCombo_->currentIndex() == 0) {
        strategy = &linear;
        activeData = &songs_;
        algorithmName = "Linear Search (Iteratif)";
    } else {
        strategy = &binary;

        if (!binaryReady_) {
            sortedSongs_ = songs_;
            const auto sortStart = steady_clock::now();
            mergeSort(sortedSongs_);
            const auto sortEnd = steady_clock::now();
            binarySortTimeUs_ = duration<double, micro>(sortEnd - sortStart).count();
            binaryReady_ = true;
        }

        activeData = &sortedSongs_;
        sortTime = binarySortTimeUs_;
        algorithmName = "Binary Search (Rekursif)";
    }

    const auto start = steady_clock::now();
    const SearchResult result = strategy->search(*activeData, keyword.toStdString());
    const auto finish = steady_clock::now();
    const double searchTime = duration<double, micro>(finish - start).count();

    if (result.index >= 0 && result.index < static_cast<int>(activeData->size())) {
        const Song &song = (*activeData)[static_cast<size_t>(result.index)];
        searchStatus_->setText("Lagu ditemukan");
        searchDetails_->setText(
            "<b>Algoritma:</b> " + algorithmName.toHtmlEscaped() + "<br>" +
            "<b>Judul:</b> " + QString::fromStdString(song.track_name).toHtmlEscaped() + "<br>" +
            "<b>Album:</b> " + QString::fromStdString(song.album_name).toHtmlEscaped() + "<br>" +
            "<b>Artis:</b> " + QString::fromStdString(song.artists).toHtmlEscaped() + "<br><br>" +
            "<b>Jumlah perbandingan:</b> " + QString::number(result.comparisons) + "<br>" +
            "<b>Waktu pencarian:</b> " + QString::number(searchTime, 'f', 3) + " µs<br>" +
            (algorithmCombo_->currentIndex() == 1
                ? "<b>Waktu sorting awal:</b> " + QString::number(sortTime, 'f', 3) + " µs"
                : "<b>Waktu sorting:</b> Tidak diperlukan")
        );
    } else {
        searchStatus_->setText("Lagu tidak ditemukan");
        searchDetails_->setText(
            "<b>Algoritma:</b> " + algorithmName.toHtmlEscaped() + "<br>" +
            "<b>Kata kunci:</b> " + keyword.toHtmlEscaped() + "<br><br>" +
            "<b>Jumlah perbandingan:</b> " + QString::number(result.comparisons) + "<br>" +
            "<b>Waktu pencarian:</b> " + QString::number(searchTime, 'f', 3) + " µs"
        );
    }

    statusBar()->showMessage("Pencarian selesai.");
}

void MainWindow::runUiBenchmark() {
    if (songs_.empty()) {
        QMessageBox::warning(this, "Dataset Belum Ada",
                             "Pilih file CSV terlebih dahulu.");
        return;
    }

    vector<int> sizes;
    if (allStandardSizes_->isChecked()) {
        sizes = {100, 500, 1000, 5000, 10000, 114000};
    } else {
        sizes = {datasetSizeSpin_->value()};
    }

    benchmarkRows_.clear();
    benchmarkTable_->setRowCount(0);

    LinearSearch linear;
    BinarySearch binary;
    mt19937 rng(20261224);

    statusBar()->showMessage("Benchmark sedang berjalan...");
    setCursor(Qt::WaitCursor);

    for (int n : sizes) {
        vector<Song> sample = makeSample(songs_, n, rng);
        vector<Song> sorted = sample;

        const auto sortStart = steady_clock::now();
        mergeSort(sorted);
        const auto sortEnd = steady_clock::now();
        const double sortingUs = duration<double, micro>(sortEnd - sortStart).count();

        const vector<string> linearBest = {sample.front().track_name};
        const vector<string> binaryBest = {sorted[static_cast<size_t>((n - 1) / 2)].track_name};
        const vector<string> averageTargets = makeAverageTargets(sample);
        const vector<string> worstTargets = {makeMissingTarget(sample)};

        struct ScenarioInput {
            QString name;
            vector<string> targets;
        };

        const vector<ScenarioInput> linearScenarios = {
            {"Best Case", linearBest},
            {"Average Case", averageTargets},
            {"Worst Case", worstTargets}
        };

        const vector<ScenarioInput> binaryScenarios = {
            {"Best Case", binaryBest},
            {"Average Case", averageTargets},
            {"Worst Case", worstTargets}
        };

        auto appendRow = [&](const QString &algorithmName,
                             SearchStrategy &strategy,
                             vector<Song> &activeData,
                             const ScenarioInput &scenario,
                             double sortCost) {
            LocalMeasurement measured = measureSearch(
                strategy, activeData, scenario.targets
            );

            UiBenchmarkRow row;
            row.datasetSize = n;
            row.algorithm = algorithmName;
            row.scenario = scenario.name;
            row.targetCount = static_cast<int>(scenario.targets.size());
            row.comparisons = measured.comparisons;
            row.sortingUs = sortCost;
            row.searchUs = measured.averageTimeUs;
            benchmarkRows_.push_back(row);
        };

        for (const ScenarioInput &scenario : linearScenarios) {
            appendRow("Linear", linear, sample, scenario, 0.0);
        }

        for (const ScenarioInput &scenario : binaryScenarios) {
            appendRow("Binary", binary, sorted, scenario, sortingUs);
        }
    }

    unsetCursor();

    refreshBenchmarkTable();
    refreshChart();
    saveBenchmarkCsv();

    statusBar()->showMessage(
        QString("Benchmark selesai: %1 baris hasil disimpan ke results/benchmark.csv")
            .arg(benchmarkRows_.size())
    );

    QMessageBox::information(
        this,
        "Benchmark Selesai",
        "Pengujian selesai. Tabel dan grafik telah diperbarui.\n\n"
        "Hasil CSV: results/benchmark.csv"
    );
}

void MainWindow::refreshBenchmarkTable() {
    benchmarkTable_->setRowCount(static_cast<int>(benchmarkRows_.size()));

    for (int rowIndex = 0; rowIndex < static_cast<int>(benchmarkRows_.size()); ++rowIndex) {
        const UiBenchmarkRow &row = benchmarkRows_[static_cast<size_t>(rowIndex)];
        const double total = row.sortingUs + row.searchUs;

        const QStringList values = {
            QString::number(row.datasetSize),
            row.algorithm,
            row.scenario,
            QString::number(row.comparisons, 'f', 2),
            QString::number(row.sortingUs, 'f', 3),
            QString::number(row.searchUs, 'f', 3),
            QString::number(total, 'f', 3)
        };

        for (int column = 0; column < values.size(); ++column) {
            auto *item = new QTableWidgetItem(values[column]);
            if (column == 0 || column >= 3) {
                item->setTextAlignment(Qt::AlignCenter);
            }
            benchmarkTable_->setItem(rowIndex, column, item);
        }
    }
}

void MainWindow::refreshChart() {
    QVector<RuntimePoint> points;
    const QString selectedScenario = scenarioCombo_->currentText();

    for (const UiBenchmarkRow &row : benchmarkRows_) {
        if (row.algorithm != "Linear" || row.scenario != selectedScenario) {
            continue;
        }

        RuntimePoint point;
        point.datasetSize = row.datasetSize;
        point.linearUs = row.searchUs;

        for (const UiBenchmarkRow &other : benchmarkRows_) {
            if (other.datasetSize == row.datasetSize &&
                other.algorithm == "Binary" &&
                other.scenario == selectedScenario) {
                point.binaryUs = other.searchUs;
                break;
            }
        }

        points.push_back(point);
    }

    runtimeChart_->setPoints(points, selectedScenario);
}

void MainWindow::saveBenchmarkCsv() {
    QDir().mkpath("results");
    ofstream file("results/benchmark.csv");

    if (!file.is_open()) {
        QMessageBox::warning(this, "CSV Tidak Tersimpan",
                             "Tidak dapat membuat results/benchmark.csv.");
        return;
    }

    file << "dataset size,algorithm,scenario,target count,"
         << "avg comparisons,sorting time us,search time us,"
         << "sort plus one search us\n";

    file << fixed << setprecision(4);
    for (const UiBenchmarkRow &row : benchmarkRows_) {
        const double total = row.sortingUs + row.searchUs;

        file << row.datasetSize << ","
             << row.algorithm.toStdString() << ","
             << csvField(row.scenario).toStdString() << ","
             << row.targetCount << ","
             << row.comparisons << ","
             << row.sortingUs << ","
             << row.searchUs << ","
             << total << "\n";
    }
}

void MainWindow::exportChartImage() {
    const QString path = QFileDialog::getSaveFileName(
        this,
        "Simpan Grafik",
        QDir::current().filePath("results/grafik-runtime.png"),
        "PNG Image (*.png)"
    );

    if (path.isEmpty()) return;

    QDir().mkpath(QFileInfo(path).absolutePath());
    if (!runtimeChart_->grab().save(path, "PNG")) {
        QMessageBox::warning(this, "Gagal Ekspor",
                             "Grafik tidak berhasil disimpan.");
        return;
    }

    QMessageBox::information(this, "Grafik Tersimpan",
                             "Grafik berhasil disimpan ke:\n" + path);
}