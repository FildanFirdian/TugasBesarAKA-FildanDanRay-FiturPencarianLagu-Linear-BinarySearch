#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

#include "Song.h"
#include "Dataset.h"
#include "SearchStrategy.h"
#include "LinearSearch.h"
#include "BinarySearch.h"
#include "Benchmark.h"
#include "Mergesort.h"

using namespace std;

int main() {

    vector<Song> data;
    string errorMessage;

    if (!loadDataset("dataset/dataset.csv", data, errorMessage)) {
        cout << "Gagal membaca dataset!" << endl;
        cout << errorMessage << endl;
        return 1;
    }

    LinearSearch linear;
    BinarySearch binary;

    SearchStrategy* strategy = nullptr;

    int pilihan;
    string keyword;

    cout << "\n===== SPOTIFY SONG SEARCH =====" << endl;

    cout << "Total lagu: " << data.size() << endl;

    cout << "\n1. Linear Search" << endl;
    cout << "2. Binary Search" << endl;
    cout << "3. Jalankan Benchmark" << endl;

    cout << "\nPilihan: ";
    cin >> pilihan;

    cin.ignore(numeric_limits<streamsize>::max(),'\n');

    if (pilihan == 3) {
        runBenchmark(data);
        return 0;
    }

    if (pilihan != 1 && pilihan != 2) {
        cout << "Pilihan tidak valid!" << endl;
        return 0;
    }

    cout << "Masukkan judul lagu: ";
    getline(cin, keyword);

    if (pilihan == 1) {
        strategy = &linear;
    }else {
        mergeSort(data);
        strategy = &binary;
    }

    SearchResult result = strategy->search(data, keyword);

    cout << "\n===== HASIL PENCARIAN =====" << endl;

    if (result.index != -1) {
        cout << "Lagu ditemukan!" << endl;
        cout << "Judul : "<< data[result.index].track_name << endl;
        cout << "Album : "<< data[result.index].album_name << endl;
        cout << "Artis : "<< data[result.index].artists << endl;
    }else {
        cout << "Lagu tidak ditemukan!" << endl;
    }

    cout << "Jumlah perbandingan: "<< result.comparisons << endl;

    return 0;
}