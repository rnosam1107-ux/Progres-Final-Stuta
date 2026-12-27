#include <cstdlib>
#include <sstream>
#include "Relation.h"

// Menghapus spasi di awal dan akhir teks
string rapikan(string s) {
    size_t awal = s.find_first_not_of(" \t\r");
    if (awal == string::npos) {
        return "";
    }
    size_t akhir = s.find_last_not_of(" \t\r");
    return s.substr(awal, akhir - awal + 1);
}

string inputText(string pesan) {
    string nilai;
    cout << pesan;
    if (!getline(cin, nilai)) {
        exit(0);
    }
    return rapikan(nilai);
}

// Untuk data yang tidak boleh kosong
string inputWajib(string pesan) {
    string nilai = inputText(pesan);
    while (nilai.empty()) {
        cout << "Tidak boleh kosong." << endl;
        nilai = inputText(pesan);
    }
    return nilai;
}

// Menolak huruf, desimal, dan isian seperti 10abc
int inputInt(string pesan, int minimum) {
    while (true) {
        stringstream baris(inputText(pesan));
        int nilai;
        char sisa;
        if (baris >> nilai && !(baris >> sisa) && nilai >= minimum) {
            return nilai;
        }
        cout << "Masukkan angka bulat minimal " << minimum << "." << endl;
    }
}

string inputStatus() {
    string status = inputText("Status (Berlangsung/Selesai): ");
    while (status != "Berlangsung" && status != "Selesai") {
        cout << "Ketik Berlangsung atau Selesai." << endl;
        status = inputText("Status (Berlangsung/Selesai): ");
    }
    return status;
}

// Mencari elemen dan memberi pesan jika tidak ada
adrParent pilihParent(ListParent L, string pesan) {
    adrParent P = findParent(L, inputText(pesan));
    if (P == NULL) {
        cout << "Area tidak ditemukan." << endl;
    }
    return P;
}

adrChild pilihChild(ListChild L, string pesan) {
    adrChild C = findChild(L, inputText(pesan));
    if (C == NULL) {
        cout << "Kendaraan tidak ditemukan." << endl;
    }
    return C;
}

void menuInsertParent(ListParent &L) {
    infotypeParent x;
    x.idArea = inputText("ID area: ");
    if (x.idArea.empty() || findParent(L, x.idArea) != NULL) {
        cout << "ID kosong atau sudah digunakan." << endl;
        return;
    }
    x.namaArea = inputWajib("Nama area: ");
    x.lokasi = inputWajib("Lokasi: ");
    x.kapasitas = inputInt("Kapasitas: ", 1);
    x.tarifPerJam = inputInt("Tarif per jam: ", 0);
    insertLastParent(L, allocateParent(x));
    cout << "Area berhasil ditambahkan." << endl;
}

void menuInsertChild(ListChild &L) {
    infotypeChild x;
    x.nomorPlat = inputText("Nomor plat: ");
    if (x.nomorPlat.empty() || findChild(L, x.nomorPlat) != NULL) {
        cout << "Nomor plat kosong atau sudah terdaftar." << endl;
        return;
    }
    x.namaPemilik = inputWajib("Nama pemilik: ");
    x.jenisKendaraan = inputWajib("Jenis kendaraan: ");
    x.merek = inputWajib("Merek: ");
    x.tahun = inputInt("Tahun: ", 1900);
    insertLastChild(L, allocateChild(x));
    cout << "Kendaraan berhasil ditambahkan." << endl;
}

