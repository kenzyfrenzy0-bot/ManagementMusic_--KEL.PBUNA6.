
#include "Music.h"

// ================= CREATE LIST =================

void createList(ListArtist &LA, ListAlbum &LB) {
    LA.first = NULL;
    LB.first = NULL;
}

// ================= SEARCH ARTIST =================

Artist* searchArtist(ListArtist LA, string nama) {
    Artist *P = LA.first;

    while (P != NULL) {
        if (P->nama == nama) {
            return P;
        }
        P = P->next;
    }

    return NULL;
}

// ================= SEARCH TRACK =================

Track* searchTrack(Artist *A, string judul) {
    if (A == NULL) return NULL;

    Track *T = A->firstTrack;

    while (T != NULL) {
        if (T->judul == judul) {
            return T;
        }
        T = T->next;
    }

    return NULL;
}

// ================= ARTIST =================

void insertArtist(ListArtist &LA) {
    string nama;

    cout << "Nama Artist: ";
    getline(cin, nama);

    if (searchArtist(LA, nama) != NULL) {
        cout << "Artist sudah tersedia!\n";
        return;
    }

    Artist *P = new Artist;

    P->nama = nama;
    P->firstTrack = NULL;
    P->next = NULL;

    if (LA.first == NULL) {
        LA.first = P;
    } else {
        Artist *Q = LA.first;

        while (Q->next != NULL) {
            Q = Q->next;
        }

        Q->next = P;
    }

    cout << "Artist berhasil ditambahkan!\n";
}

void showArtist(ListArtist LA) {
    Artist *P = LA.first;

    cout << "\n===== DAFTAR ARTIST =====\n";

    if (P == NULL) {
        cout << "Belum ada Artist.\n";
        return;
    }

    while (P != NULL) {
        cout << "- " << P->nama << endl;
        P = P->next;
    }
}

// ================= CEK TRACK DI ALBUM =================

bool trackDipakai(ListAlbum LB, Track *T) {
    Album *A = LB.first;

    while (A != NULL) {
        AlbumTrack *P = A->firstTrack;

        while (P != NULL) {
            if (P->lagu == T) {
                return true;
            }

            P = P->next;
        }

        A = A->next;
    }

    return false;
}

// ================= DELETE ARTIST =================

void deleteArtist(ListArtist &LA, ListAlbum LB) {
    string nama;

    cout << "Nama Artist: ";
    getline(cin, nama);

    Artist *P = LA.first;
    Artist *prev = NULL;

    while (P != NULL && P->nama != nama) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Artist tidak ditemukan!\n";
        return;
    }

    Track *T = P->firstTrack;

    while (T != NULL) {
        if (trackDipakai(LB, T)) {
            cout << "Lagu Artist masih digunakan Album!\n";
            return;
        }

        T = T->next;
    }

    if (prev == NULL) {
        LA.first = P->next;
    } else {
        prev->next = P->next;
    }

    while (P->firstTrack != NULL) {
        Track *hapus = P->firstTrack;
        P->firstTrack = hapus->next;
        delete hapus;
    }

    delete P;

    cout << "Artist berhasil dihapus!\n";
}

// ================= PILIH ARTIST =================

Artist* pilihArtist(ListArtist LA) {
    showArtist(LA);

    if (LA.first == NULL) {
        return NULL;
    }

    string nama;

    cout << "Pilih Artist: ";
    getline(cin, nama);

    Artist *A = searchArtist(LA, nama);

    if (A == NULL) {
        cout << "Artist tidak ditemukan!\n";
    }

    return A;
}

// ================= INPUT TRACK =================

