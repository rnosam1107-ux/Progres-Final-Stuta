#ifndef RELATION_H
#define RELATION_H

#include <string>
#include "Parent.h"
#include "Child.h"
using namespace std;

struct Relation {
    string idTransaksi;
    string tanggal;
    string jamMasuk;
    string jamKeluar;
    string status;
    int durasi;
    int totalBiaya;
    Parent* parent;
    Child* child;
    Relation* next;
};

extern Relation* relationHead;

Relation* findRelation(const string& id);
bool pasanganSudahAda(Parent* p, Child* c);
void insertRelation();
void deleteRelation();
void deleteRelationByParent(Parent* target);
void deleteRelationByChild(Child* target);
void checkRelation();
void showAllRelation();
void showChildByParent();
void showParentByChild();
void showAllParentWithRelations();
void showAllChildWithRelations();
void countChildByParent();
void countParentByChild();          // Progress 3 (q)
void countChildWithoutParent();     // Progress 3 (r)
void countParentWithoutChild();     // Progress 3 (s)
void editRelation();                // Progress 3 (t)
void cleanupRelations();

#endif