void menuInsertRelation(ListParent LP, ListChild LC, ListRelation &LR) {
    infotypeRelation x;
    x.idTransaksi = inputText("ID transaksi: ");
    if (x.idTransaksi.empty() || findRelationById(LR, x.idTransaksi) != NULL) {
        cout << "ID kosong atau sudah digunakan." << endl;
        return;
    }
    adrParent P = pilihParent(LP, "ID area: ");
    if (P == NULL) return;
    adrChild C = pilihChild(LC, "Nomor plat: ");
    if (C == NULL) return;
    if (findRelation(LR, P, C) != NULL) {
        cout << "Pasangan area dan kendaraan sudah tercatat." << endl;
        return;
    }
    if (isAreaPenuh(LR, P)) {
        cout << "Area penuh, hanya transaksi Selesai yang bisa dicatat." << endl;
    }
    x.tanggal = inputWajib("Tanggal (DD-MM-YYYY): ");
    x.jamMasuk = inputWajib("Jam masuk: ");
    x.jamKeluar = inputWajib("Jam keluar (- jika belum): ");
    x.durasi = inputInt("Durasi (jam): ", 0);
    x.totalBiaya = hitungBiaya(x.durasi, P);
    cout << "Total biaya: Rp" << x.totalBiaya << endl;
    x.status = inputStatus();
    if (x.status == "Berlangsung" && isAreaPenuh(LR, P)) {
        cout << "Transaksi ditolak: kapasitas area sudah penuh." << endl;
        return;
    }
    insertFirstRelation(LR, allocateRelation(x, P, C));
    cout << "Transaksi berhasil ditambahkan." << endl;
}

void menuEdit(ListParent LP, ListChild LC, ListRelation &LR) {
    cout << "1. Ganti child dari parent tertentu" << endl;
    cout << "2. Ganti parent dari child tertentu" << endl;
    int jenis = inputInt("Pilih: ", 1);
    if (jenis == 1) {
        adrParent P = pilihParent(LP, "ID area: ");
        if (P == NULL) return;
        showChildOfParent(LR, P);
        adrChild lama = pilihChild(LC, "Plat kendaraan lama: ");
        if (lama == NULL) return;
        adrChild baru = pilihChild(LC, "Plat kendaraan baru: ");
        if (baru == NULL) return;
        if (editChildOfParent(LR, P, lama, baru)) {
            cout << "Child berhasil diganti." << endl;
        } else {
            cout << "Gagal: relasi lama tidak ada atau relasi baru sudah ada." << endl;
        }
    } else if (jenis == 2) {
        adrChild C = pilihChild(LC, "Nomor plat: ");
        if (C == NULL) return;
        showParentOfChild(LR, C);
        adrParent lama = pilihParent(LP, "ID area lama: ");
        if (lama == NULL) return;
        adrParent baru = pilihParent(LP, "ID area baru: ");
        if (baru == NULL) return;
        if (editParentOfChild(LR, C, lama, baru)) {
            cout << "Parent berhasil diganti, total biaya mengikuti tarif baru." << endl;
        } else {
            cout << "Gagal: relasi lama tidak ada, relasi baru sudah ada, "
                 << "atau area baru penuh." << endl;
        }
    } else {
        cout << "Pilihan tidak tersedia." << endl;
    }
}

void menuDeleteParent(ListParent &LP, ListRelation &LR) {
    adrParent P = pilihParent(LP, "ID area: ");
    if (P != NULL) {
        deleteRelationByParent(LR, P);
        deleteParent(LP, P);
        cout << "Area dan relasinya dihapus." << endl;
    }
}

void menuDeleteChild(ListChild &LC, ListRelation &LR) {
    adrChild C = pilihChild(LC, "Nomor plat: ");
    if (C != NULL) {
        deleteRelationByChild(LR, C);
        deleteChild(LC, C);
        cout << "Kendaraan dan relasinya dihapus." << endl;
    }
}

void menuDeleteRelation(ListRelation &LR) {
    adrRelation R = findRelationById(LR, inputText("ID transaksi: "));
    if (R == NULL) {
        cout << "Transaksi tidak ditemukan." << endl;
    } else {
        deleteRelation(LR, R);
        cout << "Transaksi dihapus." << endl;
    }
}

void menuCekRelasi(ListParent LP, ListChild LC, ListRelation LR) {
    adrParent P = pilihParent(LP, "ID area: ");
    if (P == NULL) return;
    adrChild C = pilihChild(LC, "Nomor plat: ");
    if (C == NULL) return;
    adrRelation R = findRelation(LR, P, C);
    if (R == NULL) {
        cout << "Tidak memiliki relasi." << endl;
    } else {
        cout << "Memiliki relasi." << endl;
        printRelation(R);
    }
}

