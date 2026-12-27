#ifndef CHILD_H
#define CHILD_H

#include <iostream>
#include <string>
using namespace std;

// Info element child berupa tipe bentukan
struct Kendaraan {
    string nomorPlat;
    string namaPemilik;
    string jenisKendaraan;
    string merek;
    int tahun;
};

typedef Kendaraan infotypeChild;
typedef struct elmChild *adrChild;

struct elmChild {
    infotypeChild info;
    adrChild next;
};

struct ListChild {
    adrChild first;
};

void createListChild(ListChild &L);
adrChild allocateChild(infotypeChild x);
void insertLastChild(ListChild &L, adrChild C);         // b
void deleteChild(ListChild &L, adrChild C);             // e
adrChild findChild(ListChild L, string nomorPlat);      // h
void printChild(adrChild C);
void showAllChild(ListChild L);                         // k

#endif

