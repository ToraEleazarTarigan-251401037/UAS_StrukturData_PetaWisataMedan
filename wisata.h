#ifndef WISATA_H
#define WISATA_H

#include <string>
#include <vector>

struct Wisata {
    int id;
    std::string nama;
    std::string kategori;
    double rating;    // Skala 1.0 - 5.0
    double jarakUser; // Jarak dalam km dari Kampus USU
};

struct HasilRute {
    bool ditemukan;
    std::vector<int> jalur;
    double totalJarak;
};

#endif // WISATA_H