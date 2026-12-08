#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTextBrowser>
#include <QListWidget>
#include "algoritma.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onResetData();
    void onSortChanged(int index);
    void onLinearSearch();
    void onBinarySearch();
    void onCariRute();
    void onLihatGraph();
    void onTambahAntrean();
    void onKunjungiBerikutnya();
    void onUndoRiwayat();

private:
    SistemWisata sistem;
    std::vector<Wisata> dataTampil;

    // Struktur Data Tambahan Mandiri (Linked-List Based)
    ManualStack stackRiwayat;
    ManualQueue queueItinerary;

    // Komponen UI Qt Widgets
    QTableWidget *tableWisata;
    QComboBox *comboSort;
    QLineEdit *editCari;
    QComboBox *comboAsal;
    QComboBox *comboTujuan;
    QTextBrowser *browserRute;
    QListWidget *listQueue;
    QListWidget *listStack;

    void setupUI();
    void applyStyles();
    void renderTabel(const std::vector<Wisata> &data);
    void renderQueue();
    void renderStack();
};

#endif // MAINWINDOW_H