#ifndef ALGORITMA_H
#define ALGORITMA_H

#include "wisata.h"
#include <vector>
#include <string>

class SistemWisata {
public:
    static const int N = 30;
    const double INF = 1e9;

    std::vector<Wisata> daftarWisata;
    double adj[N][N];

    SistemWisata();
    void initData();
    void initGraph();
    void tambahEdge(int a, int b, double km);

    static std::string toLowerStr(std::string s);

    // Sorting (Tanpa Bubble Sort)
    void mergeSortRating(std::vector<Wisata> &v, int left, int right);
    void mergeRating(std::vector<Wisata> &v, int left, int mid, int right);
    void insertionSortJarak(std::vector<Wisata> &v);
    void selectionSortNama(std::vector<Wisata> &v);

    // Searching
    std::vector<int> linearSearch(const std::vector<Wisata> &v, const std::string &kata);
    int binarySearch(const std::vector<Wisata> &vSorted, const std::string &namaPersis);

    // Graph & Dijkstra dengan Priority Queue (Min-Heap)
    HasilRute dijkstraPriorityQueue(int src, int dst);
};

#endif // ALGORITMA_H