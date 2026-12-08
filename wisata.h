#ifndef WISATA_H
#define WISATA_H

#include <string>
#include <vector>
#include <QString>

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

// ================= IMPLEMENTASI MANDIRI: STACK (LINKED LIST - LIFO) =================
struct StackNode {
    QString data;
    StackNode *next;
    StackNode(const QString &val) : data(val), next(nullptr) {}
};

class ManualStack {
private:
    StackNode *topNode;

public:
    ManualStack() : topNode(nullptr) {}

    ~ManualStack() {
        while (!isEmpty()) pop();
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    void push(const QString &val) {
        StackNode *newNode = new StackNode(val);
        newNode->next = topNode;
        topNode = newNode;
    }

    void pop() {
        if (isEmpty()) return;
        StackNode *temp = topNode;
        topNode = topNode->next;
        delete temp;
    }

    QString top() const {
        return isEmpty() ? "" : topNode->data;
    }

    std::vector<QString> toVector() const {
        std::vector<QString> hasil;
        StackNode *curr = topNode;
        while (curr != nullptr) {
            hasil.push_back(curr->data);
            curr = curr->next;
        }
        return hasil;
    }
};

// ================= IMPLEMENTASI MANDIRI: QUEUE (LINKED LIST - FIFO) =================
struct QueueNode {
    Wisata data;
    QueueNode *next;
    QueueNode(const Wisata &val) : data(val), next(nullptr) {}
};

class ManualQueue {
private:
    QueueNode *frontNode;
    QueueNode *rearNode;

public:
    ManualQueue() : frontNode(nullptr), rearNode(nullptr) {}

    ~ManualQueue() {
        while (!isEmpty()) dequeue();
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void enqueue(const Wisata &val) {
        QueueNode *newNode = new QueueNode(val);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
    }

    void dequeue() {
        if (isEmpty()) return;
        QueueNode *temp = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
    }

    Wisata front() const {
        return frontNode->data;
    }

    std::vector<Wisata> toVector() const {
        std::vector<Wisata> hasil;
        QueueNode *curr = frontNode;
        while (curr != nullptr) {
            hasil.push_back(curr->data);
            curr = curr->next;
        }
        return hasil;
    }
};

#endif // WISATA_H