void insertTrack(Artist *A) {
    string judul, genre;
    int durasi;

    cout << "Judul Lagu: ";
    getline(cin, judul);

    if (searchTrack(A, judul) != NULL) {
        cout << "Lagu sudah tersedia!\n";
        return;
    }

    cout << "Genre: ";
    getline(cin, genre);

    cout << "Durasi (detik): ";
    cin >> durasi;
    cin.ignore();

    if (durasi <= 0) {
        cout << "Durasi tidak valid!\n";
        return;
    }

    Track *T = new Track;

    T->judul = judul;
    T->genre = genre;
    T->durasi = durasi;
    T->next = NULL;

    if (A->firstTrack == NULL) {
        A->firstTrack = T;
    } else {
        Track *P = A->firstTrack;

        while (P->next != NULL) {
            P = P->next;
        }

        P->next = T;
    }

    cout << "Lagu berhasil ditambahkan!\n";
}

// ================= SHOW TRACK ARTIST =================

void showTrack(Artist *A) {
    if (A == NULL) return;

    Track *T = A->firstTrack;

    cout << "\n===== LAGU " << A->nama << " =====\n";

    if (T == NULL) {
        cout << "Belum ada lagu.\n";
        return;
    }

    while (T != NULL) {
        cout << "Judul  : " << T->judul << endl;
        cout << "Genre  : " << T->genre << endl;
        cout << "Durasi : " << T->durasi << " detik\n";
        cout << "--------------------\n";

        T = T->next;
    }
}

// ================= DELETE TRACK =================

void deleteTrack(Artist *A, ListAlbum LB) {
    string judul;

    cout << "Judul Lagu: ";
    getline(cin, judul);

    Track *P = A->firstTrack;
    Track *prev = NULL;

    while (P != NULL && P->judul != judul) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Lagu tidak ditemukan!\n";
        return;
    }

    if (trackDipakai(LB, P)) {
        cout << "Lagu masih digunakan Album!\n";
        return;
    }

    if (prev == NULL) {
        A->firstTrack = P->next;
    } else {
        prev->next = P->next;
    }

    delete P;

    cout << "Lagu berhasil dihapus!\n";
}

// ================= MENU LAGU ARTIST =================

