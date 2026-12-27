#include "Relation.h"

void createListRelation(ListRelation &L) {
    L.first = NULL;
}

adrRelation allocateRelation(infotypeRelation x, adrParent P, adrChild C) {
    adrRelation R = new elmRelation;
    R->info = x;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}

void insertFirstRelation(ListRelation &L, adrRelation R) {
    R->next = L.first;
    L.first = R;
}

void deleteRelation(ListRelation &L, adrRelation R) {
    if (L.first == R) {
        L.first = R->next;
    } else {
        adrRelation Q = L.first;
        while (Q->next != R) {
            Q = Q->next;
        }
        Q->next = R->next;
    }
    delete R;
}

void deleteRelationByParent(ListRelation &L, adrParent P) {
    adrRelation R = L.first;
    while (R != NULL) {
        adrRelation berikut = R->next;   // simpan sebelum R dihapus
        if (R->parent == P) {
            deleteRelation(L, R);
        }
        R = berikut;
    }
}

void deleteRelationByChild(ListRelation &L, adrChild C) {
    adrRelation R = L.first;
    while (R != NULL) {
        adrRelation berikut = R->next;
        if (R->child == C) {
            deleteRelation(L, R);
        }
        R = berikut;
    }
}

adrRelation findRelationById(ListRelation L, string idTransaksi) {
    adrRelation R = L.first;
    while (R != NULL && R->info.idTransaksi != idTransaksi) {
        R = R->next;
    }
    return R;
}

adrRelation findRelation(ListRelation L, adrParent P, adrChild C) {
    adrRelation R = L.first;
    while (R != NULL && !(R->parent == P && R->child == C)) {
        R = R->next;
    }
    return R;
}

void printRelation(adrRelation R) {
    cout << "     TRX " << R->info.idTransaksi << " | " << R->info.tanggal
         << " | " << R->info.jamMasuk << " - " << R->info.jamKeluar
         << " | " << R->info.durasi << " jam | Rp" << R->info.totalBiaya
         << " | " << R->info.status << endl;
}

void showChildOfParent(ListRelation L, adrParent P) {
    bool ada = false;
    for (adrRelation R = L.first; R != NULL; R = R->next) {
        if (R->parent == P) {
            cout << "  -> ";
            printChild(R->child);
            ada = true;
        }
    }
    if (!ada) {
        cout << "  Belum ada kendaraan." << endl;
    }
}

void showParentOfChild(ListRelation L, adrChild C) {
    bool ada = false;
    for (adrRelation R = L.first; R != NULL; R = R->next) {
        if (R->child == C) {
            cout << "  -> ";
            printParent(R->parent);
            ada = true;
        }
    }
    if (!ada) {
        cout << "  Belum ada area." << endl;
    }
}

void showParentWithChild(ListParent LP, ListRelation LR) {
    if (LP.first == NULL) {
        cout << "Belum ada data area." << endl;
    }
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        printParent(P);
        for (adrRelation R = LR.first; R != NULL; R = R->next) {
            if (R->parent == P) {
                cout << "  -> ";
                printChild(R->child);
                printRelation(R);
            }
        }
        if (countChildOfParent(LR, P) == 0) {
            cout << "  Belum ada kendaraan." << endl;
        }
    }
}

void showChildWithParent(ListChild LC, ListRelation LR) {
    if (LC.first == NULL) {
        cout << "Belum ada data kendaraan." << endl;
    }
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        printChild(C);
        for (adrRelation R = LR.first; R != NULL; R = R->next) {
            if (R->child == C) {
                cout << "  -> ";
                printParent(R->parent);
                printRelation(R);
            }
        }
        if (countParentOfChild(LR, C) == 0) {
            cout << "  Belum ada area." << endl;
        }
    }
}

// Pasangan area-kendaraan unik, jadi jumlah relasi = jumlah child
int countChildOfParent(ListRelation L, adrParent P) {
    int jumlah = 0;
    for (adrRelation R = L.first; R != NULL; R = R->next) {
        if (R->parent == P) {
            jumlah++;
        }
    }
    return jumlah;
}

int countParentOfChild(ListRelation L, adrChild C) {
    int jumlah = 0;
    for (adrRelation R = L.first; R != NULL; R = R->next) {
        if (R->child == C) {
            jumlah++;
        }
    }
    return jumlah;
}

int countChildWithoutParent(ListChild LC, ListRelation LR) {
    int jumlah = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (countParentOfChild(LR, C) == 0) {
            jumlah++;
        }
    }
    return jumlah;
}

int countParentWithoutChild(ListParent LP, ListRelation LR) {
    int jumlah = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        if (countChildOfParent(LR, P) == 0) {
            jumlah++;
        }
    }
    return jumlah;
}

// Hanya transaksi Berlangsung yang menempati tempat parkir
int countKendaraanParkir(ListRelation L, adrParent P) {
    int jumlah = 0;
    for (adrRelation R = L.first; R != NULL; R = R->next) {
        if (R->parent == P && R->info.status == "Berlangsung") {
            jumlah++;
        }
    }
    return jumlah;
}

bool isAreaPenuh(ListRelation L, adrParent P) {
    return countKendaraanParkir(L, P) >= P->info.kapasitas;
}

long long hitungBiaya(int durasi, adrParent P) {
    return static_cast<long long>(durasi) * P->info.tarifPerJam;
}

// Mengganti child dari parent tertentu
bool editChildOfParent(ListRelation &L, adrParent P, adrChild lama, adrChild baru) {
    adrRelation R = findRelation(L, P, lama);
    if (R == NULL || findRelation(L, P, baru) != NULL) {
        return false;
    }
    R->child = baru;
    return true;
}

// Mengganti parent dari child tertentu
bool editParentOfChild(ListRelation &L, adrChild C, adrParent lama, adrParent baru) {
    adrRelation R = findRelation(L, lama, C);
    if (R == NULL || findRelation(L, baru, C) != NULL) {
        return false;
    }
    if (R->info.status == "Berlangsung" && isAreaPenuh(L, baru)) {
        return false;
    }
    R->parent = baru;
    R->info.totalBiaya = hitungBiaya(R->info.durasi, baru);  // ikut tarif baru
    return true;
}
