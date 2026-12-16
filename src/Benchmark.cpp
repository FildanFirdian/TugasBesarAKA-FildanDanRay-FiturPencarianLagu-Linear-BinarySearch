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
#include <filesystem>

using namespace std;
using namespace chrono;

struct Scenario {
    string name;
    string targetLabel;
    vector<string> targets;
};

struct Measurement {
    double comparisons;
    double searchTime;
    bool found;
};


string csvEscape(string text) {
    string result = "\"";

    for (int i = 0; i < text.length(); i++) {
        if (text[i] == '"') {
            result += "\"\"";
        }else {
            result += text[i];
        }
    }
    result += "\"";

    return result;
}

vector<string> buildAverageTargets(vector<Song>& data) {
    vector<string> targets;

    int n = static_cast<int>(data.size());
    int count = n < 30 ? n : 30;

    for (int i = 0; i < count; i++) {
        int index = 0;
        if (count > 1) {
            index = i * (n - 1) / (count - 1);
        }
        targets.push_back(data[index].track_name);
    }

    return targets;
}

Measurement measureSearch(SearchStrategy& strategy, vector<Song>& data,
vector<string>& targets) {

    double totalComparisons = 0;
    bool allFound = true;

    for (int i = 0; i < targets.size(); i++) {
        SearchResult result = strategy.search(data, targets[i]);
        totalComparisons += result.comparisons;
        if (result.index == -1) {
            allFound = false;
        }
    }

    volatile long long checksum = 0;
    long long totalCalls = 0;
    auto start = steady_clock::now();

    do {
        for (int i = 0; i < targets.size(); i++) {
            SearchResult result = strategy.search(data, targets[i]);
            checksum = checksum + result.comparisons + result.index;

            totalCalls++;
        }
    }while(
        duration_cast<milliseconds>(steady_clock::now() - start).count() < 100
    );

    auto end = steady_clock::now();
    double elapsed = duration<double, micro>(end - start).count();
    double averageTime = elapsed / totalCalls;

    return {
        totalComparisons / targets.size(),
        averageTime,
        allFound
    };
}

void writeScenario(ofstream& output, int datasetSize, string algorithm,
SearchStrategy& strategy, vector<Song>& data, vector<Scenario>& scenarios,
double sortingTime) {
    for (int i = 0; i < scenarios.size(); i++) {
        Measurement result = measureSearch(strategy,data,scenarios[i].targets);
        double totalTime = sortingTime + result.searchTime;
        output << datasetSize << "," << algorithm << "," << scenarios[i].name << ","
        << csvEscape(scenarios[i].targetLabel) << "," << (result.found ? "true" : "false") 
        << "," << fixed << setprecision(2) << result.comparisons << "," << setprecision(3)
        << sortingTime << "," << result.searchTime << "," << totalTime << endl;
    }
}

bool runBenchmark(vector<Song>& data) {

    if (data.empty()) {
        cout << "Dataset kosong!" << endl;
        return false;
    }

    filesystem::create_directories("results");
    ofstream output("results/benchmark.csv");

    if (!output.is_open()) {
        cout << "Gagal membuat benchmark.csv!" << endl;
        return false;
    }

    output
        << "dataset_size,"
        << "algorithm,"
        << "scenario,"
        << "target_track,"
        << "found,"
        << "comparisons,"
        << "sorting_time_us,"
        << "search_time_us,"
        << "total_time_us"
        << endl;

    int sizes[] = {
        100,
        500,
        1000,
        5000,
        10000,
        114000
    };

    LinearSearch linear;
    BinarySearch binary;

    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        if (n > data.size()) {
            cout << "Melewati dataset "
                 << n << " karena data tidak mencukupi."
                 << endl;
            continue;
        }
        cout << "\nMengukur dataset: "
             << n << " lagu..." << endl;
             
        // Mengambil sampel dari dataset asli
        vector<Song> sample(
            data.begin(),
            data.begin() + n
        );

        // Membuat salinan untuk Binary Search
        vector<Song> sorted = sample;

        // Mengukur waktu Merge Sort
        auto sortStart = steady_clock::now();

        mergeSort(sorted);

        auto sortEnd = steady_clock::now();

        double sortingTime =
            duration<double, micro>(
                sortEnd - sortStart
            ).count();

        // Target yang tidak ada di dalam dataset
        string missingTarget =
            sorted.back().track_name +
            " [BENCHMARK_NOT_FOUND]";

        // Menyiapkan skenario Linear Search
        vector<Scenario> linearScenarios;

        linearScenarios.push_back({
            "best",
            sample.front().track_name,
            {sample.front().track_name}
        });

        linearScenarios.push_back({
            "average",
            "sampled_titles",
            buildAverageTargets(sample)
        });

        linearScenarios.push_back({
            "worst",
            missingTarget,
            {missingTarget}
        });

        // Menyiapkan skenario Binary Search
        vector<Scenario> binaryScenarios;

        binaryScenarios.push_back({
            "best",
            sorted[n / 2].track_name,
            {sorted[n / 2].track_name}
        });

        binaryScenarios.push_back({
            "average",
            "sampled_titles",
            buildAverageTargets(sorted)
        });

        binaryScenarios.push_back({
            "worst",
            missingTarget,
            {missingTarget}
        });

        // Benchmark Linear Search
        writeScenario(
            output,
            n,
            "Linear",
            linear,
            sample,
            linearScenarios,
            0
        );

        // Benchmark Binary Search
        writeScenario(
            output,
            n,
            "Binary",
            binary,
            sorted,
            binaryScenarios,
            sortingTime
        );

        cout << "Dataset " << n
             << " selesai diuji." << endl;
    }

    output.close();

    cout << "\n================================" << endl;
    cout << "BENCHMARK SELESAI!" << endl;
    cout << "File: results/benchmark.csv" << endl;
    cout << "================================" << endl;

    return true;
}