void menuTrack(Artist *A, ListAlbum LB) {
    int pilihan;

    do {
        cout << "\n===== MENU LAGU ARTIST =====\n";
        cout << "Artist: " << A->nama << endl;
        cout << "1. Input Lagu\n";
        cout << "2. Show Lagu\n";
        cout << "3. Delete Lagu\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";

        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
                insertTrack(A);
                break;

            case 2:
                showTrack(A);
                break;

            case 3:
                deleteTrack(A, LB);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ================= MENU ARTIST =================

void menuArtist(ListArtist &LA, ListAlbum LB) {
    int pilihan;

    do {
        cout << "\n===== MENU ARTIST =====\n";
        cout << "1. Input Artist\n";
        cout << "2. Show Artist\n";
        cout << "3. Pilih Artist dan Kelola Lagu\n";
        cout << "4. Delete Artist\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";

        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
                insertArtist(LA);
                break;

            case 2:
                showArtist(LA);
                break;

            case 3: {
                Artist *A = pilihArtist(LA);

                if (A != NULL) {
                    menuTrack(A, LB);
                }

                break;
            }

            case 4:
                deleteArtist(LA, LB);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ================= SEARCH ALBUM =================

Album* searchAlbum(ListAlbum LB, string judul) {
    Album *P = LB.first;

    while (P != NULL) {
        if (P->judul == judul) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

// ================= INPUT ALBUM =================

Album* insertAlbum(ListAlbum &LB) {
    string judul;
    int tahun;

    cout << "Nama Album: ";
    getline(cin, judul);

    if (searchAlbum(LB, judul) != NULL) {
        cout << "Album sudah tersedia!\n";
        return NULL;
    }

    cout << "Tahun Rilis: ";
    cin >> tahun;
    cin.ignore();

    Album *P = new Album;

    P->judul = judul;
    P->tahun = tahun;
    P->firstTrack = NULL;
    P->next = NULL;

    if (LB.first == NULL) {
        LB.first = P;
    } else {
        Album *Q = LB.first;

        while (Q->next != NULL) {
            Q = Q->next;
        }

        Q->next = P;
    }

    cout << "Album berhasil ditambahkan!\n";

    return P;
}

// ================= SHOW ALBUM =================

void showAlbum(ListAlbum LB) {
    Album *P = LB.first;

    cout << "\n===== DAFTAR ALBUM =====\n";

    if (P == NULL) {
        cout << "Belum ada Album.\n";
        return;
    }

    while (P != NULL) {
        cout << "Judul : " << P->judul << endl;
        cout << "Tahun : " << P->tahun << endl;
        cout << "--------------------\n";

        P = P->next;
    }
}

// ================= PILIH ALBUM =================

Album* pilihAlbum(ListAlbum LB) {
    string judul;

    showAlbum(LB);

    if (LB.first == NULL) {
        return NULL;
    }

    cout << "Masukkan judul Album: ";
    getline(cin, judul);

    Album *A = searchAlbum(LB, judul);

    if (A == NULL) {
        cout << "Album tidak ditemukan!\n";
    }

    return A;
}

// ================= TAMBAHKAN LAGU KE ALBUM =================

void tambahLaguAlbum(Album *A, Artist *Art, Track *T) {
    AlbumTrack *P = A->firstTrack;

    while (P != NULL) {
        if (P->lagu == T) {
            cout << "Lagu sudah ada di Album ini!\n";
            return;
        }

        P = P->next;
    }

    AlbumTrack *AT = new AlbumTrack;

    AT->lagu = T;
    AT->pemilik = Art;
    AT->next = NULL;

    if (A->firstTrack == NULL) {
        A->firstTrack = AT;
    } else {
        AlbumTrack *Q = A->firstTrack;

        while (Q->next != NULL) {
            Q = Q->next;
        }

        Q->next = AT;
    }

    cout << "Lagu berhasil dimasukkan ke Album!\n";
}

// ================= SEARCH LAGU =================

void searchLaguAlbum(Album *A, ListArtist LA) {
    string nama, judul;

    cout << "\n===== SEARCH LAGU =====\n";

    showArtist(LA);

    cout << "Nama Artist: ";
    getline(cin, nama);

    Artist *Art = searchArtist(LA, nama);

    if (Art == NULL) {
        cout << "Artist tidak ditemukan!\n";
        return;
    }

    cout << "Judul Lagu: ";
    getline(cin, judul);

    Track *T = searchTrack(Art, judul);

    if (T == NULL) {
        cout << "Lagu tidak ditemukan!\n";
        return;
    }

    cout << "\nLagu ditemukan: " << T->judul << endl;

    tambahLaguAlbum(A, Art, T);
}

// ================= SHOW SEMUA ARTIST DAN LAGU =================

void showSemuaLagu(ListArtist LA) {
    Artist *A = LA.first;

    cout << "\n===== SEMUA ARTIST DAN LAGU =====\n";

    if (A == NULL) {
        cout << "Belum ada Artist.\n";
        return;
    }

    while (A != NULL) {
        cout << "\nArtist: " << A->nama << endl;

        Track *T = A->firstTrack;

        if (T == NULL) {
            cout << "Belum ada lagu.\n";
        }

        while (T != NULL) {
            cout << "- " << T->judul
                 << " | " << T->genre
                 << " | " << T->durasi << " detik\n";

            T = T->next;
        }

        A = A->next;
    }
}

// ================= PILIH LAGU DARI DAFTAR =================

void pilihDariDaftar(Album *A, ListArtist LA) {
    showSemuaLagu(LA);

    if (LA.first == NULL) return;

    string nama, judul;

    cout << "\nPilih Artist: ";
    getline(cin, nama);

    Artist *Art = searchArtist(LA, nama);

    if (Art == NULL) {
        cout << "Artist tidak ditemukan!\n";
        return;
    }

    showTrack(Art);

    cout << "Pilih Judul Lagu: ";
    getline(cin, judul);

    Track *T = searchTrack(Art, judul);

    if (T == NULL) {
        cout << "Lagu tidak ditemukan!\n";
        return;
    }

    tambahLaguAlbum(A, Art, T);
}

// ================= SHOW LAGU ALBUM =================

void showLaguAlbum(Album *A) {
    AlbumTrack *P = A->firstTrack;

    cout << "\n===== LAGU ALBUM: " << A->judul << " =====\n";

    if (P == NULL) {
        cout << "Album belum memiliki lagu.\n";
        return;
    }

    while (P != NULL) {
        cout << "Artist : " << P->pemilik->nama << endl;
        cout << "Judul  : " << P->lagu->judul << endl;
        cout << "Genre  : " << P->lagu->genre << endl;
        cout << "Durasi : " << P->lagu->durasi << " detik\n";
        cout << "--------------------\n";

        P = P->next;
    }
}

// ================= DELETE LAGU DARI ALBUM =================

void deleteLaguAlbum(Album *A) {
    string nama, judul;

    cout << "Nama Artist: ";
    getline(cin, nama);

    cout << "Judul Lagu: ";
    getline(cin, judul);

    AlbumTrack *P = A->firstTrack;
    AlbumTrack *prev = NULL;

    while (P != NULL &&
          !(P->pemilik->nama == nama &&
            P->lagu->judul == judul)) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Lagu tidak ditemukan di Album!\n";
        return;
    }

    if (prev == NULL) {
        A->firstTrack = P->next;
    } else {
        prev->next = P->next;
    }

    delete P;

    cout << "Lagu berhasil dihapus dari Album!\n";
}

// ================= DELETE ALBUM =================

void deleteAlbum(ListAlbum &LB) {
    string judul;

    cout << "Judul Album: ";
    getline(cin, judul);

    Album *P = LB.first;
    Album *prev = NULL;

    while (P != NULL && P->judul != judul) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Album tidak ditemukan!\n";
        return;
    }

    if (prev == NULL) {
        LB.first = P->next;
    } else {
        prev->next = P->next;
    }

    while (P->firstTrack != NULL) {
        AlbumTrack *AT = P->firstTrack;
        P->firstTrack = AT->next;
        delete AT;
    }

    delete P;

    cout << "Album berhasil dihapus!\n";
}

// ================= MENU KELOLA ALBUM =================

void menuKelolaAlbum(Album *A, ListArtist LA) {
    int pilihan;

    do {
        cout << "\n===== KELOLA LAGU ALBUM =====\n";
        cout << "Album: " << A->judul << endl;
        cout << "1. Search Lagu\n";
        cout << "2. Show Artist dan Lagu\n";
        cout << "3. Show Lagu Album\n";
        cout << "4. Hapus Lagu Album\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";

        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
                searchLaguAlbum(A, LA);
                break;

            case 2:
                pilihDariDaftar(A, LA);
                break;

            case 3:
                showLaguAlbum(A);
                break;

            case 4:
                deleteLaguAlbum(A);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ================= MENU ALBUM =================

void menuAlbum(ListAlbum &LB, ListArtist LA) {
    int pilihan;

    do {
        cout << "\n===== MENU ALBUM =====\n";
        cout << "1. Input Album\n";
        cout << "2. Show Album\n";
        cout << "3. Search Album\n";
        cout << "4. Delete Album\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";

        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: {
                Album *A = insertAlbum(LB);

                if (A != NULL) {
                    menuKelolaAlbum(A, LA);
                }

                break;
            }

            case 2:
                showAlbum(LB);
                break;

            case 3: {
                Album *A = pilihAlbum(LB);

                if (A != NULL) {
                    menuKelolaAlbum(A, LA);
                }

                break;
            }

            case 4:
                deleteAlbum(LB);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ================= DELETE ALL =================

void deleteAll(ListArtist &LA, ListAlbum &LB) {
    while (LB.first != NULL) {
        Album *A = LB.first;
        LB.first = A->next;

        while (A->firstTrack != NULL) {
            AlbumTrack *AT = A->firstTrack;
            A->firstTrack = AT->next;
            delete AT;
        }

        delete A;
    }

    while (LA.first != NULL) {
        Artist *A = LA.first;
        LA.first = A->next;

        while (A->firstTrack != NULL) {
            Track *T = A->firstTrack;
            A->firstTrack = T->next;
            delete T;
        }

        delete A;
    }
}
