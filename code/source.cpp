#include "music.h"
#include <iostream>

using namespace std;

void copyText(char tujuan[], const char sumber[]) {
    int i = 0;

    while (sumber[i] != '\0' && i < 99) {
        tujuan[i] = sumber[i];
        i++;
    }

    tujuan[i] = '\0';
}

bool equalText(const char a[], const char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }

    return a[i] == b[i];
}

void inputText(char teks[]) {
    cin.getline(teks, 100);
}

int inputAngka() {
    int angka;
    cin >> angka;
    cin.ignore();
    return angka;
}

void tampilDurasi(int menit, int detik) {
    cout << menit << ":";

    if (detik < 10) {
        cout << "0";
    }

    cout << detik;
}

void createListLagu(ListLagu &L) {
    L.first = NULL;
    L.last = NULL;
}

void createListAlbum(ListAlbum &L) {
    L.first = NULL;
    L.last = NULL;
}

void createListArtist(ListArtist &L) {
    L.first = NULL;
    L.last = NULL;
}

Lagu *createLagu(char judul[], int menit, int detik, int jumlahPutar) {
    Lagu *P = new Lagu;

    copyText(P->judul, judul);
    P->menit = menit;
    P->detik = detik;
    P->jumlahPutar = jumlahPutar;
    P->next = NULL;
    P->prev = NULL;

    return P;
}

Album *createAlbum(char judul[], int tahun) {
    Album *P = new Album;

    copyText(P->judul, judul);
    P->tahun = tahun;
    createListLagu(P->listLagu);
    P->next = NULL;
    P->prev = NULL;

    return P;
}

Artist *createArtist(char nama[]) {
    Artist *P = new Artist;

    copyText(P->nama, nama);
    createListAlbum(P->listAlbum);
    P->next = NULL;
    P->prev = NULL;

    return P;
}

