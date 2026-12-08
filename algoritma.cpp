#include "algoritma.h"
#include <algorithm>
#include <cctype>
#include <queue>
#include <utility>

SistemWisata::SistemWisata() {
    initData();
    initGraph();
}

std::string SistemWisata::toLowerStr(std::string s) {
    for (auto &c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

void SistemWisata::initData() {
    // 30 Destinasi Wisata di Kota Medan (ID 0 - 29)
    daftarWisata = {
        {0,  "Istana Maimun",                 "Sejarah",     4.5, 7.0},
        {1,  "Masjid Raya Al-Mashun",         "Religi",      4.7, 7.2},
        {2,  "Tjong A Fie Mansion",           "Sejarah",     4.4, 8.5},
        {3,  "Merdeka Walk",                  "Kuliner",     4.0, 9.0},
        {4,  "Kuil Shri Mariamman",           "Religi",      4.3, 8.0},
        {5,  "Museum Negeri Sumut",           "Edukasi",     4.1, 6.0},
        {6,  "Taman Ahmad Yani",              "Taman Kota",  3.9, 8.8},
        {7,  "Rahmat International Wildlife", "Edukasi",     4.6, 5.5},
        {8,  "Upside Down World Medan",       "Rekreasi",    4.2, 4.2},
        {9,  "Gedung London Sumatra",         "Sejarah",     4.4, 9.2},
        {10, "Pos Bloc Medan",                "Kuliner",     4.5, 9.1},
        {11, "Taman Cadika Pramuka",          "Taman Kota",  4.3, 6.8},
        {12, "Danau Siombak",                 "Alam",        4.0, 18.5},
        {13, "Maha Vihara Maitreya",          "Religi",      4.8, 13.0},
        {14, "Graha Maria Annai Velangkanni", "Religi",      4.7, 10.5},
        {15, "Museum Perkebunan Indonesia",   "Edukasi",     4.3, 6.5},
        {16, "Taman Beringin",                "Taman Kota",  4.2, 6.7},
        {17, "Vihara Gunung Timur",           "Religi",      4.5, 6.2},
        {18, "Gereja Immanuel Medan",         "Religi",      4.4, 7.8},
        {19, "Masjid Al-Osmani Labuhan",      "Religi",      4.5, 19.0},
        {20, "Tjong Yong Hian Gallery",       "Sejarah",     4.2, 7.6},
        {21, "Kampung Madras (Little India)", "Budaya",      4.3, 7.9},
        {22, "Pajak Ikan Lama",               "Belanja",     4.1, 8.7},
        {23, "Ucok Durian Medan",             "Kuliner",     4.6, 4.8},
        {24, "Soto Kesawan",                  "Kuliner",     4.5, 8.6},
        {25, "Tip Top Restaurant",            "Kuliner",     4.6, 8.8},
        {26, "Wonders Water World",           "Rekreasi",    4.4, 5.2},
        {27, "Penangkaran Buaya Asam Kumbang","Alam",        4.1, 7.5},
        {28, "Taman Sri Deli",                "Taman Kota",  4.2, 7.3},
        {29, "Museum Perjuangan TNI",         "Edukasi",     4.0, 7.7}
    };
}

void SistemWisata::tambahEdge(int a, int b, double km) {
    if (a >= 0 && a < N && b >= 0 && b < N) {
        adj[a][b] = adj[b][a] = km;
    }
}

void SistemWisata::initGraph() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            adj[i][j] = (i == j ? 0.0 : INF);
        }
    }

    // Jaringan Rute Antar Destinasi Wisata Medan (km)
    tambahEdge(0, 1, 0.3);   // Istana Maimun - Masjid Raya
    tambahEdge(1, 28, 0.2);  // Masjid Raya - Taman Sri Deli
    tambahEdge(0, 4, 1.8);   // Istana Maimun - Kuil Shri Mariamman
    tambahEdge(0, 2, 2.2);   // Istana Maimun - Tjong A Fie
    tambahEdge(0, 15, 1.5);  // Istana Maimun - Museum Perkebunan
    tambahEdge(15, 5, 1.2);  // Museum Perkebunan - Museum Negeri Sumut
    tambahEdge(5, 6, 4.0);   // Museum Negeri Sumut - Taman Ahmad Yani
    tambahEdge(6, 16, 0.8);  // Taman Ahmad Yani - Taman Beringin
    tambahEdge(16, 18, 0.9); // Taman Beringin - Gereja Immanuel
    tambahEdge(18, 3, 1.1);  // Gereja Immanuel - Merdeka Walk
    tambahEdge(3, 10, 0.3);  // Merdeka Walk - Pos Bloc
    tambahEdge(10, 9, 0.2);  // Pos Bloc - Gedung London Sumatra
    tambahEdge(9, 24, 0.4);  // Gedung London Sumatra - Soto Kesawan
    tambahEdge(24, 25, 0.2); // Soto Kesawan - Tip Top
    tambahEdge(25, 2, 0.3);  // Tip Top - Tjong A Fie
    tambahEdge(2, 22, 0.4);  // Tjong A Fie - Pajak Ikan Lama
    tambahEdge(2, 3, 1.2);   // Tjong A Fie - Merdeka Walk
    tambahEdge(2, 4, 1.0);   // Tjong A Fie - Kuil Shri Mariamman
    tambahEdge(4, 21, 0.3);  // Kuil Shri Mariamman - Kampung Madras
    tambahEdge(21, 17, 1.1); // Kampung Madras - Vihara Gunung Timur
    tambahEdge(17, 20, 0.7); // Vihara Gunung Timur - Tjong Yong Hian
    tambahEdge(20, 29, 0.6); // Tjong Yong Hian - Museum Perjuangan TNI
    tambahEdge(29, 7, 1.4);  // Museum Perjuangan TNI - Rahmat Wildlife
    tambahEdge(7, 23, 1.2);  // Rahmat Wildlife - Ucok Durian
    tambahEdge(23, 8, 1.5);  // Ucok Durian - Upside Down World
    tambahEdge(8, 26, 2.1);  // Upside Down World - Wonders Water World
    tambahEdge(26, 11, 2.3); // Wonders Water World - Taman Cadika
    tambahEdge(23, 27, 4.5); // Ucok Durian - Penangkaran Buaya
    tambahEdge(27, 14, 5.2); // Penangkaran Buaya - Graha Maria Annai Velangkanni
    tambahEdge(10, 13, 6.5); // Pos Bloc - Maha Vihara Maitreya
    tambahEdge(13, 12, 8.0); // Maha Vihara Maitreya - Danau Siombak
    tambahEdge(12, 19, 3.5); // Danau Siombak - Masjid Al-Osmani
    tambahEdge(10, 19, 11.2);// Pos Bloc - Masjid Al-Osmani
}

