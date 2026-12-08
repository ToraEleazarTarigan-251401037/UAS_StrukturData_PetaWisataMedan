#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QSplitter>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    dataTampil = sistem.daftarWisata;
    setupUI();
    renderTabel(dataTampil);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    setWindowTitle("Peta Wisata Kota Medan - Struktur Data (Qt C++)");
    resize(1200, 720);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    // ================= PANEL KIRI: DATA, SORTING & SEARCHING =================
    QVBoxLayout *leftLayout = new QVBoxLayout();

    QGroupBox *groupFilter = new QGroupBox("Pengurutan (Sorting) & Pencarian (Searching)");
    QVBoxLayout *filterLayout = new QVBoxLayout(groupFilter);

    // Baris Sorting
    QHBoxLayout *sortRow = new QHBoxLayout();
    sortRow->addWidget(new QLabel("Urutkan:"));
    comboSort = new QComboBox();
    comboSort->addItem("Default (ID 0 - 29)");
    comboSort->addItem("Rating Tertinggi (Merge Sort)");
    comboSort->addItem("Jarak Terdekat dari USU (Insertion Sort)");
    comboSort->addItem("Nama Wisata A - Z (Selection Sort)");
    QPushButton *btnReset = new QPushButton("Reset Data");
    sortRow->addWidget(comboSort, 1);
    sortRow->addWidget(btnReset);
    filterLayout->addLayout(sortRow);

    // Baris Searching
    QHBoxLayout *searchRow = new QHBoxLayout();
    editCari = new QLineEdit();
    editCari->setPlaceholderText("Ketik nama/kategori (Linear) atau nama lengkap (Binary)...");
    QPushButton *btnLinear = new QPushButton("Linear Search");
    QPushButton *btnBinary = new QPushButton("Binary Search");
    searchRow->addWidget(editCari, 1);
    searchRow->addWidget(btnLinear);
    searchRow->addWidget(btnBinary);
    filterLayout->addLayout(searchRow);

    leftLayout->addWidget(groupFilter);

    // Tabel Wisata
    tableWisata = new QTableWidget();
    tableWisata->setColumnCount(5);
    tableWisata->setHorizontalHeaderLabels({"ID", "Nama Destinasi Wisata", "Kategori", "Rating", "Jarak USU (km)"});
    tableWisata->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tableWisata->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWisata->setEditTriggers(QAbstractItemView::NoEditTriggers);
    leftLayout->addWidget(tableWisata, 1);

    // Tombol Tambah ke Queue Itinerary
    QPushButton *btnTambahQueue = new QPushButton("+ Masukkan Wisata Terpilih ke Antrean Kunjungan (Queue)");
    btnTambahQueue->setStyleSheet("padding: 8px; font-weight: bold;");
    leftLayout->addWidget(btnTambahQueue);

    mainLayout->addLayout(leftLayout, 3);

    // ================= PANEL KANAN: GRAPH DIJKSTRA, QUEUE & STACK =================
    QVBoxLayout *rightLayout = new QVBoxLayout();

    // 1. Graph & Dijkstra (Priority Queue)
    QGroupBox *groupGraph = new QGroupBox("Rute Terpendek Antar Wisata (Graph & Dijkstra Priority Queue)");
    QVBoxLayout *graphLayout = new QVBoxLayout(groupGraph);

    QHBoxLayout *asalRow = new QHBoxLayout();
    asalRow->addWidget(new QLabel("Lokasi Asal:  "));
    comboAsal = new QComboBox();
    asalRow->addWidget(comboAsal, 1);
    graphLayout->addLayout(asalRow);

    QHBoxLayout *tujuanRow = new QHBoxLayout();
    tujuanRow->addWidget(new QLabel("Lokasi Tujuan:"));
    comboTujuan = new QComboBox();
    tujuanRow->addWidget(comboTujuan, 1);
    graphLayout->addLayout(tujuanRow);

    for (const auto &w : sistem.daftarWisata) {
        QString label = QString("[%1] %2").arg(w.id).arg(QString::fromStdString(w.nama));
        comboAsal->addItem(label, w.id);
        comboTujuan->addItem(label, w.id);
    }
    comboTujuan->setCurrentIndex(3); // Default tujuan: Merdeka Walk

    QPushButton *btnRute = new QPushButton("Hitung Rute Terpendek (Dijkstra)");
    btnRute->setStyleSheet("padding: 6px; font-weight: bold;");
    graphLayout->addWidget(btnRute);

    browserRute = new QTextBrowser();
    browserRute->setMaximumHeight(140);
    browserRute->setPlaceholderText("Hasil jalur rute terpendek dan bobot jarak akan tampil di sini...");
    graphLayout->addWidget(browserRute);

    rightLayout->addWidget(groupGraph);

    // 2. Queue (Antrean Itinerary)
    QGroupBox *groupQueue = new QGroupBox("Rencana Kunjungan Wisata (Queue - FIFO)");
    QVBoxLayout *queueLayout = new QVBoxLayout(groupQueue);
    listQueue = new QListWidget();
    QPushButton *btnDequeue = new QPushButton("Kunjungi Destinasi Pertama (Dequeue)");
    queueLayout->addWidget(listQueue);
    queueLayout->addWidget(btnDequeue);
    rightLayout->addWidget(groupQueue);

    // 3. Stack (Riwayat Pengecekan Rute)
    QGroupBox *groupStack = new QGroupBox("Riwayat Pencarian Rute (Stack - LIFO)");
    QVBoxLayout *stackLayout = new QVBoxLayout(groupStack);
    listStack = new QListWidget();
    QPushButton *btnUndoStack = new QPushButton("Hapus Riwayat Terakhir (Pop / Undo)");
    stackLayout->addWidget(listStack);
    stackLayout->addWidget(btnUndoStack);
    rightLayout->addWidget(groupStack);

    mainLayout->addLayout(rightLayout, 2);

    // ================= KONEKSI SIGNAL & SLOT QT =================
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::onResetData);
    connect(comboSort, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSortChanged);
    connect(btnLinear, &QPushButton::clicked, this, &MainWindow::onLinearSearch);
    connect(btnBinary, &QPushButton::clicked, this, &MainWindow::onBinarySearch);
    connect(btnRute, &QPushButton::clicked, this, &MainWindow::onCariRute);
    connect(btnTambahQueue, &QPushButton::clicked, this, &MainWindow::onTambahAntrean);
    connect(btnDequeue, &QPushButton::clicked, this, &MainWindow::onKunjungiBerikutnya);
    connect(btnUndoStack, &QPushButton::clicked, this, &MainWindow::onUndoRiwayat);
}

