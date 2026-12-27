#ifndef RELATION_H
#define RELATION_H

#include "Parent.h"
#include "Child.h"

struct Transaksi {
    string idTransaksi;
    string tanggal;
    string jamMasuk;
    string jamKeluar;
    string status;
    int durasi;
    long long totalBiaya;   // durasi x tarif per jam area
};

typedef Transaksi infotypeRelation;
typedef struct elmRelation *adrRelation;

// Tipe B: node relasi menunjuk ke satu parent dan satu child
struct elmRelation {
    infotypeRelation info;
    adrParent parent;
    adrChild child;
    adrRelation next;
};

struct ListRelation {
    adrRelation first;
};

void createListRelation(ListRelation &L);
adrRelation allocateRelation(infotypeRelation x, adrParent P, adrChild C);
void insertFirstRelation(ListRelation &L, adrRelation R);                  // c
void deleteRelation(ListRelation &L, adrRelation R);                       // f
void deleteRelationByParent(ListRelation &L, adrParent P);                 // d
void deleteRelationByChild(ListRelation &L, adrChild C);                   // e
adrRelation findRelationById(ListRelation L, string idTransaksi);
adrRelation findRelation(ListRelation L, adrParent P, adrChild C);         // i
void printRelation(adrRelation R);
void showChildOfParent(ListRelation L, adrParent P);                       // l
void showParentOfChild(ListRelation L, adrChild C);                        // m
void showParentWithChild(ListParent LP, ListRelation LR);                  // n
void showChildWithParent(ListChild LC, ListRelation LR);                   // o
int countChildOfParent(ListRelation L, adrParent P);                       // p
int countParentOfChild(ListRelation L, adrChild C);                        // q
int countKendaraanParkir(ListRelation L, adrParent P);     // status Berlangsung
bool isAreaPenuh(ListRelation L, adrParent P);
long long hitungBiaya(int durasi, adrParent P);
int countChildWithoutParent(ListChild LC, ListRelation LR);                // r
int countParentWithoutChild(ListParent LP, ListRelation LR);               // s
bool editChildOfParent(ListRelation &L, adrParent P, adrChild lama, adrChild baru);    // t
bool editParentOfChild(ListRelation &L, adrChild C, adrParent lama, adrParent baru);   // t

#endif
