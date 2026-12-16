#include "../include/LinearSearch.h"

SearchResult LinearSearch::search(
    vector<Song>& data,
    string keyword
) {
    SearchResult result;

    result.index = -1;
    result.comparisons = 0;

    for (int i = 0; i < data.size(); i++) {

        result.comparisons++;

        if (data[i].track_name == keyword) {
            result.index = i;
            return result;
        }
    }

    return result;
}