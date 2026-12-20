#include "Relation.h"
#include <iostream>
using namespace std;

Relation* relationHead = NULL;

Relation* findRelation(const string& id) {
    Relation* r = relationHead;
    while (r != NULL) {
        if (r->idTransaksi == id) return r;
        r = r->next;
    }
    return NULL;
}

bool pasanganSudahAda(Parent* p, Child* c) {
    Relation* r = relationHead;
    while (r != NULL) {
        if (r->parent == p && r->child == c) return true;
        r = r->next;
    }
    return false;
}

void insertRelation() {
    cout << "\n--- TAMBAH TRANSAKSI PARKIR ---\n";
    string id = inputText("ID transaksi: ");
    if (id.empty() || findRelation(id) != NULL) {
        cout << "ID transaksi kosong atau sudah digunakan.\n";
        return;
    }

    Parent* p = findParent(inputText("ID area: "));
    if (p == NULL) {
        cout << "Area tidak ditemukan.\n";
        return;
    }

    Child* c = findChild(inputText("Nomor plat kendaraan: "));
    if (c == NULL) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }

    if (pasanganSudahAda(p, c)) {
        cout << "Pasangan area dan kendaraan tersebut sudah tercatat.\n";
        return;
    }

    Relation* r = new Relation;
    r->idTransaksi = id;
    r->tanggal = inputText("Tanggal (DD-MM-YYYY): ");
    r->jamMasuk = inputText("Jam masuk: ");
    r->jamKeluar = inputText("Jam keluar (isi '-' jika belum keluar): ");
    r->durasi = inputInt("Durasi parkir (jam): ", 0);
    r->totalBiaya = inputInt("Total biaya: ", 0);
    r->status = inputText("Status (Berlangsung/Selesai): ");
    r->parent = p;
    r->child = c;
    r->next = relationHead;
    relationHead = r;

    cout << "Transaksi berhasil ditambahkan.\n";
}

void deleteRelationByParent(Parent* target) {
    Relation* current = relationHead;
    Relation* previous = NULL;
    while (current != NULL) {
        if (current->parent == target) {
            Relation* hapus = current;
            current = current->next;
            if (previous == NULL) relationHead = current;
            else previous->next = current;
            delete hapus;
        } else {
            previous = current;
            current = current->next;
        }
    }
}

void deleteRelationByChild(Child* target) {
    Relation* current = relationHead;
    Relation* previous = NULL;
    while (current != NULL) {
        if (current->child == target) {
            Relation* hapus = current;
            current = current->next;
            if (previous == NULL) relationHead = current;
            else previous->next = current;
            delete hapus;
        } else {
            previous = current;
            current = current->next;
        }
    }
}

void deleteRelation() {
    string id = inputText("ID transaksi yang dihapus: ");
    Relation* current = relationHead;
    Relation* previous = NULL;
    while (current != NULL && current->idTransaksi != id) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        cout << "Transaksi tidak ditemukan.\n";
        return;
    }
    if (previous == NULL) relationHead = current->next;
    else previous->next = current->next;
    delete current;
    cout << "Transaksi berhasil dihapus.\n";
}

void checkRelation() {
    Parent* p = findParent(inputText("ID area: "));
    Child* c = findChild(inputText("Nomor plat: "));
    if (p == NULL || c == NULL) {
        cout << "Area atau kendaraan tidak ditemukan.\n";
    } else if (pasanganSudahAda(p, c)) {
        cout << "Area dan kendaraan memiliki relasi.\n";
    } else {
        cout << "Area dan kendaraan belum memiliki relasi.\n";
    }
}

void showAllRelation() {
    cout << "\n--- DAFTAR TRANSAKSI / RELATION ---\n";
    if (relationHead == NULL) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    Relation* r = relationHead;
    while (r != NULL) {
        cout << r->idTransaksi << " | Area: " << r->parent->idArea
             << " - " << r->parent->namaArea
             << " | Kendaraan: " << r->child->nomorPlat
             << " | Tanggal: " << r->tanggal
             << " | Masuk: " << r->jamMasuk
             << " | Keluar: " << r->jamKeluar
             << " | Durasi: " << r->durasi << " jam"
             << " | Biaya: " << r->totalBiaya
             << " | Status: " << r->status << '\n';
        r = r->next;
    }
}

