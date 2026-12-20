#include <iostream>
#include "Parent.h"
#include "Child.h"
#include "Relation.h"
using namespace std;

void menu() {
    cout << "\n========== SMARTPARK NEXUS - PROGRESS 3 ==========\n"
         << " 1. Insert Area Parkir (a)\n"
         << " 2. Insert Kendaraan (b)\n"
         << " 3. Insert Transaksi (c)\n"
         << " 4. Delete Area Parkir (d)\n"
         << " 5. Delete Kendaraan (e)\n"
         << " 6. Delete Transaksi (f)\n"
         << " 7. Find Area Parkir (g)\n"
         << " 8. Find Kendaraan (h)\n"
         << " 9. Cek Relasi Area-Kendaraan (i)\n"
         << "10. Show Semua Area (j)\n"
         << "11. Show Semua Kendaraan (k)\n"
         << "12. Show Kendaraan dari Area (l)\n"
         << "13. Show Area dari Kendaraan (m)\n"
         << "14. Show Semua Area beserta Kendaraan (n)\n"
         << "15. Show Semua Kendaraan beserta Area (o)\n"
         << "16. Count Kendaraan pada Area (p)\n"
         << "17. Show Semua Transaksi (pemeriksaan)\n"
         << "18. Count Area pada Kendaraan (q)\n"
         << "19. Count Kendaraan tanpa Area (r)\n"
         << "20. Count Area tanpa Kendaraan (s)\n"
         << "21. Edit Relasi / Transaksi (t)\n"
         << " 0. Keluar\n"
         << "==================================================\n";
}

void cleanupParent() {
    while (parentHead != NULL) {
        Parent* hapus = parentHead;
        parentHead = parentHead->next;
        delete hapus;
    }
}

void cleanupChild() {
    while (childHead != NULL) {
        Child* hapus = childHead;
        childHead = childHead->next;
        delete hapus;
    }
}

int main() {
    int pilihan;
    do {
        menu();
        pilihan = inputInt("Pilih menu: ", 0);
        switch (pilihan) {
            case 1: insertParent(); break;
            case 2: insertChild(); break;
            case 3: insertRelation(); break;
            case 4: deleteParent(); break;
            case 5: deleteChild(); break;
            case 6: deleteRelation(); break;
            case 7: {
                Parent* p = findParent(inputText("Masukkan ID area: "));
                if (p == NULL) cout << "Area tidak ditemukan.\n";
                else cout << "Ditemukan: " << p->idArea << " - " << p->namaArea << '\n';
                break;
            }
            case 8: {
                Child* c = findChild(inputText("Masukkan nomor plat: "));
                if (c == NULL) cout << "Kendaraan tidak ditemukan.\n";
                else cout << "Ditemukan: " << c->nomorPlat << " - " << c->namaPemilik << '\n';
                break;
            }
            case 9: checkRelation(); break;
            case 10: showAllParent(); break;
            case 11: showAllChild(); break;
            case 12: showChildByParent(); break;
            case 13: showParentByChild(); break;
            case 14: showAllParentWithRelations(); break;
            case 15: showAllChildWithRelations(); break;
            case 16: countChildByParent(); break;
            case 17: showAllRelation(); break;
            case 18: countParentByChild(); break;
            case 19: countChildWithoutParent(); break;
            case 20: countParentWithoutChild(); break;
            case 21: editRelation(); break;
            case 0: cout << "Program SmartPark Nexus selesai.\n"; break;
            default: cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);

    cleanupRelations();
    cleanupParent();
    cleanupChild();
    return 0;
}
