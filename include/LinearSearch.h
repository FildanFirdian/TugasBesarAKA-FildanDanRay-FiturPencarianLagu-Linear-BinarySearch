#ifndef LINEARSEARCH_H_INCLUDED
#define LINEARSEARCH_H_INCLUDED
#include "SearchStrategy.h"


class LinearSearch : public SearchStrategy {
public:
    SearchResult search(
        vector<Song>& data,
        string keyword
    ) override;
};



#endif