void showChildByParent() {
    Parent* p = findParent(inputText("ID area: "));
    if (p == NULL) {
        cout << "Area tidak ditemukan.\n";
        return;
    }
    cout << "\nKendaraan yang berelasi dengan " << p->namaArea << ":\n";
    bool ada = false;
    Relation* r = relationHead;
    while (r != NULL) {
        if (r->parent == p) {
            cout << "- " << r->child->nomorPlat << " | "
                 << r->child->namaPemilik << " | Transaksi: "
                 << r->idTransaksi << " | Status: " << r->status << '\n';
            ada = true;
        }
        r = r->next;
    }
    if (!ada) cout << "Belum ada kendaraan yang berelasi.\n";
}

void showParentByChild() {
    Child* c = findChild(inputText("Nomor plat: "));
    if (c == NULL) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }
    cout << "\nArea yang berelasi dengan kendaraan " << c->nomorPlat << ":\n";
    bool ada = false;
    Relation* r = relationHead;
    while (r != NULL) {
        if (r->child == c) {
            cout << "- " << r->parent->idArea << " | "
                 << r->parent->namaArea << " | Transaksi: "
                 << r->idTransaksi << " | Status: " << r->status << '\n';
            ada = true;
        }
        r = r->next;
    }
    if (!ada) cout << "Kendaraan belum memiliki relasi.\n";
}

void showAllParentWithRelations() {
    cout << "\n--- SEMUA AREA BESERTA KENDARAAN DAN TRANSAKSI ---\n";
    Parent* p = parentHead;
    if (p == NULL) {
        cout << "Belum ada data area.\n";
        return;
    }
    while (p != NULL) {
        cout << "\n[" << p->idArea << "] " << p->namaArea
             << " | Kapasitas: " << p->kapasitas << '\n';
        bool ada = false;
        Relation* r = relationHead;
        while (r != NULL) {
            if (r->parent == p) {
                cout << "  -> " << r->child->nomorPlat << " ("
                     << r->child->namaPemilik << ") | TRX: "
                     << r->idTransaksi << " | " << r->tanggal
                     << " | " << r->status << " | Rp" << r->totalBiaya << '\n';
                ada = true;
            }
            r = r->next;
        }
        if (!ada) cout << "  Belum memiliki transaksi.\n";
        p = p->next;
    }
}

void showAllChildWithRelations() {
    cout << "\n--- SEMUA KENDARAAN BESERTA AREA DAN TRANSAKSI ---\n";
    Child* c = childHead;
    if (c == NULL) {
        cout << "Belum ada data kendaraan.\n";
        return;
    }
    while (c != NULL) {
        cout << "\n[" << c->nomorPlat << "] " << c->namaPemilik
             << " | " << c->jenisKendaraan << '\n';
        bool ada = false;
        Relation* r = relationHead;
        while (r != NULL) {
            if (r->child == c) {
                cout << "  -> " << r->parent->idArea << " ("
                     << r->parent->namaArea << ") | TRX: "
                     << r->idTransaksi << " | " << r->tanggal
                     << " | " << r->status << " | Rp" << r->totalBiaya << '\n';
                ada = true;
            }
            r = r->next;
        }
        if (!ada) cout << "  Belum memiliki transaksi.\n";
        c = c->next;
    }
}

void countChildByParent() {
    Parent* p = findParent(inputText("ID area: "));
    if (p == NULL) {
        cout << "Area tidak ditemukan.\n";
        return;
    }
    int jumlah = 0;
    Relation* r = relationHead;
    while (r != NULL) {
        if (r->parent == p) jumlah++;
        r = r->next;
    }
    cout << "Jumlah kendaraan yang berelasi dengan " << p->namaArea
         << " adalah " << jumlah << ".\n";
}


// ============================================================
// PROGRESS 3
// Fitur q: menghitung jumlah Parent unik yang berelasi dengan Child.
// ============================================================
void countParentByChild() {
    Child* c = findChild(inputText("Nomor plat kendaraan: "));
    if (c == NULL) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }

    int jumlah = 0;
    Relation* r = relationHead;
    while (r != NULL) {
        if (r->child == c) {
            bool sudahDihitung = false;
            Relation* cek = relationHead;
            while (cek != r) {
                if (cek->child == c && cek->parent == r->parent) {
                    sudahDihitung = true;
                    break;
                }
                cek = cek->next;
            }
            if (!sudahDihitung) jumlah++;
        }
        r = r->next;
    }

    cout << "Jumlah area parkir unik yang berelasi dengan kendaraan "
         << c->nomorPlat << " adalah " << jumlah << ".\n";
}

