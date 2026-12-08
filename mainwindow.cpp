#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    dataTampil = sistem.daftarWisata;
    setupUI();
    applyStyles();
    renderTabel(dataTampil);
}

MainWindow::~MainWindow() {}

void MainWindow::applyStyles() {
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f4f6f9;
        }
        QMessageBox {
            background-color: #ffffff;
            color: #0f172a;
        }
        QMessageBox QLabel {
            color: #0f172a;
            background-color: transparent;
            font-weight: normal;
        }
        QLabel {
            color: #0f172a;
            font-weight: bold;
        }
        QGroupBox {
            font-weight: bold;
            font-size: 13px;
            color: #1e293b;
            border: 1px solid #cbd5e1;
            border-radius: 8px;
            margin-top: 12px;
            padding-top: 14px;
            background-color: #ffffff;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
        }
        QPushButton {
            background-color: #2563eb;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 6px 12px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #1d4ed8;
        }
        QPushButton:pressed {
            background-color: #1e40af;
        }
        QPushButton#btnSecondary {
            background-color: #475569;
        }
        QPushButton#btnSecondary:hover {
            background-color: #334155;
        }
        QPushButton#btnSuccess {
            background-color: #059669;
            padding: 8px;
        }
        QPushButton#btnSuccess:hover {
            background-color: #047857;
        }
        QPushButton#btnDanger {
            background-color: #dc2626;
        }
        QPushButton#btnDanger:hover {
            background-color: #b91c1c;
        }
        QLineEdit, QComboBox {
            padding: 6px;
            border: 1px solid #cbd5e1;
            border-radius: 6px;
            background-color: #f8fafc;
            color: #0f172a;
        }
        QComboBox QAbstractItemView {
            background-color: #ffffff;
            color: #0f172a;
            selection-background-color: #dbeafe;
            selection-color: #1e3a8a;
        }
        QTableWidget {
            border: 1px solid #cbd5e1;
            border-radius: 6px;
            background-color: #ffffff;
            color: #0f172a;
            gridline-color: #e2e8f0;
            selection-background-color: #dbeafe;
            selection-color: #1e3a8a;
        }
        QTableWidget::item {
            color: #0f172a;
            padding: 4px;
        }
        QHeaderView::section {
            background-color: #1e293b;
            color: white;
            padding: 6px;
            font-weight: bold;
            border: none;
        }
        QTextBrowser, QListWidget {
            border: 1px solid #cbd5e1;
            border-radius: 6px;
            background-color: #f8fafc;
            color: #0f172a;
            padding: 4px;
        }
    )");
}


void MainWindow::setupUI() {
    setWindowTitle("Peta Wisata Kota Medan - Projek Akhir Struktur Data (Qt C++)");
    resize(1240, 740);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setSpacing(14);
    mainLayout->setContentsMargins(14, 14, 14, 14);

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
    btnReset->setObjectName("btnSecondary");
    sortRow->addWidget(comboSort, 1);
    sortRow->addWidget(btnReset);
    filterLayout->addLayout(sortRow);

    // Baris Searching
    QHBoxLayout *searchRow = new QHBoxLayout();
    editCari = new QLineEdit();
    editCari->setPlaceholderText("Ketik kata kunci (Linear) atau nama lengkap persis (Binary)...");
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
    tableWisata->setColumnWidth(0, 45);
    tableWisata->setColumnWidth(2, 110);
    tableWisata->setColumnWidth(3, 70);
    tableWisata->setColumnWidth(4, 115);
    tableWisata->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWisata->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWisata->verticalHeader()->setVisible(false);
    leftLayout->addWidget(tableWisata, 1);

    // Tombol Tambah ke Queue Itinerary
    QPushButton *btnTambahQueue = new QPushButton("+ Masukkan Wisata Terpilih ke Antrean Kunjungan (Manual Queue)");
    btnTambahQueue->setObjectName("btnSuccess");
    leftLayout->addWidget(btnTambahQueue);

    mainLayout->addLayout(leftLayout, 3);

    // ================= PANEL KANAN: GRAPH DIJKSTRA, QUEUE & STACK =================
    QVBoxLayout *rightLayout = new QVBoxLayout();

    // 1. Graph & Dijkstra (Priority Queue)
    QGroupBox *groupGraph = new QGroupBox("Rute Terpendek & Jaringan Graph (Dijkstra Priority Queue)");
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

    QHBoxLayout *graphBtnRow = new QHBoxLayout();
    QPushButton *btnRute = new QPushButton("Hitung Rute Terpendek");
    QPushButton *btnLihatGraph = new QPushButton("Lihat Koneksi Graph");
    btnLihatGraph->setObjectName("btnSecondary");
    graphBtnRow->addWidget(btnRute, 2);
    graphBtnRow->addWidget(btnLihatGraph, 1);
    graphLayout->addLayout(graphBtnRow);

    browserRute = new QTextBrowser();
    browserRute->setMaximumHeight(150);
    browserRute->setPlaceholderText("Hasil jalur rute terpendek atau daftar koneksi antar simpul graph akan tampil di sini...");
    graphLayout->addWidget(browserRute);

    rightLayout->addWidget(groupGraph);

    // 2. Manual Queue (Antrean Itinerary)
    QGroupBox *groupQueue = new QGroupBox("Rencana Kunjungan Wisata (Manual Queue - FIFO)");
    QVBoxLayout *queueLayout = new QVBoxLayout(groupQueue);
    listQueue = new QListWidget();
    QPushButton *btnDequeue = new QPushButton("Kunjungi Destinasi Pertama (Dequeue)");
    btnDequeue->setObjectName("btnSuccess");
    queueLayout->addWidget(listQueue);
    queueLayout->addWidget(btnDequeue);
    rightLayout->addWidget(groupQueue);

    // 3. Manual Stack (Riwayat Pengecekan Rute)
    QGroupBox *groupStack = new QGroupBox("Riwayat Pencarian Rute (Manual Stack - LIFO)");
    QVBoxLayout *stackLayout = new QVBoxLayout(groupStack);
    listStack = new QListWidget();
    QPushButton *btnUndoStack = new QPushButton("Hapus Riwayat Terakhir (Pop / Undo)");
    btnUndoStack->setObjectName("btnDanger");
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
    connect(btnLihatGraph, &QPushButton::clicked, this, &MainWindow::onLihatGraph);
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

    QStringList segmenJalur;
    for (size_t i = 0; i < hasil.jalur.size(); i++) {
        int id = hasil.jalur[i];
        QString nama = QString::fromStdString(sistem.daftarWisata[id].nama);
        if (i + 1 < hasil.jalur.size()) {
            int nextId = hasil.jalur[i + 1];
            double bobot = sistem.adj[id][nextId];
            segmenJalur << QString("%1 <i>(%2 km)</i>").arg(nama).arg(QString::number(bobot, 'f', 1));
        } else {
            segmenJalur << nama;
        }
    }

    QString teksRute = segmenJalur.join("  →  ");
    QString ringkasan = QString("<b>Rute Terpendek (Dijkstra Priority Queue):</b><br>%1<br><br><b>Total Jarak:</b> %2 km")
                            .arg(teksRute)
                            .arg(QString::number(hasil.totalJarak, 'f', 1));
    browserRute->setHtml(ringkasan);

    // Push ke Manual Stack Riwayat (LIFO)
    QString logStack = QString("%1 → %2 (%3 km)")
                           .arg(QString::fromStdString(sistem.daftarWisata[src].nama))
                           .arg(QString::fromStdString(sistem.daftarWisata[dst].nama))
                           .arg(QString::number(hasil.totalJarak, 'f', 1));
    stackRiwayat.push(logStack);
    renderStack();
}