Lagu *findLagu(ListLagu L, char judul[]) {
    Lagu *P = L.first;

    while (P != NULL) {
        if (equalText(P->judul, judul)) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

Album *findAlbum(ListAlbum L, char judul[]) {
    Album *P = L.first;

    while (P != NULL) {
        if (equalText(P->judul, judul)) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

Artist *findArtist(ListArtist L, char nama[]) {
    Artist *P = L.first;

    while (P != NULL) {
        if (equalText(P->nama, nama)) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

void insertLastLagu(ListLagu &L, Lagu *P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertLastAlbum(ListAlbum &L, Album *P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertLastArtist(ListArtist &L, Artist *P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void deleteLagu(ListLagu &L, Lagu *P) {
    if (P == NULL) {
        return;
    }

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
}

void deleteAlbum(ListAlbum &L, Album *P) {
    if (P == NULL) {
        return;
    }

    while (P->listLagu.first != NULL) {
        deleteLagu(P->listLagu, P->listLagu.first);
    }

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
}

void deleteArtist(ListArtist &L, Artist *P) {
    if (P == NULL) {
        return;
    }

    while (P->listAlbum.first != NULL) {
        deleteAlbum(P->listAlbum, P->listAlbum.first);
    }

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
}

void printLagu(ListLagu L) {
    Lagu *P = L.first;

    if (P == NULL) {
        cout << "Belum ada lagu.\n";
        return;
    }

    while (P != NULL) {
        cout << "Judul Lagu   : " << P->judul << "\n";
        cout << "Durasi       : ";
        tampilDurasi(P->menit, P->detik);
        cout << "\n";
        cout << "Jumlah Putar : " << P->jumlahPutar << "\n";
        cout << "-----------------------------\n";

        P = P->next;
    }
}

void printAlbum(ListAlbum L) {
    Album *P = L.first;

    if (P == NULL) {
        cout << "Belum ada album.\n";
        return;
    }

    while (P != NULL) {
        cout << "Judul Album : " << P->judul << "\n";
        cout << "Tahun       : " << P->tahun << "\n";
        cout << "Daftar Lagu:\n";
        printLagu(P->listLagu);

        P = P->next;
    }
}

void printArtist(ListArtist L) {
    Artist *P = L.first;

    if (P == NULL) {
        cout << "Belum ada artist.\n";
        return;
    }

    while (P != NULL) {
        cout << "\nArtist: " << P->nama << "\n";
        cout << "Daftar Album:\n";

        Album *Q = P->listAlbum.first;

        if (Q == NULL) {
            cout << "Belum ada album.\n";
        }

        while (Q != NULL) {
            cout << "\nJudul Album : " << Q->judul << "\n";
            cout << "Tahun       : " << Q->tahun << "\n";
            cout << "Daftar Lagu:\n";
            printLagu(Q->listLagu);

            Q = Q->next;
        }

        P = P->next;
    }
}

void menuArtist(ListArtist &L) {
    int pilihan;
    char nama[100];

    do {
        cout << "\n===== MENU ARTIST =====\n";
        cout << "1. Tambah Artist\n";
        cout << "2. Cari Artist\n";
        cout << "3. Hapus Artist\n";
        cout << "4. Tampilkan Artist\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        pilihan = inputAngka();

        if (pilihan == 1) {
            cout << "Masukkan nama Artist: ";
            inputText(nama);

            if (findArtist(L, nama) != NULL) {
                cout << "Artist sudah tersedia.\n";
            } else {
                insertLastArtist(L, createArtist(nama));
                cout << "Artist berhasil ditambahkan.\n";
            }
        } else if (pilihan == 2) {
            cout << "Masukkan nama Artist: ";
            inputText(nama);

            Artist *P = findArtist(L, nama);

            if (P != NULL) {
                cout << "Artist ditemukan: " << P->nama << "\n";
                printAlbum(P->listAlbum);
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 3) {
            cout << "Masukkan nama Artist: ";
            inputText(nama);

            Artist *P = findArtist(L, nama);

            if (P != NULL) {
                deleteArtist(L, P);
                cout << "Artist dan seluruh album serta lagunya berhasil dihapus.\n";
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            printArtist(L);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);
}

void menuAlbum(ListArtist &L) {
    int pilihan;
    char namaArtist[100];
    char judulAlbum[100];
    int tahun;

    do {
        cout << "\n===== MENU ALBUM =====\n";
        cout << "1. Tambah Album\n";
        cout << "2. Cari Album\n";
        cout << "3. Hapus Album\n";
        cout << "4. Tampilkan Album Berdasarkan Artist\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        pilihan = inputAngka();

        if (pilihan == 1) {
            cout << "Masukkan nama Artist: ";
            inputText(namaArtist);

            Artist *A = findArtist(L, namaArtist);

            if (A == NULL) {
                cout << "Artist tidak ditemukan.\n";
            } else {
                cout << "Masukkan judul Album: ";
                inputText(judulAlbum);

                if (findAlbum(A->listAlbum, judulAlbum) != NULL) {
                    cout << "Album sudah tersedia.\n";
                } else {
                    cout << "Masukkan tahun rilis: ";
                    tahun = inputAngka();

                    insertLastAlbum(A->listAlbum, createAlbum(judulAlbum, tahun));
                    cout << "Album berhasil ditambahkan.\n";
                }
            }
        } else if (pilihan == 2) {
            cout << "Masukkan judul Album: ";
            inputText(judulAlbum);

            Artist *A = L.first;
            Album *B = NULL;

            while (A != NULL && B == NULL) {
                B = findAlbum(A->listAlbum, judulAlbum);

                if (B == NULL) {
                    A = A->next;
                }
            }

            if (B != NULL) {
                cout << "\nAlbum ditemukan!\n";
                cout << "Judul Album : " << B->judul << "\n";
                cout << "Artist      : " << A->nama << "\n";
                cout << "Tahun       : " << B->tahun << "\n";
                cout << "Daftar Lagu:\n";
                printLagu(B->listLagu);
            } else {
                cout << "Album tidak ditemukan.\n";
            }
        } else if (pilihan == 3) {
            cout << "Masukkan nama Artist: ";
            inputText(namaArtist);

            Artist *A = findArtist(L, namaArtist);

            if (A == NULL) {
                cout << "Artist tidak ditemukan.\n";
            } else {
                cout << "Masukkan judul Album: ";
                inputText(judulAlbum);

                Album *B = findAlbum(A->listAlbum, judulAlbum);

                if (B != NULL) {
                    deleteAlbum(A->listAlbum, B);
                    cout << "Album dan seluruh lagunya berhasil dihapus.\n";
                } else {
                    cout << "Album tidak ditemukan.\n";
                }
            }
        } else if (pilihan == 4) {
            cout << "Masukkan nama Artist: ";
            inputText(namaArtist);

            Artist *A = findArtist(L, namaArtist);

            if (A != NULL) {
                cout << "\nArtist: " << A->nama << "\n";
                printAlbum(A->listAlbum);
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);
}

void menuLagu(ListArtist &L) {
    int pilihan;
    char namaArtist[100];
    char judulAlbum[100];
    char judulLagu[100];
    int menit, detik, jumlahPutar;

    do {
        cout << "\n===== MENU LAGU =====\n";
        cout << "1. Tambah Lagu\n";
        cout << "2. Cari Lagu\n";
        cout << "3. Hapus Lagu\n";
        cout << "4. Tampilkan Lagu Berdasarkan Album\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        pilihan = inputAngka();

        if (pilihan == 1) {
            cout << "Masukkan nama Artist: ";
            inputText(namaArtist);

            Artist *A = findArtist(L, namaArtist);

            if (A == NULL) {
                cout << "Artist tidak ditemukan.\n";
            } else {
                cout << "Masukkan judul Album: ";
                inputText(judulAlbum);

                Album *B = findAlbum(A->listAlbum, judulAlbum);

                if (B == NULL) {
                    cout << "Album tidak ditemukan.\n";
                } else {
                    cout << "Masukkan judul Lagu: ";
                    inputText(judulLagu);

                    if (findLagu(B->listLagu, judulLagu) != NULL) {
                        cout << "Lagu sudah tersedia.\n";
                    } else {
                        cout << "Masukkan durasi menit: ";
                        menit = inputAngka();

                        cout << "Masukkan durasi detik: ";
                        detik = inputAngka();

                        cout << "Masukkan jumlah putar: ";
                        jumlahPutar = inputAngka();

                        insertLastLagu(B->listLagu, createLagu(judulLagu, menit, detik, jumlahPutar));
                        cout << "Lagu berhasil ditambahkan.\n";
                    }
                }
            }
        } else if (pilihan == 2) {
            cout << "Masukkan judul Lagu: ";
            inputText(judulLagu);

            Artist *A = L.first;
            Album *B = NULL;
            Lagu *C = NULL;

            while (A != NULL && C == NULL) {
                B = A->listAlbum.first;

                while (B != NULL && C == NULL) {
                    C = findLagu(B->listLagu, judulLagu);

                    if (C == NULL) {
                        B = B->next;
                    }
                }

                if (C == NULL) {
                    A = A->next;
                }
            }

            if (C != NULL) {
                cout << "\nLagu ditemukan!\n";
                cout << "Judul Lagu   : " << C->judul << "\n";
                cout << "Album        : " << B->judul << "\n";
                cout << "Artist       : " << A->nama << "\n";
                cout << "Tahun Album  : " << B->tahun << "\n";
                cout << "Durasi       : ";
                tampilDurasi(C->menit, C->detik);
                cout << "\n";
                cout << "Jumlah Putar : " << C->jumlahPutar << "\n";
            } else {
                cout << "Lagu tidak ditemukan.\n";
            }
        } else if (pilihan == 3) {
            cout << "Masukkan nama Artist: ";
            inputText(namaArtist);

            Artist *A = findArtist(L, namaArtist);

            if (A == NULL) {
                cout << "Artist tidak ditemukan.\n";
            } else {
                cout << "Masukkan judul Album: ";
                inputText(judulAlbum);

                Album *B = findAlbum(A->listAlbum, judulAlbum);

                if (B == NULL) {
                    cout << "Album tidak ditemukan.\n";
                } else {
                    cout << "Masukkan judul Lagu: ";
                    inputText(judulLagu);

                    Lagu *C = findLagu(B->listLagu, judulLagu);

                    if (C != NULL) {
                        deleteLagu(B->listLagu, C);
                        cout << "Lagu berhasil dihapus.\n";
                    } else {
                        cout << "Lagu tidak ditemukan.\n";
                    }
                }
            }
        } else if (pilihan == 4) {
            cout << "Masukkan nama Artist: ";
            inputText(namaArtist);

            Artist *A = findArtist(L, namaArtist);

            if (A == NULL) {
                cout << "Artist tidak ditemukan.\n";
            } else {
                cout << "Masukkan judul Album: ";
                inputText(judulAlbum);

                Album *B = findAlbum(A->listAlbum, judulAlbum);

                if (B != NULL) {
                    cout << "\nAlbum: " << B->judul << "\n";
                    cout << "Artist: " << A->nama << "\n";
                    printLagu(B->listLagu);
                } else {
                    cout << "Album tidak ditemukan.\n";
                }
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);
}