// ============================================================
// PROGRESS 3
// Fitur r: menghitung Child yang tidak memiliki Parent/Relation.
// ============================================================
void countChildWithoutParent() {
    int jumlah = 0;
    Child* c = childHead;

    while (c != NULL) {
        bool memilikiParent = false;
        Relation* r = relationHead;
        while (r != NULL) {
            if (r->child == c) {
                memilikiParent = true;
                break;
            }
            r = r->next;
        }
        if (!memilikiParent) jumlah++;
        c = c->next;
    }

    cout << "Jumlah kendaraan yang tidak memiliki Parent/relasi: "
         << jumlah << ".\n";
}

// ============================================================
// PROGRESS 3
// Fitur s: menghitung Parent yang tidak memiliki Child/Relation.
// ============================================================
void countParentWithoutChild() {
    int jumlah = 0;
    Parent* p = parentHead;

    while (p != NULL) {
        bool memilikiChild = false;
        Relation* r = relationHead;
        while (r != NULL) {
            if (r->parent == p) {
                memilikiChild = true;
                break;
            }
            r = r->next;
        }
        if (!memilikiChild) jumlah++;
        p = p->next;
    }

    cout << "Jumlah area parkir yang tidak memiliki Child/relasi: "
         << jumlah << ".\n";
}

// ============================================================
// PROGRESS 3
// Fitur t: mengubah pointer Child atau Parent pada Relation terpilih.
// Struktur list dan implementasi fitur Progress 2 tetap dipertahankan.
// ============================================================
void editRelation() {
    cout << "\n--- EDIT RELASI / TRANSAKSI ---\n";
    string id = inputText("ID transaksi yang akan diedit: ");
    Relation* target = findRelation(id);

    if (target == NULL) {
        cout << "Transaksi tidak ditemukan.\n";
        return;
    }

    cout << "Transaksi ditemukan: " << target->idTransaksi
         << " | Area: " << target->parent->idArea
         << " | Kendaraan: " << target->child->nomorPlat << '\n';
    cout << "1. Ganti Child (kendaraan) pada transaksi\n";
    cout << "2. Ganti Parent (area parkir) pada transaksi\n";
    int pilihan = inputInt("Pilih jenis perubahan: ", 1);
    if (pilihan != 1 && pilihan != 2) {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    if (pilihan == 1) {
        Child* baru = findChild(inputText("Nomor plat kendaraan pengganti: "));
        if (baru == NULL) {
            cout << "Kendaraan pengganti tidak ditemukan.\n";
            return;
        }

        // Pertahankan aturan Progress 2: satu pasangan area-kendaraan
        // hanya dicatat satu kali. Abaikan transaksi yang sedang diedit.
        Relation* cek = relationHead;
        while (cek != NULL) {
            if (cek != target && cek->parent == target->parent && cek->child == baru) {
                cout << "Pasangan area dan kendaraan tersebut sudah tercatat pada transaksi lain.\n";
                return;
            }
            cek = cek->next;
        }

        target->child = baru;
        cout << "Child pada transaksi berhasil diganti.\n";
    } else {
        Parent* baru = findParent(inputText("ID area parkir pengganti: "));
        if (baru == NULL) {
            cout << "Area parkir pengganti tidak ditemukan.\n";
            return;
        }

        // Pertahankan aturan Progress 2: satu pasangan area-kendaraan
        // hanya dicatat satu kali. Abaikan transaksi yang sedang diedit.
        Relation* cek = relationHead;
        while (cek != NULL) {
            if (cek != target && cek->parent == baru && cek->child == target->child) {
                cout << "Pasangan area dan kendaraan tersebut sudah tercatat pada transaksi lain.\n";
                return;
            }
            cek = cek->next;
        }

        target->parent = baru;
        cout << "Parent pada transaksi berhasil diganti.\n";
    }
}

void cleanupRelations() {
    while (relationHead != NULL) {
        Relation* hapus = relationHead;
        relationHead = relationHead->next;
        delete hapus;
    }
}
