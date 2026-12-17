#ifndef PERFILMAN_H_INCLUDED
#define PERFILMAN_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

#define Nil NULL

struct infotypeChild {
    string idAktor;
    string nama;
    string kategori;
};

typedef struct ElmChild *adrChild;

struct ElmChild {
    infotypeChild info;
    adrChild next;
};

struct ListChild {
    adrChild first;
};

typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrChild toChild;
    string peran;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

struct infotypeParent {
    string idFilm;
    string judul;
    int tahunRilis;
};

typedef struct ElmParent *adrParent;

struct ElmParent {
    infotypeParent info;
    ListRelasi relasi;
    adrParent next;
    adrParent prev;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
void createListRelasi(ListRelasi &LR);

adrParent alokasiParent(infotypeParent x);
adrChild alokasiChild(infotypeChild x);
adrRelasi alokasiRelasi(adrChild C, string peran);
void dealokasiParent(adrParent &P);
void dealokasiChild(adrChild &C);
void dealokasiRelasi(adrRelasi &R);

adrParent findParent(ListParent LP, string idFilm);
adrChild findChild(ListChild LC, string idAktor);
adrRelasi findRelasi(ListRelasi LR, string idAktor);

void insertFirstChild(ListChild &LC, adrChild C);
void insertLastParent(ListParent &LP, adrParent P);

void insertLastRelasi(ListRelasi &LR, adrRelasi R);
int connectFilmAktor(ListParent &LP, ListChild LC, string idFilm, string idAktor, string peran);


int deleteRelasi(ListParent &LP, ListChild LC, string idFilm, string idAktor);

void deleteAllRelasi(ListRelasi &LR);
void deleteRelasiByChild(ListRelasi &LR, adrChild targetChild);
bool deleteChild(ListParent &LP, ListChild &LC, string idAktor);
bool deleteParent(ListParent &LP, string idFilm);

void showAllFilm(ListParent LP);
void showAllAktor(ListChild LC);
void showAllFilmWithAktor(ListParent LP);
void showFilmByAktor(ListParent LP, ListChild LC, string idAktor);
void showAktorByFilm(ListParent LP, string idFilm);

int countFilmByAktor(ListParent LP, adrChild C);
void showTopAktorDanAktris(ListParent LP, ListChild LC);

#endif
