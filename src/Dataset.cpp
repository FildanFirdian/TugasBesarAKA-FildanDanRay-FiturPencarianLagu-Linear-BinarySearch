#include "../include/Dataset.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Menghapus spasi di awal dan akhir teks
string trim(string text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Memisahkan kolom CSV dengan memperhatikan tanda kutip
vector<string> parseCSVLine(string line) {
    vector<string> fields;
    string field;
    bool inQuotes = false;

    for (int i = 0; i < line.length(); i++) {
        char c = line[i];
        if (c == '"') {
            // Menangani tanda kutip ganda
            if (inQuotes &&
                i + 1 < line.length() &&
                line[i + 1] == '"') {

                field += '"';
                i++;
            }
            else {
                inQuotes = !inQuotes;
            }
        }
        else if (c == ',' && !inQuotes) {

            fields.push_back(field);
            field = "";
        }
        else {
            field += c;
        }
    }
    fields.push_back(field);

    return fields;
}

// Mencari posisi kolom berdasarkan nama header
int findColumn(vector<string>& headers, string columnName) {
    for (int i = 0; i < headers.size(); i++) {
        if (trim(headers[i]) == columnName) {
            return i;
        }
    }

    return -1;
}

// Membaca dataset Spotify
bool loadDataset(string filePath, vector<Song>& data, string& errorMessage) {
    ifstream file(filePath);

    if (!file.is_open()) {
        errorMessage = "File dataset tidak dapat dibuka!";
        return false;
    }
    string line;

    // Membaca header CSV
    if (!getline(file, line)) {
        errorMessage = "Dataset kosong!";
        return false;
    }
    vector<string> headers = parseCSVLine(line);

    // Menghapus BOM jika terdapat pada header pertama
    if (!headers.empty() && headers[0].size() >= 3 && (unsigned char)headers[0][0] == 0xEF &&
        (unsigned char)headers[0][1] == 0xBB && (unsigned char)headers[0][2] == 0xBF) {
        headers[0].erase(0, 3);
    }

    // Mencari posisi kolom
    int trackIndex = findColumn(headers, "track_name");
    int albumIndex = findColumn(headers, "album_name");
    int artistIndex = findColumn(headers, "artists");

    // Memastikan kolom tersedia
    if (trackIndex == -1 || albumIndex == -1 || artistIndex == -1) {
        errorMessage =
            "Kolom track_name, album_name, atau artists tidak ditemukan!";
        return false;
    }
    data.clear();
    int skipped = 0;

    // Membaca seluruh baris dataset
    while (getline(file, line)) {
        vector<string> fields = parseCSVLine(line);

        // Memastikan jumlah kolom mencukupi
        if (trackIndex >= fields.size() || albumIndex >= fields.size() 
        || artistIndex >= fields.size()) {
            skipped++;
            continue;
        }

        Song song;
        song.track_name = trim(fields[trackIndex]);
        song.album_name = trim(fields[albumIndex]);
        song.artists = trim(fields[artistIndex]);

        // Melewati lagu tanpa judul
        if (song.track_name.empty()) {
            skipped++;
            continue;
        }
        data.push_back(song);
    }

    file.close();
    
    if (data.empty()) {
        errorMessage = "Tidak ada data lagu yang berhasil dibaca!";
        return false;
    }

    cout << "Dataset berhasil dibaca!" << endl;
    cout << "Jumlah lagu: " << data.size() << endl;
    cout << "Baris dilewati: " << skipped << endl;

    return true;
}