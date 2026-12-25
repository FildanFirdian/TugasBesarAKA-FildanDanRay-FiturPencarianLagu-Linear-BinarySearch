#include "Benchmark.h"
#include "SearchStrategy.h"
#include "LinearSearch.h"
#include "BinarySearch.h"
#include "Mergesort.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <random>
#include <limits>
#include <cstddef>

using namespace std;
using namespace chrono;

// Menampung hasil benchmark
struct BenchmarkRow {
    int datasetSize;
    string algorithm;
    string scenario;
    int targetCount;
    bool allFound;
    double comparisons;
    double sortingTime;
    double searchTime;
};

struct Measurement {
    double comparisons;
    double searchTime;
    bool allFound;
};

// Mencegah hasil pencarian diabaikan compiler
volatile long long benchmarkSink = 0;


// ======================================
// MEMBUAT SAMPEL DATASET
// ======================================

vector<Song> makeSample(
    const vector<Song>& source,
    int n,
    mt19937& rng
) {
    vector<Song> sample;
    sample.reserve(n);

    // Sampling tanpa pengembalian
    if (n <= static_cast<int>(source.size())) {

        vector<size_t> indices(source.size());

        for (size_t i = 0; i < indices.size(); i++) {
            indices[i] = i;
        }

        // Fisher-Yates sebagian
        for (int i = 0; i < n; i++) {

            uniform_int_distribution<size_t> dist(
                i,
                indices.size() - 1
            );

            size_t j = dist(rng);

            size_t temp = indices[i];
            indices[i] = indices[j];
            indices[j] = temp;

            sample.push_back(source[indices[i]]);
        }
    }

    // Bootstrap jika ukuran input melebihi dataset asli
    else {

        uniform_int_distribution<size_t> dist(
            0,
            source.size() - 1
        );

        for (int i = 0; i < n; i++) {
            sample.push_back(source[dist(rng)]);
        }
    }

    return sample;
}


// ======================================
// MENENTUKAN TARGET PENCARIAN
// ======================================

// Mengambil maksimal 30 judul sebagai sampel average case
vector<string> buildAverageTargets(
    const vector<Song>& data
) {
    vector<string> targets;

    int count = data.size() < 30
        ? static_cast<int>(data.size())
        : 30;

    for (int i = 0; i < count; i++) {

        int index = 0;

        if (count > 1) {
            index = i * (data.size() - 1) / (count - 1);
        }

        targets.push_back(data[index].track_name);
    }

    return targets;
}


// Membuat judul yang dipastikan tidak ada dalam sampel
string makeMissingTarget(const vector<Song>& data) {

    string keyword = "__BENCHMARK_NOT_FOUND__";
    bool exists = true;

    while (exists) {

        exists = false;

        for (size_t i = 0; i < data.size(); i++) {

            if (data[i].track_name == keyword) {

                exists = true;
                keyword += "_X";
                break;
            }
        }
    }

    return keyword;
}


// ======================================
// MENGUKUR PERFORMA PENCARIAN
// ======================================

Measurement measureSearch(
    SearchStrategy& strategy,
    vector<Song>& data,
    vector<string>& targets
) {
    if (targets.empty()) {
        return {0, 0, false};
    }

    double totalComparisons = 0;
    bool allFound = true;

    // Menghitung jumlah perbandingan
    // di luar pengukuran waktu
    for (size_t i = 0; i < targets.size(); i++) {

        SearchResult result =
            strategy.search(data, targets[i]);

        totalComparisons += result.comparisons;

        if (result.index == -1) {
            allFound = false;
        }
    }

    // Warm-up
    for (size_t i = 0; i < targets.size(); i++) {

        SearchResult result =
            strategy.search(data, targets[i]);

        benchmarkSink =
            benchmarkSink + result.index + result.comparisons;
    }

    // Mengukur runtime minimal 50 ms
    long long totalCalls = 0;

    auto start = steady_clock::now();

    do {

        for (size_t i = 0; i < targets.size(); i++) {

            SearchResult result =
                strategy.search(data, targets[i]);

            benchmarkSink =
                benchmarkSink + result.index + result.comparisons;

            totalCalls++;
        }

    } while (
        duration_cast<milliseconds>(
            steady_clock::now() - start
        ).count() < 50
    );

    auto end = steady_clock::now();

    double elapsed =
        duration<double, micro>(end - start).count();

    double averageTime = elapsed / totalCalls;

    return {
        totalComparisons / targets.size(),
        averageTime,
        allFound
    };
}


