#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

#include "../include/Song.h"
#include "../include/Dataset.h"
#include "../include/SearchStrategy.h"
#include "../include/LinearSearch.h"
#include "../include/BinarySearch.h"

using namespace std;

int main() {

    vector<Song> data;
    string errorMessage;

    if (!loadDataset("dataset/spotify_tracks.csv", data, errorMessage)) {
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

    cout << "\nPilih algoritma: ";
    cin >> pilihan;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Masukkan judul lagu: ";
    getline(cin, keyword);

    if (pilihan == 1) {
        strategy = &linear;
    }else if (pilihan == 2){
        sort(data.begin(), data.end(),
            [](Song a, Song b) {
                return a.track_name < b.track_name;
            }
        );
        strategy = &binary;
    }else {
        cout << "Pilihan tidak valid!" << endl;
        return 0;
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