void MainWindow::renderTabel(const std::vector<Wisata> &data) {
    tableWisata->setRowCount(static_cast<int>(data.size()));
    for (int i = 0; i < static_cast<int>(data.size()); i++) {
        tableWisata->setItem(i, 0, new QTableWidgetItem(QString::number(data[i].id)));
        tableWisata->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(data[i].nama)));
        tableWisata->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(data[i].kategori)));
        tableWisata->setItem(i, 3, new QTableWidgetItem(QString::number(data[i].rating, 'f', 1)));
        tableWisata->setItem(i, 4, new QTableWidgetItem(QString::number(data[i].jarakUser, 'f', 1)));
    }
}

void MainWindow::onResetData() {
    comboSort->setCurrentIndex(0);
    editCari->clear();
    dataTampil = sistem.daftarWisata;
    renderTabel(dataTampil);
}

void MainWindow::onSortChanged(int index) {
    dataTampil = sistem.daftarWisata;
    if (index == 1 && !dataTampil.empty()) {
        sistem.mergeSortRating(dataTampil, 0, static_cast<int>(dataTampil.size()) - 1);
    } else if (index == 2) {
        sistem.insertionSortJarak(dataTampil);
    } else if (index == 3) {
        sistem.selectionSortNama(dataTampil);
    }
    renderTabel(dataTampil);
}

void MainWindow::onLinearSearch() {
    QString keyword = editCari->text().trimmed();
    if (keyword.isEmpty()) {
        QMessageBox::information(this, "Info", "Masukkan kata kunci pencarian terlebih dahulu.");
        return;
    }

    std::vector<int> idxHasil = sistem.linearSearch(sistem.daftarWisata, keyword.toStdString());
    if (idxHasil.empty()) {
        QMessageBox::warning(this, "Tidak Ditemukan", "Wisata dengan kata kunci tersebut tidak ditemukan.");
        return;
    }

    dataTampil.clear();
    for (int idx : idxHasil) {
        dataTampil.push_back(sistem.daftarWisata[idx]);
    }
    renderTabel(dataTampil);
}

