#ifndef SEARCHSTRATEGY_H
#define SEARCHSTRATEGY_H

#include "Song.h"
#include <vector>
#include <string>

using namespace std;

struct SearchResult {
    int index;
    int comparisons;
};

class SearchStrategy {
public:
    virtual SearchResult search(
        vector<Song>& data,
        string keyword
    ) = 0;

    virtual ~SearchStrategy() {}
};

#endif