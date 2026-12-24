#include "Binarysearch.h"

SearchResult BinarySearch::binaryRecursive(vector<Song>& data, string keyword,
int left, int right, int comparisons){

    if (left > right) {
        return {-1, comparisons};
    }
    int mid = left + (right - left) / 2;

    comparisons++;

    if (data[mid].track_name == keyword) {
        return {mid, comparisons};
    }

    comparisons++;

    if (keyword < data[mid].track_name) {
        return binaryRecursive(data, keyword, left, mid - 1, comparisons);
    }

    return binaryRecursive(data, keyword, mid + 1, right, comparisons);
}

SearchResult BinarySearch::search(vector<Song>& data, string keyword) {
    if (data.empty()) {
        return {-1, 0};
    }

    return binaryRecursive(data, keyword, 0, data.size() - 1, 0);
}