// Membebaskan memori semua list sebelum program selesai
void hapusSemua(ListParent &LP, ListChild &LC, ListRelation &LR) {
    while (LR.first != NULL) {
        deleteRelation(LR, LR.first);
    }
    while (LP.first != NULL) {
        deleteParent(LP, LP.first);
    }
    while (LC.first != NULL) {
        deleteChild(LC, LC.first);
    }
}

void menu() {
    cout << "\n=============== SMARTPARK NEXUS ===============\n"
         << " 1. (a) Insert area          11. (k) Show semua kendaraan\n"
         << " 2. (b) Insert kendaraan     12. (l) Kendaraan dari area\n"
         << " 3. (c) Insert transaksi     13. (m) Area dari kendaraan\n"
         << " 4. (d) Delete area          14. (n) Area + kendaraan\n"
         << " 5. (e) Delete kendaraan     15. (o) Kendaraan + area\n"
         << " 6. (f) Delete transaksi     16. (p) Count kendaraan di area\n"
         << " 7. (g) Find area            17. (q) Count area kendaraan\n"
         << " 8. (h) Find kendaraan       18. (r) Kendaraan tanpa area\n"
         << " 9. (i) Cek relasi           19. (s) Area tanpa kendaraan\n"
         << "10. (j) Show semua area      20. (t) Edit relasi\n"
         << " 0. Keluar\n";
}

int main() {
    ListParent LP;
    ListChild LC;
    ListRelation LR;
    createListParent(LP);
    createListChild(LC);
    createListRelation(LR);

    int pilihan;
    do {
        menu();
        pilihan = inputInt("Pilih menu: ", 0);
        switch (pilihan) {
            case 1: menuInsertParent(LP); break;
            case 2: menuInsertChild(LC); break;
            case 3: menuInsertRelation(LP, LC, LR); break;
            case 4: menuDeleteParent(LP, LR); break;
            case 5: menuDeleteChild(LC, LR); break;
            case 6: menuDeleteRelation(LR); break;
            case 7: {
                adrParent P = pilihParent(LP, "ID area: ");
                if (P != NULL) printParent(P);
                break;
            }
            case 8: {
                adrChild C = pilihChild(LC, "Nomor plat: ");
                if (C != NULL) printChild(C);
                break;
            }
            case 9: menuCekRelasi(LP, LC, LR); break;
            case 10: showAllParent(LP); break;
            case 11: showAllChild(LC); break;
            case 12: {
                adrParent P = pilihParent(LP, "ID area: ");
                if (P != NULL) showChildOfParent(LR, P);
                break;
            }
            case 13: {
                adrChild C = pilihChild(LC, "Nomor plat: ");
                if (C != NULL) showParentOfChild(LR, C);
                break;
            }
            case 14: showParentWithChild(LP, LR); break;
            case 15: showChildWithParent(LC, LR); break;
            case 16: {
                adrParent P = pilihParent(LP, "ID area: ");
                if (P != NULL) {
                    cout << "Jumlah kendaraan: " << countChildOfParent(LR, P) << endl;
                }
                break;
            }
            case 17: {
                adrChild C = pilihChild(LC, "Nomor plat: ");
                if (C != NULL) {
                    cout << "Jumlah area: " << countParentOfChild(LR, C) << endl;
                }
                break;
            }
            case 18:
                cout << "Kendaraan tanpa area: " << countChildWithoutParent(LC, LR) << endl;
                break;
            case 19:
                cout << "Area tanpa kendaraan: " << countParentWithoutChild(LP, LR) << endl;
                break;
            case 20: menuEdit(LP, LC, LR); break;
            case 0: cout << "Program selesai." << endl; break;
            default: cout << "Pilihan tidak tersedia." << endl;
        }
    } while (pilihan != 0);
    hapusSemua(LP, LC, LR);
    return 0;
}
