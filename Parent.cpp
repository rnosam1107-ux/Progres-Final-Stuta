#include "Parent.h"

void createListParent(ListParent &L) {
    L.first = NULL;
}

adrParent allocateParent(infotypeParent x) {
    adrParent P = new elmParent;
    P->info = x;
    P->next = NULL;
    return P;
}

void insertLastParent(ListParent &L, adrParent P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

// P harus elemen yang ada di dalam list L.
// Relasi milik P harus dihapus lebih dulu.
void deleteParent(ListParent &L, adrParent P) {
    if (L.first == P) {                  // delete first
        L.first = P->next;
    } else {                             // delete after
        adrParent Q = L.first;
        while (Q->next != P) {
            Q = Q->next;
        }
        Q->next = P->next;
    }
    delete P;
}

adrParent findParent(ListParent L, string idArea) {
    adrParent P = L.first;
    while (P != NULL && P->info.idArea != idArea) {
        P = P->next;
    }
    return P;
}

void printParent(adrParent P) {
    cout << P->info.idArea << " | " << P->info.namaArea << " | " << P->info.lokasi
         << " | Kapasitas: " << P->info.kapasitas
         << " | Tarif/jam: " << P->info.tarifPerJam << endl;
}

void showAllParent(ListParent L) {
    if (L.first == NULL) {
        cout << "Belum ada data area." << endl;
    }
    for (adrParent P = L.first; P != NULL; P = P->next) {
        printParent(P);
    }
}
