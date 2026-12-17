#include "perfilman.h"
#include <limits>

void bersihkanBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void tampilkanMenu() {
    cout << "\n=============================================\n";
    cout << "        APLIKASI DATA PERFILMAN (MLL)        \n";
    cout << "=============================================\n";
    cout << " 1. Tambah Data Aktor/Aktris\n";
    cout << " 2. Tambah Data Film\n";
    cout << " 3. Hubungkan Relasi Film <-> Aktor\n";
    cout << " 4. Hapus Data Aktor/Aktris\n";
    cout << " 5. Hapus Data Film\n";
    cout << " 6. Tampilkan Semua Film & Pemeran\n";
    cout << " 7. Cari Film dari Aktor/Aktris\n";
    cout << " 8. Cari Pemeran dari Film\n";
    cout << " 9. Tampilkan 1 Aktor & 1 Aktris Top \n";
    cout << "10. Lihat Daftar Film & Daftar Aktor\n";
    cout << "11. Hapus Relasi Film <-> Aktor\n";
    cout << " 0. Keluar\n";
    cout << "=============================================\n";
    cout << "Pilih menu [0-11]: ";
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan = -1;

    while (pilihan != 0) {
        tampilkanMenu();
        if (!(cin >> pilihan)) {
            bersihkanBuffer();
            cout << "Input tidak valid. Masukkan angka 0-11.\n";
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1: {
                infotypeChild data;
                int pilihKategori;
                cout << "\n--- Tambah Data Aktor/Aktris ---\n";
                cout << "ID Aktor/Aktris (misal A01) : ";
                getline(cin, data.idAktor);

                if (findChild(LC, data.idAktor) != Nil) {
                    cout << "[Gagal] ID Aktor/Aktris sudah terdaftar.\n";
                    break;
                }

                cout << "Nama Lengkap                : ";
                getline(cin, data.nama);
                cout << "Kategori (1 = Aktor, 2 = Aktris): ";
                cin >> pilihKategori;
                bersihkanBuffer();

                if (pilihKategori == 1) {
                    data.kategori = "Aktor";
                } else if (pilihKategori == 2) {
                    data.kategori = "Aktris";
                } else {
                    cout << "[Gagal] Kategori tidak valid. Pilih 1 atau 2.\n";
                    break;
                }

                insertFirstChild(LC, alokasiChild(data));
                cout << "[Sukses] Data " << data.nama << " (" << data.kategori << ") ditambahkan.\n";
                break;
            }

            case 2: {
                infotypeParent data;
                cout << "\n--- Tambah Data Film ---\n";
                cout << "ID Film (misal F01) : ";
                getline(cin, data.idFilm);

                if (findParent(LP, data.idFilm) != Nil) {
                    cout << "[Gagal] ID Film sudah terdaftar.\n";
                    break;
                }

                cout << "Judul Film          : ";
                getline(cin, data.judul);
                cout << "Tahun Rilis         : ";
                if (!(cin >> data.tahunRilis)) {
                    bersihkanBuffer();
                    cout << "[Gagal] Tahun rilis harus berupa angka.\n";
                    break;
                }
                bersihkanBuffer();

                insertLastParent(LP, alokasiParent(data));
                cout << "[Sukses] Film '" << data.judul << "' berhasil ditambahkan.\n";
                break;
            }

            case 3: {
                string idFilm, idAktor, peran;
                int arah;
                cout << "\n--- Hubungkan Film & Aktor/Aktris ---\n";
                cout << "1. Mulai dari Film\n";
                cout << "2. Mulai dari Aktor/Aktris\n";
                cout << "Pilih arah [1-2]: ";
                if (!(cin >> arah) || (arah != 1 && arah != 2)) {
                    bersihkanBuffer();
                    cout << "[Gagal] Pilihan arah tidak valid.\n";
                    break;
                }
                bersihkanBuffer();

                if (arah == 1) {
                    showAllFilm(LP);
                    cout << "\nMasukkan ID Film         : ";
                    getline(cin, idFilm);
                    if (findParent(LP, idFilm) == Nil) {
                        cout << "[Gagal] Film dengan ID '" << idFilm << "' tidak ditemukan.\n";
                        break;
                    }
                    showAllAktor(LC);
                    cout << "\nMasukkan ID Aktor/Aktris : ";
                    getline(cin, idAktor);
                } else {
                    showAllAktor(LC);
                    cout << "\nMasukkan ID Aktor/Aktris : ";
                    getline(cin, idAktor);
                    if (findChild(LC, idAktor) == Nil) {
                        cout << "[Gagal] Aktor/Aktris dengan ID '" << idAktor << "' tidak ditemukan.\n";
                        break;
                    }
                    showAllFilm(LP);
                    cout << "\nMasukkan ID Film         : ";
                    getline(cin, idFilm);
                }
                cout << "Peran (Utama/Pendukung)  : ";
                getline(cin, peran);

                switch (connectFilmAktor(LP, LC, idFilm, idAktor, peran)) {
                    case 0:
                        cout << "[Sukses] Relasi berhasil dihubungkan.\n";
                        break;
                    case 1:
                        cout << "[Gagal] Film dengan ID '" << idFilm << "' tidak ditemukan.\n";
                        break;
                    case 2:
                        cout << "[Gagal] Aktor/Aktris dengan ID '" << idAktor << "' tidak ditemukan.\n";
                        break;
                    case 3:
                        cout << "[Gagal] Relasi antara film dan aktor/aktris tersebut sudah ada.\n";
                        break;
                }
                break;
            }

            case 4: {
                string idAktor;
                cout << "\n--- Hapus Data Aktor/Aktris ---\n";
                showAllAktor(LC);
                cout << "Masukkan ID Aktor/Aktris yang dihapus: ";
                getline(cin, idAktor);

                if (deleteChild(LP, LC, idAktor)) {
                    cout << "[Sukses] Aktor/Aktris '" << idAktor
                         << "' dan semua relasinya berhasil dihapus.\n";
                } else {
                    cout << "[Gagal] ID Aktor/Aktris tidak ditemukan.\n";
                }
                break;
            }

            case 5: {
                string idFilm;
                cout << "\n--- Hapus Data Film ---\n";
                showAllFilm(LP);
                cout << "Masukkan ID Film yang dihapus: ";
                getline(cin, idFilm);

                if (deleteParent(LP, idFilm)) {
                    cout << "[Sukses] Film '" << idFilm
                         << "' dan semua relasinya berhasil dihapus.\n";
                } else {
                    cout << "[Gagal] ID Film tidak ditemukan.\n";
                }
                break;
            }

            case 6:
                cout << "\n";
                showAllFilmWithAktor(LP);
                break;

            case 7: {
                string idAktor;
                cout << "\n--- Cari Film Berdasarkan Aktor/Aktris ---\n";
                showAllAktor(LC);
                cout << "Masukkan ID Aktor/Aktris: ";
                getline(cin, idAktor);
                cout << "\n";
                showFilmByAktor(LP, LC, idAktor);
                break;
            }

            case 8: {
                string idFilm;
                cout << "\n--- Cari Pemeran Berdasarkan Film ---\n";
                showAllFilm(LP);
                cout << "Masukkan ID Film: ";
                getline(cin, idFilm);
                cout << "\n";
                showAktorByFilm(LP, idFilm);
                break;
            }

            case 9:
                cout << "\n";
                showTopAktorDanAktris(LP, LC);
                break;

            case 10:
                cout << "\n";
                showAllFilm(LP);
                cout << "\n";
                showAllAktor(LC);
                break;

            case 11: {
                string idFilm, idAktor;
                int arah;
                cout << "\n--- Hapus Relasi Film & Aktor/Aktris ---\n";
                cout << "(Film dan aktor/aktris TIDAK ikut terhapus)\n";
                cout << "1. Mulai dari Film\n";
                cout << "2. Mulai dari Aktor/Aktris\n";
                cout << "Pilih arah [1-2]: ";
                if (!(cin >> arah) || (arah != 1 && arah != 2)) {
                    bersihkanBuffer();
                    cout << "[Gagal] Pilihan arah tidak valid.\n";
                    break;
                }
                bersihkanBuffer();

                if (arah == 1) {
                    showAllFilm(LP);
                    cout << "\nMasukkan ID Film         : ";
                    getline(cin, idFilm);
                    if (findParent(LP, idFilm) == Nil) {
                        cout << "[Gagal] Film dengan ID '" << idFilm << "' tidak ditemukan.\n";
                        break;
                    }
                    cout << "\n";
                    showAktorByFilm(LP, idFilm);
                    cout << "\nMasukkan ID Aktor/Aktris : ";
                    getline(cin, idAktor);
                } else {
                    showAllAktor(LC);
                    cout << "\nMasukkan ID Aktor/Aktris : ";
                    getline(cin, idAktor);
                    if (findChild(LC, idAktor) == Nil) {
                        cout << "[Gagal] Aktor/Aktris dengan ID '" << idAktor << "' tidak ditemukan.\n";
                        break;
                    }
                    cout << "\n";
                    showFilmByAktor(LP, LC, idAktor);
                    cout << "\nMasukkan ID Film         : ";
                    getline(cin, idFilm);
                }

                switch (deleteRelasi(LP, LC, idFilm, idAktor)) {
                    case 0:
                        cout << "[Sukses] Relasi dihapus. Data film dan aktor/aktris tetap ada.\n";
                        break;
                    case 1:
                        cout << "[Gagal] Film dengan ID '" << idFilm << "' tidak ditemukan.\n";
                        break;
                    case 2:
                        cout << "[Gagal] Aktor/Aktris dengan ID '" << idAktor << "' tidak ditemukan.\n";
                        break;
                    case 3:
                        cout << "[Gagal] Relasi antara film dan aktor/aktris tersebut tidak ada.\n";
                        break;
                }
                break;
            }

            case 0:
                cout << "Terima kasih telah menggunakan Aplikasi Data Perfilman.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia. Pilih angka 0-11.\n";
                break;
        }
    }

    return 0;
}
