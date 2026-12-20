#ifndef CHILD_H
#define CHILD_H

#include <string>
using namespace std;

struct Child {
    string nomorPlat;
    string namaPemilik;
    string jenisKendaraan;
    string merek;
    int tahun;
    Child* next;
};

extern Child* childHead;

Child* findChild(const string& plat);
void insertChild();
void deleteChild();
void showAllChild();

#endif
