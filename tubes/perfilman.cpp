#include "perfilman.h"

void createListParent(ListParent &LP) {
    LP.first = Nil;
    LP.last = Nil;
}

void createListChild(ListChild &LC) {
    LC.first = Nil;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = Nil;
}

adrParent alokasiParent(infotypeParent x) {
    adrParent P = new ElmParent;
    P->info = x;
    createListRelasi(P->relasi);
    P->next = Nil;
    P->prev = Nil;
    return P;
}

adrChild alokasiChild(infotypeChild x) {
    adrChild C = new ElmChild;
    C->info = x;
    C->next = Nil;
    return C;
}

adrRelasi alokasiRelasi(adrChild C, string peran) {
    adrRelasi R = new ElmRelasi;
    R->toChild = C;
    R->peran = peran;
    R->next = Nil;
    return R;
}

void dealokasiParent(adrParent &P) {
    delete P;
    P = Nil;
}

void dealokasiChild(adrChild &C) {
    delete C;
    C = Nil;
}

void dealokasiRelasi(adrRelasi &R) {
    delete R;
    R = Nil;
}

adrParent findParent(ListParent LP, string idFilm) {
    adrParent P = LP.first;
    while (P != Nil) {
        if (P->info.idFilm == idFilm) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

adrChild findChild(ListChild LC, string idAktor) {
    adrChild C = LC.first;
    while (C != Nil) {
        if (C->info.idAktor == idAktor) {
            return C;
        }
        C = C->next;
    }
    return Nil;
}

adrRelasi findRelasi(ListRelasi LR, string idAktor) {
    adrRelasi R = LR.first;
    while (R != Nil) {
        if (R->toChild != Nil && R->toChild->info.idAktor == idAktor) {
            return R;
        }
        R = R->next;
    }
    return Nil;
}

void insertFirstChild(ListChild &LC, adrChild C) {
    if (LC.first == Nil) {
        LC.first = C;
    } else {
        C->next = LC.first;
        LC.first = C;
    }
}

void insertLastParent(ListParent &LP, adrParent P) {
    if (LP.first == Nil) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
}

void insertLastRelasi(ListRelasi &LR, adrRelasi R) {
    if (LR.first == Nil) {
        LR.first = R;
    } else {
        adrRelasi Q = LR.first;
        while (Q->next != Nil) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

int connectFilmAktor(ListParent &LP, ListChild LC, string idFilm, string idAktor, string peran) {
    adrParent P = findParent(LP, idFilm);
    if (P == Nil) {
        return 1;
    }
    adrChild C = findChild(LC, idAktor);
    if (C == Nil) {
        return 2;
    }
    if (findRelasi(P->relasi, idAktor) != Nil) {
        return 3;
    }

    adrRelasi R = alokasiRelasi(C, peran);
    insertLastRelasi(P->relasi, R);
    return 0;
}

int deleteRelasi(ListParent &LP, ListChild LC, string idFilm, string idAktor) {
    adrParent P = findParent(LP, idFilm);
    if (P == Nil) {
        return 1;
    }
    adrChild C = findChild(LC, idAktor);
    if (C == Nil) {
        return 2;
    }
    if (findRelasi(P->relasi, idAktor) == Nil) {
        return 3;
    }


    deleteRelasiByChild(P->relasi, C);
    return 0;
}

void deleteAllRelasi(ListRelasi &LR) {
    adrRelasi R = LR.first;
    while (R != Nil) {
        adrRelasi hapus = R;
        R = R->next;
        dealokasiRelasi(hapus);
    }
    LR.first = Nil;
}

void deleteRelasiByChild(ListRelasi &LR, adrChild targetChild) {
    adrRelasi curr = LR.first;
    adrRelasi prev = Nil;

    while (curr != Nil) {
        if (curr->toChild == targetChild) {
            adrRelasi hapus = curr;
            if (prev == Nil) {
                LR.first = curr->next;
                curr = LR.first;
            } else {
                prev->next = curr->next;
                curr = curr->next;
            }
            dealokasiRelasi(hapus);
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

bool deleteChild(ListParent &LP, ListChild &LC, string idAktor) {
    adrChild target = findChild(LC, idAktor);
    if (target == Nil) {
        return false;
    }

    adrParent P = LP.first;
    while (P != Nil) {
        deleteRelasiByChild(P->relasi, target);
        P = P->next;
    }

    if (LC.first == target) {
        LC.first = target->next;
    } else {
        adrChild prev = LC.first;
        while (prev != Nil && prev->next != target) {
            prev = prev->next;
        }
        if (prev != Nil) {
            prev->next = target->next;
        }
    }

    dealokasiChild(target);
    return true;
}

bool deleteParent(ListParent &LP, string idFilm) {
    adrParent P = findParent(LP, idFilm);
    if (P == Nil) {
        return false;
    }

    // Hapus node relasi milik film ini saja. Node child (aktor/aktris)
    // TIDAK ikut dihapus karena relasi hanya menyimpan pointer toChild.
    deleteAllRelasi(P->relasi);

    if (LP.first == P && LP.last == P) {
        LP.first = Nil;
        LP.last = Nil;
    } else if (LP.first == P) {
        LP.first = P->next;
        LP.first->prev = Nil;
    } else if (LP.last == P) {
        LP.last = P->prev;
        LP.last->next = Nil;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    dealokasiParent(P);
    return true;
}

void showAllFilm(ListParent LP) {
    if (LP.first == Nil) {
        cout << "Belum ada data film.\n";
        return;
    }
    cout << "=== DAFTAR FILM ===\n";
    adrParent P = LP.first;
    while (P != Nil) {
        cout << "- [" << P->info.idFilm << "] " << P->info.judul
             << " (" << P->info.tahunRilis << ")\n";
        P = P->next;
    }
}

void showAllAktor(ListChild LC) {
    if (LC.first == Nil) {
        cout << "Belum ada data aktor/aktris.\n";
        return;
    }
    cout << "=== DAFTAR AKTOR / AKTRIS ===\n";
    adrChild C = LC.first;
    while (C != Nil) {
        cout << "- [" << C->info.idAktor << "] " << C->info.nama
             << " (" << C->info.kategori << ")\n";
        C = C->next;
    }
}

void showAllFilmWithAktor(ListParent LP) {
    if (LP.first == Nil) {
        cout << "Belum ada data film.\n";
        return;
    }
    cout << "=== DATA KESELURUHAN FILM & PEMERAN ===\n";
    adrParent P = LP.first;
    while (P != Nil) {
        cout << "\nFilm: [" << P->info.idFilm << "] " << P->info.judul
             << " (" << P->info.tahunRilis << ")\n";
        adrRelasi R = P->relasi.first;
        if (R == Nil) {
            cout << "   (Belum ada pemeran terdaftar)\n";
        } else {
            while (R != Nil) {
                cout << "   -> [" << R->toChild->info.idAktor << "] "
                     << R->toChild->info.nama
                     << " | " << R->toChild->info.kategori
                     << " | Peran: " << R->peran << "\n";
                R = R->next;
            }
        }
        P = P->next;
    }
}

void showFilmByAktor(ListParent LP, ListChild LC, string idAktor) {
    adrChild C = findChild(LC, idAktor);
    if (C == Nil) {
        cout << "Aktor/Aktris dengan ID '" << idAktor << "' tidak ditemukan.\n";
        return;
    }

    cout << "=== FILM YANG DIBINTANGI " << C->info.nama
         << " (" << C->info.kategori << ") ===\n";

    adrParent P = LP.first;
    int jumlah = 0;
    while (P != Nil) {
        adrRelasi R = findRelasi(P->relasi, idAktor);
        if (R != Nil) {
            cout << "- [" << P->info.idFilm << "] " << P->info.judul
                 << " (" << P->info.tahunRilis << ") - Peran: " << R->peran << "\n";
            jumlah++;
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "(Belum membintangi film apa pun)\n";
    }
}

void showAktorByFilm(ListParent LP, string idFilm) {
    adrParent P = findParent(LP, idFilm);
    if (P == Nil) {
        cout << "Film dengan ID '" << idFilm << "' tidak ditemukan.\n";
        return;
    }

    cout << "=== PEMERAN FILM: " << P->info.judul
         << " (" << P->info.tahunRilis << ") ===\n";

    adrRelasi R = P->relasi.first;
    if (R == Nil) {
        cout << "(Belum ada pemeran di film ini)\n";
        return;
    }

    while (R != Nil) {
        cout << "- [" << R->toChild->info.idAktor << "] "
             << R->toChild->info.nama
             << " (" << R->toChild->info.kategori
             << ") - Peran: " << R->peran << "\n";
        R = R->next;
    }
}

int countFilmByAktor(ListParent LP, adrChild C) {
    int total = 0;
    adrParent P = LP.first;
    while (P != Nil) {
        if (findRelasi(P->relasi, C->info.idAktor) != Nil) {
            total++;
        }
        P = P->next;
    }
    return total;
}

void showTopAktorDanAktris(ListParent LP, ListChild LC) {
    if (LC.first == Nil) {
        cout << "Belum ada data aktor/aktris.\n";
        return;
    }

    adrChild topAktor = Nil;
    int maxFilmAktor = 0;

    adrChild topAktris = Nil;
    int maxFilmAktris = 0;

    adrChild C = LC.first;
    while (C != Nil) {
        int jumlahFilm = countFilmByAktor(LP, C);

        if (C->info.kategori == "Aktor") {
            if (jumlahFilm > maxFilmAktor) {
                maxFilmAktor = jumlahFilm;
                topAktor = C;
            }
        } else if (C->info.kategori == "Aktris") {
            if (jumlahFilm > maxFilmAktris) {
                maxFilmAktris = jumlahFilm;
                topAktris = C;
            }
        }
        C = C->next;
    }

    cout << "=== 1 AKTOR & 1 AKTRIS PALING TOP ===\n";
    if (topAktor != Nil) {
        cout << "Top Aktor  : " << topAktor->info.nama
             << " [" << topAktor->info.idAktor << "] - "
             << maxFilmAktor << " film\n";
    } else {
        cout << "Top Aktor  : (Belum ada aktor yang membintangi film)\n";
    }

    if (topAktris != Nil) {
        cout << "Top Aktris : " << topAktris->info.nama
             << " [" << topAktris->info.idAktor << "] - "
             << maxFilmAktris << " film\n";
    } else {
        cout << "Top Aktris : (Belum ada aktris yang membintangi film)\n";
    }
}
