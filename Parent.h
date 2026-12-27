#ifndef PARENT_H
#define PARENT_H

#include <iostream>
#include <string>
using namespace std;

// Info element parent berupa tipe bentukan
struct Area {
    string idArea;
    string namaArea;
    string lokasi;
    int kapasitas;
    int tarifPerJam;
};

typedef Area infotypeParent;
typedef struct elmParent *adrParent;

struct elmParent {
    infotypeParent info;
    adrParent next;
};

struct ListParent {
    adrParent first;
};

void createListParent(ListParent &L);
adrParent allocateParent(infotypeParent x);
void insertLastParent(ListParent &L, adrParent P);      // a
void deleteParent(ListParent &L, adrParent P);          // d
adrParent findParent(ListParent L, string idArea);      // g
void printParent(adrParent P);
void showAllParent(ListParent L);                       // j

#endif
