#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QString>

#include <vector>
#include <string>

#include "../src/Song.h"
#include "RuntimeChart.h" 

class QLabel;
class QLineEdit;
class QComboBox;
class QSpinBox;
class QCheckBox;
class QPushButton;
class QTableWidget;

struct UiBenchmarkRow {
    int datasetSize = 0;
    QString algorithm;
    QString scenario;
    int targetCount = 0;
    double comparisons = 0.0;
    double sortingUs = 0.0;
    double searchUs = 0.0;
};

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    std::vector<Song> songs_;
    std::vector<Song> sortedSongs_;
    QString datasetPath_;
    bool binaryReady_ = false;
    double binarySortTimeUs_ = 0.0;
    std::vector<UiBenchmarkRow> benchmarkRows_;

    QLabel *datasetStatus_ = nullptr;
    QLabel *searchStatus_ = nullptr;
    QLabel *searchDetails_ = nullptr;
    QLineEdit *keywordInput_ = nullptr;
    QComboBox *algorithmCombo_ = nullptr;
    QSpinBox *datasetSizeSpin_ = nullptr;
    QCheckBox *allStandardSizes_ = nullptr;
    QComboBox *scenarioCombo_ = nullptr;
    QTableWidget *benchmarkTable_ = nullptr;
    RuntimeChart *runtimeChart_ = nullptr;

    void buildUi();
    void applyStyle();
    void loadDefaultDataset();
    bool loadDatasetFromPath(const QString &path);
    void browseDataset();
    void performSearch();
    void runUiBenchmark();
    void refreshBenchmarkTable();
    void refreshChart();
    void saveBenchmarkCsv();
    void exportChartImage();
};

#endif
