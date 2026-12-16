#ifndef DATASET_H
#define DATASET_H

#include "Song.h"
#include <vector>
#include <string>

using namespace std;

bool loadDataset(
    string filePath,
    vector<Song>& data,
    string& errorMessage
);

#endif