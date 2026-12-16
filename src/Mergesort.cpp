#include "Mergesort.h"

void merge(
    vector<Song>& data,
    vector<Song>& temp,
    int left,
    int mid,
    int right
) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {

        if (data[i].track_name <= data[j].track_name) {
            temp[k] = data[i];
            i++;
        }
        else {
            temp[k] = data[j];
            j++;
        }

        k++;
    }

    while (i <= mid) {
        temp[k] = data[i];
        i++;
        k++;
    }

    while (j <= right) {
        temp[k] = data[j];
        j++;
        k++;
    }

    for (int x = left; x <= right; x++) {
        data[x] = temp[x];
    }
}

// Fungsi rekursif Merge Sort
void mergeSortRecursive(
    vector<Song>& data,
    vector<Song>& temp,
    int left,
    int right
) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    // Membagi bagian kiri
    mergeSortRecursive(
        data, temp, left, mid
    );

    // Membagi bagian kanan
    mergeSortRecursive(
        data, temp, mid + 1, right
    );

    // Menggabungkan kedua bagian
    merge(
        data, temp, left, mid, right
    );
}

// Fungsi utama Merge Sort
void mergeSort(vector<Song>& data) {

    if (data.size() <= 1) {
        return;
    }

    vector<Song> temp(data.size());

    mergeSortRecursive(
        data,
        temp,
        0,
        static_cast<int>(data.size()) - 1
    );
}