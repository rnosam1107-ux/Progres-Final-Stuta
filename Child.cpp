#include "Child.h"

void createListChild(ListChild &L) {
    L.first = NULL;
}

adrChild allocateChild(infotypeChild x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

void insertLastChild(ListChild &L, adrChild C) {
    if (L.first == NULL) {
        L.first = C;
    } else {
        adrChild Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

// C harus elemen yang ada di dalam list L.
// Relasi milik C harus dihapus lebih dulu.
void deleteChild(ListChild &L, adrChild C) {
    if (L.first == C) {                  // delete first
        L.first = C->next;
    } else {                             // delete after
        adrChild Q = L.first;
        while (Q->next != C) {
            Q = Q->next;
        }
        Q->next = C->next;
    }
    delete C;
}

adrChild findChild(ListChild L, string nomorPlat) {
    adrChild C = L.first;
    while (C != NULL && C->info.nomorPlat != nomorPlat) {
        C = C->next;
    }
    return C;
}

void printChild(adrChild C) {
    cout << C->info.nomorPlat << " | " << C->info.namaPemilik << " | "
         << C->info.jenisKendaraan << " | " << C->info.merek
         << " | Tahun: " << C->info.tahun << endl;
}

void showAllChild(ListChild L) {
    if (L.first == NULL) {
        cout << "Belum ada data kendaraan." << endl;
    }
    for (adrChild C = L.first; C != NULL; C = C->next) {
        printChild(C);
    }
}