// 1. Merge Sort untuk mengurutkan Rating dari Tertinggi ke Terendah
void SistemWisata::mergeRating(std::vector<Wisata> &v, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<Wisata> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = v[left + i];
    for (int j = 0; j < n2; j++) R[j] = v[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].rating >= R[j].rating) {
            v[k++] = L[i++];
        } else {
            v[k++] = R[j++];
        }
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
}

void SistemWisata::mergeSortRating(std::vector<Wisata> &v, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortRating(v, left, mid);
        mergeSortRating(v, mid + 1, right);
        mergeRating(v, left, mid, right);
    }
}

// 2. Insertion Sort untuk mengurutkan Jarak dari Terdekat ke Terjauh
void SistemWisata::insertionSortJarak(std::vector<Wisata> &v) {
    for (size_t i = 1; i < v.size(); i++) {
        Wisata key = v[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && v[j].jarakUser > key.jarakUser) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

// 3. Selection Sort untuk mengurutkan Nama A-Z
void SistemWisata::selectionSortNama(std::vector<Wisata> &v) {
    for (size_t i = 0; i + 1 < v.size(); i++) {
        size_t minIdx = i;
        for (size_t j = i + 1; j < v.size(); j++) {
            if (toLowerStr(v[j].nama) < toLowerStr(v[minIdx].nama)) {
                minIdx = j;
            }
        }
        std::swap(v[i], v[minIdx]);
    }
}

// 4. Linear Search (Pencarian sebagian kata)
std::vector<int> SistemWisata::linearSearch(const std::vector<Wisata> &v, const std::string &kata) {
    std::vector<int> hasil;
    std::string k = toLowerStr(kata);
    for (size_t i = 0; i < v.size(); i++) {
        if (toLowerStr(v[i].nama).find(k) != std::string::npos ||
            toLowerStr(v[i].kategori).find(k) != std::string::npos) {
            hasil.push_back(static_cast<int>(i));
        }
    }
    return hasil;
}

// 5. Binary Search (Pencarian nama lengkap pada data terurut A-Z)
int SistemWisata::binarySearch(const std::vector<Wisata> &vSorted, const std::string &namaPersis) {
    int lo = 0;
    int hi = static_cast<int>(vSorted.size()) - 1;
    std::string target = toLowerStr(namaPersis);

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        std::string current = toLowerStr(vSorted[mid].nama);
        if (current == target) return mid;
        if (current < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// 6. Dijkstra dengan Priority Queue (Min-Heap)
HasilRute SistemWisata::dijkstraPriorityQueue(int src, int dst) {
    std::vector<double> dist(N, INF);
    std::vector<int> prev(N, -1);

    // Min-Heap menyimpan pasangan (jarak, id_simpul)
    using Pair = std::pair<double, int>;
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> pq;

    dist[src] = 0.0;
    pq.push({0.0, src});

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;
        if (u == dst) break;

        for (int v = 0; v < N; v++) {
            if (adj[u][v] < INF && u != v) {
                if (dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    HasilRute res;
    if (dist[dst] >= INF) {
        res.ditemukan = false;
        res.totalJarak = -1.0;
        return res;
    }

    res.ditemukan = true;
    res.totalJarak = dist[dst];
    for (int x = dst; x != -1; x = prev[x]) {
        res.jalur.push_back(x);
    }
    std::reverse(res.jalur.begin(), res.jalur.end());
    return res;
}