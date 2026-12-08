#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTextBrowser>
#include <QListWidget>
#include <stack>
#include <queue>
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
    void onTambahAntrean();
    void onKunjungiBerikutnya();
    void onUndoRiwayat();

private:
    SistemWisata sistem;
    std::vector<Wisata> dataTampil;

    // Materi Tambahan: Stack (Riwayat Rute) & Queue (Antrean Itinerary)
    std::stack<QString> stackRiwayat;
    std::queue<Wisata> queueItinerary;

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
    void renderTabel(const std::vector<Wisata> &data);
    void renderQueue();
    void renderStack();
};

#endif // MAINWINDOW_H