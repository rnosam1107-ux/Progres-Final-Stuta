#include "Child.h"
#include "Relation.h"
#include <iostream>
using namespace std;

Child* childHead = NULL;

Child* findChild(const string& plat) {
    Child* c = childHead;
    while (c != NULL) {
        if (c->nomorPlat == plat) return c;
        c = c->next;
    }
    return NULL;
}

void insertChild() {
    cout << "\n--- TAMBAH KENDARAAN ---\n";
    string plat = inputText("Nomor plat: ");
    if (plat.empty() || findChild(plat) != NULL) {
        cout << "Nomor plat kosong atau sudah terdaftar.\n";
        return;
    }

    Child* c = new Child;
    c->nomorPlat = plat;
    c->namaPemilik = inputText("Nama pemilik: ");
    c->jenisKendaraan = inputText("Jenis kendaraan (Mobil/Motor): ");
    c->merek = inputText("Merek: ");
    c->tahun = inputInt("Tahun kendaraan: ", 1900);
    c->next = NULL;

    if (childHead == NULL) childHead = c;
    else {
        Child* bantu = childHead;
        while (bantu->next != NULL) bantu = bantu->next;
        bantu->next = c;
    }
    cout << "Kendaraan berhasil ditambahkan.\n";
}

void deleteChild() {
    cout << "\n--- HAPUS KENDARAAN ---\n";
    string plat = inputText("Nomor plat yang dihapus: ");
    Child* target = findChild(plat);
    if (target == NULL) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }

    // Hapus relasi terlebih dahulu agar tidak ada pointer Child yang menggantung.
    deleteRelationByChild(target);

    Child* current = childHead;
    Child* previous = NULL;
    while (current != NULL && current != target) {
        previous = current;
        current = current->next;
    }
    if (previous == NULL) childHead = target->next;
    else previous->next = target->next;
    delete target;
    cout << "Kendaraan dan seluruh transaksi terkait berhasil dihapus.\n";
}

void showAllChild() {
    cout << "\n--- DAFTAR KENDARAAN ---\n";
    if (childHead == NULL) {
        cout << "Belum ada data kendaraan.\n";
        return;
    }
    Child* c = childHead;
    while (c != NULL) {
        cout << c->nomorPlat << " | " << c->namaPemilik << " | "
             << c->jenisKendaraan << " | " << c->merek
             << " | Tahun: " << c->tahun << '\n';
        c = c->next;
    }
}