void MainWindow::onLihatGraph() {
    QString html = "<b>Daftar Koneksi Antar Simpul Graph (Adjacency List):</b><br><br>";
    for (int i = 0; i < SistemWisata::N; i++) {
        QStringList tetangga;
        for (int j = 0; j < SistemWisata::N; j++) {
            if (i != j && sistem.adj[i][j] < sistem.INF) {
                tetangga << QString("%1 (%2 km)")
                .arg(QString::fromStdString(sistem.daftarWisata[j].nama))
                    .arg(QString::number(sistem.adj[i][j], 'f', 1));
            }
        }
        html += QString("<b>[%1] %2</b> → %3<br>")
                    .arg(i)
                    .arg(QString::fromStdString(sistem.daftarWisata[i].nama))
                    .arg(tetangga.join(", "));
    }
    browserRute->setHtml(html);
}

void MainWindow::onTambahAntrean() {
    int row = tableWisata->currentRow();
    if (row < 0 || row >= static_cast<int>(dataTampil.size())) {
        QMessageBox::information(this, "Pilih Wisata", "Klik salah satu baris wisata pada tabel terlebih dahulu.");
        return;
    }

    queueItinerary.enqueue(dataTampil[row]);
    renderQueue();
}

void MainWindow::onKunjungiBerikutnya() {
    if (queueItinerary.isEmpty()) {
        QMessageBox::information(this, "Antrean Kosong", "Belum ada rencana kunjungan di dalam Queue.");
        return;
    }

    Wisata tujuan = queueItinerary.front();
    queueItinerary.dequeue();
    renderQueue();

    QMessageBox::information(this, "Berkunjung",
                             QString("Anda sekarang mengunjungi: %1 (Kategori: %2)")
                                 .arg(QString::fromStdString(tujuan.nama))
                                 .arg(QString::fromStdString(tujuan.kategori)));
}

void MainWindow::onUndoRiwayat() {
    if (stackRiwayat.isEmpty()) {
        QMessageBox::information(this, "Riwayat Kosong", "Tidak ada riwayat rute di dalam Stack.");
        return;
    }
    stackRiwayat.pop();
    renderStack();
}

void MainWindow::renderQueue() {
    listQueue->clear();
    std::vector<Wisata> items = queueItinerary.toVector();
    for (size_t i = 0; i < items.size(); i++) {
        listQueue->addItem(QString("%1. %2 (%3 km)")
                               .arg(i + 1)
                               .arg(QString::fromStdString(items[i].nama))
                               .arg(QString::number(items[i].jarakUser, 'f', 1)));
    }
}

void MainWindow::renderStack() {
    listStack->clear();
    std::vector<QString> items = stackRiwayat.toVector();
    for (const QString &item : items) {
        listStack->addItem("• " + item);
    }
}