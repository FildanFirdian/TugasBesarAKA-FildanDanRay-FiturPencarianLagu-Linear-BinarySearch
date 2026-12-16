#ifndef BINARYSEARCH_H
#define BINARYSEARCH_H

#include "SearchStrategy.h"

class BinarySearch : public SearchStrategy {
private:
    SearchResult binaryRecursive(vector<Song>& data,string keyword,
        int left,
        int right,
        int comparisons
    );

public:
    SearchResult search(
        vector<Song>& data,
        string keyword
    ) override;
};

#endif