// ======================================
// MEMILIH UKURAN INPUT
// ======================================

// Mengurutkan ukuran input secara manual
// agar grafik mengikuti urutan angka.
void sortSizes(vector<int>& sizes) {

    for (size_t i = 1; i < sizes.size(); i++) {

        int key = sizes[i];
        int j = static_cast<int>(i) - 1;

        while (j >= 0 && sizes[j] > key) {
            sizes[j + 1] = sizes[j];
            j--;
        }

        sizes[j + 1] = key;
    }
}


bool chooseInputSizes(vector<int>& sizes) {

    int mode;

    cout << "\n===== PILIH UKURAN DATASET =====" << endl;
    cout << "1. Semua ukuran standar" << endl;
    cout << "2. Ukuran khusus" << endl;

    cout << "Pilihan: ";

    if (!(cin >> mode)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    if (mode == 1) {

        int standardSizes[] = {
            100, 500, 1000, 5000, 10000, 114000
        };

        for (int i = 0; i < 6; i++) {
            sizes.push_back(standardSizes[i]);
        }
    }

    else if (mode == 2) {

        int count;

        cout << "Berapa ukuran input yang ingin diuji? ";
        if (!(cin >> count)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return false;
        }

        if (count < 1 || count > 20) {
            cout << "Jumlah ukuran harus 1 sampai 20!" << endl;
            return false;
        }

        for (int i = 0; i < count; i++) {

            int n;

            cout << "Ukuran ke-" << i + 1 << ": ";

            if (!(cin >> n)) {
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );
                return false;
            }

            if (n < 1 || n > 1000000) {
                cout << "Ukuran tidak valid!" << endl;
                return false;
            }

            bool duplicate = false;

            for (size_t j = 0; j < sizes.size(); j++) {
                if (sizes[j] == n) {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate) {
                sizes.push_back(n);
            }
        }
    }

    else {
        cout << "Pilihan tidak valid!" << endl;
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    sortSizes(sizes);

    return !sizes.empty();
}


// ======================================
// MENAMBAHKAN HASIL BENCHMARK
// ======================================

void addBenchmarkResult(
    vector<BenchmarkRow>& rows,
    int n,
    string algorithm,
    string scenario,
    SearchStrategy& strategy,
    vector<Song>& data,
    vector<string>& targets,
    double sortingTime
) {

    Measurement result = measureSearch(
        strategy,
        data,
        targets
    );

    BenchmarkRow row;

    row.datasetSize = n;
    row.algorithm = algorithm;
    row.scenario = scenario;
    row.targetCount = static_cast<int>(targets.size());
    row.allFound = result.allFound;
    row.comparisons = result.comparisons;
    row.sortingTime = sortingTime;
    row.searchTime = result.searchTime;

    rows.push_back(row);
}


// ======================================
// MENAMPILKAN TABEL
// ======================================

void displayBenchmarkTable(
    const vector<BenchmarkRow>& rows
) {

    cout << "\n===== TABEL HASIL BENCHMARK =====\n\n";

    cout << left
         << setw(12) << "Dataset"
         << setw(12) << "Algoritma"
         << setw(16) << "Skenario"
         << setw(15) << "Perbandingan"
         << setw(15) << "Sorting(us)"
         << setw(15) << "Search(us)"
         << endl;

    cout << string(85, '-') << endl;

    cout << fixed << setprecision(2);

    for (size_t i = 0; i < rows.size(); i++) {

        cout << left
             << setw(12) << rows[i].datasetSize
             << setw(12) << rows[i].algorithm
             << setw(16) << rows[i].scenario
             << setw(15) << rows[i].comparisons
             << setw(15) << rows[i].sortingTime
             << setw(15) << rows[i].searchTime
             << endl;
    }
}


// ======================================
// MENYIMPAN BENCHMARK KE CSV
// ======================================

bool saveBenchmarkCSV(
    const vector<BenchmarkRow>& rows
) {

    ofstream file("results/benchmark.csv");

    if (!file.is_open()) {
        cout << "Gagal membuat results/benchmark.csv!" << endl;
        cout << "Pastikan folder results sudah tersedia." << endl;
        return false;
    }

    file << "dataset_size,algorithm,scenario,"
         << "target_count,all_found,avg_comparisons,"
         << "sorting_time_us,search_time_us,"
         << "sort_plus_one_search_us\n";

    file << fixed << setprecision(4);

    for (size_t i = 0; i < rows.size(); i++) {

        double totalTime =
            rows[i].sortingTime + rows[i].searchTime;

        file << rows[i].datasetSize << ","
             << rows[i].algorithm << ","
             << rows[i].scenario << ","
             << rows[i].targetCount << ","
             << (rows[i].allFound ? "true" : "false") << ","
             << rows[i].comparisons << ","
             << rows[i].sortingTime << ","
             << rows[i].searchTime << ","
             << totalTime << "\n";
    }

    file.close();

    return true;
}


// ======================================
// MENAMPILKAN GRAFIK ASCII
    // ======================================

void displayAsciiGraph(
    const vector<BenchmarkRow>& rows,
    string scenario
) {

    double maximum = 0;

    for (size_t i = 0; i < rows.size(); i++) {

        if (rows[i].scenario == scenario &&
            rows[i].searchTime > maximum) {

            maximum = rows[i].searchTime;
        }
    }

    if (maximum <= 0) {
        maximum = 1;
    }

    cout << "\n===== GRAFIK " << scenario << " =====\n";
    cout << "Semakin panjang batang, semakin lama runtime.\n\n";

    for (size_t i = 0; i < rows.size(); i++) {

        if (rows[i].scenario != scenario ||
            rows[i].algorithm != "Linear") {
            continue;
        }

        const BenchmarkRow* binary = nullptr;

        for (size_t j = 0; j < rows.size(); j++) {

            if (rows[j].datasetSize == rows[i].datasetSize &&
                rows[j].scenario == scenario &&
                rows[j].algorithm == "Binary") {

                binary = &rows[j];
                break;
            }
        }

        int linearLength =
            static_cast<int>(
                rows[i].searchTime / maximum * 35
            );

        int binaryLength = 0;

        if (binary != nullptr) {
            binaryLength =
                static_cast<int>(
                    binary->searchTime / maximum * 35
                );
        }

        if (rows[i].searchTime > 0 && linearLength == 0) {
            linearLength = 1;
        }

        if (binary != nullptr &&
            binary->searchTime > 0 &&
            binaryLength == 0) {

            binaryLength = 1;
        }

        cout << "Dataset " << rows[i].datasetSize << endl;

        cout << "Linear : ["
             << string(linearLength, '#') << "] "
             << fixed << setprecision(3)
             << rows[i].searchTime << " us" << endl;

        if (binary != nullptr) {

            cout << "Binary : ["
                 << string(binaryLength, '#') << "] "
                 << binary->searchTime << " us" << endl;
        }

        cout << endl;
    }
}


// ======================================
// MEMBUAT GRAFIK SVG
// ======================================

bool saveSVG(
    const vector<BenchmarkRow>& rows,
    string scenario,
    string filePath
) {

    vector<int> sizes;
    vector<double> linearTimes;
    vector<double> binaryTimes;

    // Mengambil data Linear Search dan pasangan Binary Search
    for (size_t i = 0; i < rows.size(); i++) {

        if (rows[i].scenario != scenario ||
            rows[i].algorithm != "Linear") {
            continue;
        }

        sizes.push_back(rows[i].datasetSize);
        linearTimes.push_back(rows[i].searchTime);

        double binaryTime = 0;

        for (size_t j = 0; j < rows.size(); j++) {

            if (rows[j].datasetSize == rows[i].datasetSize &&
                rows[j].scenario == scenario &&
                rows[j].algorithm == "Binary") {

                binaryTime = rows[j].searchTime;
                break;
            }
        }

        binaryTimes.push_back(binaryTime);
    }

    if (sizes.empty()) {
        return false;
    }

    ofstream svg(filePath.c_str());

    if (!svg.is_open()) {
        return false;
    }

    const int width = 900;
    const int height = 520;

    const int left = 95;
    const int right = 45;
    const int top = 75;
    const int bottom = 100;

    const int plotWidth = width - left - right;
    const int plotHeight = height - top - bottom;

    double maximum = 0;

    for (size_t i = 0; i < sizes.size(); i++) {

        if (linearTimes[i] > maximum) {
            maximum = linearTimes[i];
        }

        if (binaryTimes[i] > maximum) {
            maximum = binaryTimes[i];
        }
    }

    if (maximum <= 0) {
        maximum = 1;
    }

    maximum *= 1.1;

    auto xPosition = [&](int index) -> double {

        if (sizes.size() == 1) {
            return left + plotWidth / 2.0;
        }

        return left +
            index * plotWidth / (sizes.size() - 1);
    };

    auto yPosition = [&](double value) -> double {

        return top + plotHeight -
            value / maximum * plotHeight;
    };

    svg << "<svg xmlns='http://www.w3.org/2000/svg' "
        << "width='" << width << "' height='" << height
        << "' viewBox='0 0 " << width << " " << height << "'>";

    svg << "<rect width='100%' height='100%' fill='white'/>";

    svg << "<text x='450' y='35' text-anchor='middle' "
        << "font-size='23' font-family='Arial' font-weight='bold'>"
        << "Running Time - " << scenario << "</text>";

    // Grid dan angka sumbu Y
    for (int i = 0; i <= 5; i++) {

        double value = maximum * i / 5;
        double y = yPosition(value);

        svg << "<line x1='" << left
            << "' y1='" << y
            << "' x2='" << width - right
            << "' y2='" << y
            << "' stroke='#dddddd'/>";

        svg << "<text x='" << left - 12
            << "' y='" << y + 5
            << "' text-anchor='end' font-size='12' "
            << "font-family='Arial'>"
            << fixed << setprecision(2)
            << value << "</text>";
    }

    // Sumbu
    svg << "<line x1='" << left
        << "' y1='" << top
        << "' x2='" << left
        << "' y2='" << top + plotHeight
        << "' stroke='black'/>";

    svg << "<line x1='" << left
        << "' y1='" << top + plotHeight
        << "' x2='" << width - right
        << "' y2='" << top + plotHeight
        << "' stroke='black'/>";

    // Label sumbu Y
    svg << "<text transform='translate(25,280) rotate(-90)' "
        << "font-size='15' text-anchor='middle' "
        << "font-family='Arial'>Running Time (microseconds)</text>";

    // Label sumbu X
    svg << "<text x='500' y='495' text-anchor='middle' "
        << "font-size='15' font-family='Arial'>Ukuran Dataset (n)</text>";

    // Garis Linear Search
    svg << "<polyline fill='none' stroke='#2563eb' "
        << "stroke-width='3' points='";

    for (size_t i = 0; i < sizes.size(); i++) {
        svg << xPosition(i) << "," << yPosition(linearTimes[i]) << " ";
    }

    svg << "'/>";

    // Garis Binary Search
    svg << "<polyline fill='none' stroke='#0ea5e9' "
        << "stroke-width='3' points='";

    for (size_t i = 0; i < sizes.size(); i++) {
        svg << xPosition(i) << "," << yPosition(binaryTimes[i]) << " ";
    }

    svg << "'/>";

    // Titik dan label dataset
    for (size_t i = 0; i < sizes.size(); i++) {

        svg << "<circle cx='" << xPosition(i)
            << "' cy='" << yPosition(linearTimes[i])
            << "' r='5' fill='#2563eb'/>";

        svg << "<circle cx='" << xPosition(i)
            << "' cy='" << yPosition(binaryTimes[i])
            << "' r='5' fill='#0ea5e9'/>";

        svg << "<text x='" << xPosition(i)
            << "' y='" << top + plotHeight + 23
            << "' text-anchor='middle' font-size='12' "
            << "font-family='Arial'>"
            << sizes[i] << "</text>";
    }

    // Legend
    svg << "<line x1='340' y1='65' x2='370' y2='65' "
        << "stroke='#2563eb' stroke-width='3'/>";

    svg << "<text x='378' y='70' font-size='13' "
        << "font-family='Arial'>Linear Search</text>";

    svg << "<line x1='505' y1='65' x2='535' y2='65' "
        << "stroke='#0ea5e9' stroke-width='3'/>";

    svg << "<text x='543' y='70' font-size='13' "
        << "font-family='Arial'>Binary Search</text>";

    svg << "</svg>";

    svg.close();

    return true;
}


// ======================================
// FUNGSI UTAMA BENCHMARK
// ======================================

bool runBenchmark(vector<Song>& data) {

    if (data.empty()) {
        cout << "Dataset kosong!" << endl;
        return false;
    }

    vector<int> sizes;

    if (!chooseInputSizes(sizes)) {
        cout << "Pilihan ukuran dataset tidak valid!" << endl;
        return false;
    }

    vector<BenchmarkRow> rows;

    // Seed tetap agar sampling dapat direproduksi
    mt19937 rng(20261224);

    LinearSearch linear;
    BinarySearch binary;

    cout << "\n===== MEMULAI BENCHMARK =====" << endl;

    for (size_t s = 0; s < sizes.size(); s++) {

        int n = sizes[s];

        cout << "\nMengukur dataset: " << n << " lagu..." << endl;

        if (n > data.size()) {
            cout << "Menggunakan bootstrap dari dataset asli." << endl;
        }
        else {
            cout << "Menggunakan sampling tanpa pengembalian." << endl;
        }

        // Membuat sampel
        vector<Song> sample = makeSample(data, n, rng);

        // Membuat salinan untuk Binary Search
        vector<Song> sorted = sample;

        // Mengukur waktu Merge Sort
        auto sortStart = steady_clock::now();

        mergeSort(sorted);

        auto sortEnd = steady_clock::now();

        double sortingTime =
            duration<double, micro>(sortEnd - sortStart).count();

        // Menyiapkan target pengujian
        string missingTarget = makeMissingTarget(sample);

        vector<string> linearBest = {
            sample.front().track_name
        };

        vector<string> binaryBest = {
            sorted[(n - 1) / 2].track_name
        };

        vector<string> averageTargets =
            buildAverageTargets(sample);

        vector<string> worstTargets = {
            missingTarget
        };

        // Linear Search
        addBenchmarkResult(
            rows, n, "Linear", "Best Case",
            linear, sample, linearBest, 0
        );

        addBenchmarkResult(
            rows, n, "Linear", "Average Case",
            linear, sample, averageTargets, 0
        );

        addBenchmarkResult(
            rows, n, "Linear", "Worst Case",
            linear, sample, worstTargets, 0
        );

        // Binary Search
        addBenchmarkResult(
            rows, n, "Binary", "Best Case",
            binary, sorted, binaryBest, sortingTime
        );

        addBenchmarkResult(
            rows, n, "Binary", "Average Case",
            binary, sorted, averageTargets, sortingTime
        );

        addBenchmarkResult(
            rows, n, "Binary", "Worst Case",
            binary, sorted, worstTargets, sortingTime
        );

        cout << "Dataset " << n << " selesai." << endl;
    }

    // Menampilkan tabel hasil
    displayBenchmarkTable(rows);

    // Menyimpan CSV
    if (!saveBenchmarkCSV(rows)) {
        return false;
    }

    // Menampilkan grafik ASCII
    displayAsciiGraph(rows, "Best Case");
    displayAsciiGraph(rows, "Average Case");
    displayAsciiGraph(rows, "Worst Case");

    // Membuat grafik SVG
    bool graphBest = saveSVG(
        rows,
        "Best Case",
        "results/grafik-best-case.svg"
    );

    bool graphAverage = saveSVG(
        rows,
        "Average Case",
        "results/grafik-average-case.svg"
    );

    bool graphWorst = saveSVG(
        rows,
        "Worst Case",
        "results/grafik-worst-case.svg"
    );

    cout << "\n===== BENCHMARK SELESAI =====" << endl;

    cout << "CSV: results/benchmark.csv" << endl;

    cout << "Grafik Best Case: "
         << (graphBest ? "Berhasil" : "Gagal") << endl;

    cout << "Grafik Average Case: "
         << (graphAverage ? "Berhasil" : "Gagal") << endl;

    cout << "Grafik Worst Case: "
         << (graphWorst ? "Berhasil" : "Gagal") << endl;

    return graphBest && graphAverage && graphWorst;
}