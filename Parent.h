#ifndef PARENT_H
#define PARENT_H

#include <string>
#include <iostream>
#include <limits>
using namespace std;

// Fungsi input bersama ditempatkan di header yang sudah ada agar
// proyek tidak memerlukan file Input.h dan Input.cpp terpisah.
inline string inputText(const string& pesan) {
    string nilai;
    cout << pesan;
    getline(cin, nilai);
    return nilai;
}

inline int inputInt(const string& pesan, int minimum = 0) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai && nilai >= minimum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "Input tidak valid. Masukkan angka minimal " << minimum << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


struct Parent {
    string idArea;
    string namaArea;
    string lokasi;
    int kapasitas;
    int tarifPerJam;
    Parent* next;
};

extern Parent* parentHead;

Parent* findParent(const string& id);
void insertParent();
void deleteParent();
void showAllParent();

#endif
