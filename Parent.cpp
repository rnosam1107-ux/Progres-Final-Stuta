#include "Parent.h"
#include "Relation.h"
#include <iostream>
using namespace std;

Parent* parentHead = NULL;

Parent* findParent(const string& id) {
    Parent* p = parentHead;
    while (p != NULL) {
        if (p->idArea == id) return p;
        p = p->next;
    }
    return NULL;
}

void insertParent() {
    cout << "\n--- TAMBAH AREA PARKIR ---\n";
    string id = inputText("ID area: ");
    if (id.empty() || findParent(id) != NULL) {
        cout << "ID kosong atau sudah digunakan.\n";
        return;
    }

    Parent* p = new Parent;
    p->idArea = id;
    p->namaArea = inputText("Nama area: ");
    p->lokasi = inputText("Lokasi: ");
    p->kapasitas = inputInt("Kapasitas: ", 1);
    p->tarifPerJam = inputInt("Tarif per jam: ", 0);
    p->next = NULL;

    if (parentHead == NULL) parentHead = p;
    else {
        Parent* bantu = parentHead;
        while (bantu->next != NULL) bantu = bantu->next;
        bantu->next = p;
    }
    cout << "Area parkir berhasil ditambahkan.\n";
}

void deleteParent() {
    cout << "\n--- HAPUS AREA PARKIR ---\n";
    string id = inputText("ID area yang dihapus: ");
    Parent* target = findParent(id);
    if (target == NULL) {
        cout << "Area tidak ditemukan.\n";
        return;
    }

    // Hapus relasi terlebih dahulu agar tidak ada pointer Parent yang menggantung.
    deleteRelationByParent(target);

    Parent* current = parentHead;
    Parent* previous = NULL;
    while (current != NULL && current != target) {
        previous = current;
        current = current->next;
    }
    if (previous == NULL) parentHead = target->next;
    else previous->next = target->next;
    delete target;
    cout << "Area dan seluruh transaksi terkait berhasil dihapus.\n";
}

void showAllParent() {
    cout << "\n--- DAFTAR AREA PARKIR ---\n";
    if (parentHead == NULL) {
        cout << "Belum ada data area.\n";
        return;
    }
    Parent* p = parentHead;
    while (p != NULL) {
        cout << p->idArea << " | " << p->namaArea << " | " << p->lokasi
             << " | Kapasitas: " << p->kapasitas
             << " | Tarif/jam: " << p->tarifPerJam << '\n';
        p = p->next;
    }
}
