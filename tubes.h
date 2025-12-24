#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <string>

using namespace std;

struct Lokasi;
struct Tim;
struct Relasi;

struct Lokasi {
    string idLokasi;
    string namaLokasi;
    string jenisBencana;
    Lokasi *next;
};

struct Tim {
    string idTim;
    string namaTim;
    string jenisTim;
    Tim *next;
};

struct Relasi {
    Lokasi *dataLokasi;
    Tim *dataTim;
    string tanggalTugas;
    Relasi *next;
};

struct ListLokasi {
    Lokasi *first;
};

struct ListTim {
    Tim *first;
};

struct ListRelasi {
    Relasi *first;
};

void createListLokasi(ListLokasi &L);
void createListTim(ListTim &T);
void createListRelasi(ListRelasi &R);

void insertParent(ListLokasi &L);
void insertChild(ListTim &T);
void insertRelation(ListLokasi &L, ListTim &T, ListRelasi &R);

void deleteParent(ListLokasi &L, ListRelasi &R);
void deleteChild(ListTim &T, ListRelasi &R);
void deleteRelation(ListRelasi &R);

void findParent(ListLokasi L);
void findChild(ListTim T);
void findParentChildRelation(ListLokasi L, ListTim T, ListRelasi R);

void showAllParent(ListLokasi L);
void showAllChild(ListTim T);
void showChildFromParent(ListLokasi L, ListRelasi R);
void showParentFromChild(ListTim T, ListRelasi R);
void showAllParentWithChild(ListLokasi L, ListTim T, ListRelasi R);
void showAllChildWithParent(ListLokasi L, ListTim T, ListRelasi R);

void countChildOfParent(ListLokasi L, ListRelasi R);
void countParentOfChild(ListTim T, ListRelasi R);
void countChildWithoutParent(ListTim T, ListRelasi R);
int countParentWithoutChild(ListLokasi L, ListRelasi R);

void editRelation(ListLokasi &L, ListTim &T, ListRelasi &R);

#endif // TUBES_H_INCLUDED