void MainWindow::onBinarySearch() {
    QString namaPersis = editCari->text().trimmed();
    if (namaPersis.isEmpty()) {
        QMessageBox::information(this, "Info", "Masukkan nama lengkap wisata untuk Binary Search.");
        return;
    }

    // Binary search mewajibkan data terurut (menggunakan Selection Sort A-Z)
    std::vector<Wisata> sorted = sistem.daftarWisata;
    sistem.selectionSortNama(sorted);

    int pos = sistem.binarySearch(sorted, namaPersis.toStdString());
    if (pos == -1) {
        QMessageBox::warning(this, "Tidak Ditemukan",
                             "Nama persis tidak ditemukan. Pastikan ejaan lengkap (contoh: Istana Maimun).");
        return;
    }

    dataTampil = {sorted[pos]};
    renderTabel(dataTampil);
}

void MainWindow::onCariRute() {
    int src = comboAsal->currentData().toInt();
    int dst = comboTujuan->currentData().toInt();

    HasilRute hasil = sistem.dijkstraPriorityQueue(src, dst);
    if (!hasil.ditemukan) {
        browserRute->setText("Tidak ada jalur yang menghubungkan kedua lokasi tersebut.");
        return;
    }

    QStringList namaJalur;
    for (int id : hasil.jalur) {
        namaJalur << QString::fromStdString(sistem.daftarWisata[id].nama);
    }

    QString teksRute = namaJalur.join("  →  ");
    QString ringkasan = QString("<b>Rute Terpendek:</b><br>%1<br><br><b>Total Jarak:</b> %2 km")
                            .arg(teksRute)
                            .arg(QString::number(hasil.totalJarak, 'f', 1));
    browserRute->setHtml(ringkasan);

    // Push ke Stack Riwayat (LIFO)
    QString logStack = QString("%1 → %2 (%3 km)")
                           .arg(QString::fromStdString(sistem.daftarWisata[src].nama))
                           .arg(QString::fromStdString(sistem.daftarWisata[dst].nama))
                           .arg(QString::number(hasil.totalJarak, 'f', 1));
    stackRiwayat.push(logStack);
    renderStack();
}

void MainWindow::onTambahAntrean() {
    int row = tableWisata->currentRow();
    if (row < 0 || row >= static_cast<int>(dataTampil.size())) {
        QMessageBox::information(this, "Pilih Wisata", "Klik salah satu baris wisata pada tabel terlebih dahulu.");
        return;
    }

    queueItinerary.push(dataTampil[row]);
    renderQueue();
}

void MainWindow::onKunjungiBerikutnya() {
    if (queueItinerary.empty()) {
        QMessageBox::information(this, "Antrean Kosong", "Belum ada rencana kunjungan di dalam Queue.");
        return;
    }

    Wisata tujuan = queueItinerary.front();
    queueItinerary.pop();
    renderQueue();

    QMessageBox::information(this, "Berkunjung",
                             QString("Anda sekarang mengunjungi: %1 (Kategori: %2)")
                                 .arg(QString::fromStdString(tujuan.nama))
                                 .arg(QString::fromStdString(tujuan.kategori)));
}

void MainWindow::onUndoRiwayat() {
    if (stackRiwayat.empty()) {
        QMessageBox::information(this, "Riwayat Kosong", "Tidak ada riwayat rute di dalam Stack.");
        return;
    }
    stackRiwayat.pop();
    renderStack();
}

void MainWindow::renderQueue() {
    listQueue->clear();
    std::queue<Wisata> temp = queueItinerary;
    int urutan = 1;
    while (!temp.empty()) {
        Wisata w = temp.front();
        temp.pop();
        listQueue->addItem(QString("%1. %2 (%3 km)")
                               .arg(urutan++)
                               .arg(QString::fromStdString(w.nama))
                               .arg(QString::number(w.jarakUser, 'f', 1)));
    }
}

void MainWindow::renderStack() {
    listStack->clear();
    std::stack<QString> temp = stackRiwayat;
    while (!temp.empty()) {
        listStack->addItem("• " + temp.top());
        temp.pop();
    }
}