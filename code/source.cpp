
#include "header.h"

void createList(ListArtist &L) {
    L.first = nullptr;
}

Artist* createArtist(string nama) {
    Artist* P = new Artist;
    P->nama = nama;
    P->firstAlbum = nullptr;
    P->next = nullptr;
    return P;
}

Album* createAlbum(string judul, int tahun) {
    Album* P = new Album;
    P->judul = judul;
    P->tahun = tahun;
    P->firstLagu = nullptr;
    P->next = nullptr;
    return P;
}

Lagu* createLagu(string judul, string genre, int durasi, int jumlahPutar) {
    Lagu* P = new Lagu;
    P->judul = judul;
    P->genre = genre;
    P->durasi = durasi;
    P->jumlahPutar = jumlahPutar;
    P->next = nullptr;
    return P;
}

Artist* findArtist(ListArtist L, string nama) {
    Artist* P = L.first;

    while (P != nullptr) {
        if (P->nama == nama) {
            return P;
        }
        P = P->next;
    }

    return nullptr;
}

Album* findAlbum(Artist* A, string judul) {
    if (A == nullptr) {
        return nullptr;
    }

    Album* P = A->firstAlbum;

    while (P != nullptr) {
        if (P->judul == judul) {
            return P;
        }
        P = P->next;
    }

    return nullptr;
}

Lagu* findLagu(Album* B, string judul) {
    if (B == nullptr) {
        return nullptr;
    }

    Lagu* P = B->firstLagu;

    while (P != nullptr) {
        if (P->judul == judul) {
            return P;
        }
        P = P->next;
    }

    return nullptr;
}

void insertArtist(ListArtist &L, Artist* P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        Artist* Q = L.first;

        while (Q->next != nullptr) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

void insertAlbum(Artist* A, Album* P) {
    if (A == nullptr) {
        return;
    }

    if (A->firstAlbum == nullptr) {
        A->firstAlbum = P;
    } else {
        Album* Q = A->firstAlbum;

        while (Q->next != nullptr) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

void insertLagu(Album* B, Lagu* P) {
    if (B == nullptr) {
        return;
    }

    if (B->firstLagu == nullptr) {
        B->firstLagu = P;
    } else {
        Lagu* Q = B->firstLagu;

        while (Q->next != nullptr) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

void deleteLagu(Album* B, string judul) {
    if (B == nullptr) {
        return;
    }

    Lagu* P = B->firstLagu;
    Lagu* Q = nullptr;

    while (P != nullptr && P->judul != judul) {
        Q = P;
        P = P->next;
    }

    if (P != nullptr) {
        if (Q == nullptr) {
            B->firstLagu = P->next;
        } else {
            Q->next = P->next;
        }

        delete P;
        cout << "Lagu berhasil dihapus." << endl;
    } else {
        cout << "Lagu tidak ditemukan." << endl;
    }
}

void deleteAlbum(Artist* A, string judul) {
    if (A == nullptr) {
        return;
    }

    Album* P = A->firstAlbum;
    Album* Q = nullptr;

    while (P != nullptr && P->judul != judul) {
        Q = P;
        P = P->next;
    }

    if (P != nullptr) {
        if (Q == nullptr) {
            A->firstAlbum = P->next;
        } else {
            Q->next = P->next;
        }

        Lagu* C = P->firstLagu;

        while (C != nullptr) {
            Lagu* temp = C;
            C = C->next;
            delete temp;
        }

        delete P;
        cout << "Album dan seluruh lagunya berhasil dihapus." << endl;
    } else {
        cout << "Album tidak ditemukan." << endl;
    }
}

void deleteArtist(ListArtist &L, string nama) {
    Artist* P = L.first;
    Artist* Q = nullptr;

    while (P != nullptr && P->nama != nama) {
        Q = P;
        P = P->next;
    }

    if (P != nullptr) {
        if (Q == nullptr) {
            L.first = P->next;
        } else {
            Q->next = P->next;
        }

        Album* B = P->firstAlbum;

        while (B != nullptr) {
            Album* tempAlbum = B;
            B = B->next;

            Lagu* C = tempAlbum->firstLagu;

            while (C != nullptr) {
                Lagu* tempLagu = C;
                C = C->next;
                delete tempLagu;
            }

            delete tempAlbum;
        }

        delete P;
        cout << "Artist beserta seluruh album dan lagunya berhasil dihapus." << endl;
    } else {
        cout << "Artist tidak ditemukan." << endl;
    }
}

void printArtist(Artist* A) {
    if (A == nullptr) {
        cout << "Artist tidak ditemukan." << endl;
    } else {
        cout << "Nama Artist: " << A->nama << endl;
    }
}

void printAlbum(Album* B) {
    if (B == nullptr) {
        cout << "Album tidak ditemukan." << endl;
    } else {
        cout << "Judul Album: " << B->judul << endl;
        cout << "Tahun: " << B->tahun << endl;

        Lagu* C = B->firstLagu;

        if (C == nullptr) {
            cout << "Belum ada lagu." << endl;
        } else {
            cout << "Daftar Lagu:" << endl;

            while (C != nullptr) {
                cout << "Judul: " << C->judul << endl;
                cout << "Genre: " << C->genre << endl;
                cout << "Durasi: " << C->durasi << " menit" << endl;
                cout << "Jumlah Putar: " << C->jumlahPutar << endl;
                cout << "--------------------" << endl;

                C = C->next;
            }
        }
    }
}

void printLagu(Lagu* C) {
    if (C == nullptr) {
        cout << "Lagu tidak ditemukan." << endl;
    } else {
        cout << "Judul Lagu: " << C->judul << endl;
        cout << "Genre: " << C->genre << endl;
        cout << "Durasi: " << C->durasi << " menit" << endl;
        cout << "Jumlah Putar: " << C->jumlahPutar << endl;
    }
}

void printAll(ListArtist L) {
    Artist* A = L.first;

    if (A == nullptr) {
        cout << "Data musik masih kosong." << endl;
    }

    while (A != nullptr) {
        cout << "\n================================" << endl;
        cout << "Artist: " << A->nama << endl;

        Album* B = A->firstAlbum;

        if (B == nullptr) {
            cout << "Belum memiliki album." << endl;
        }

        while (B != nullptr) {
            cout << "\nAlbum: " << B->judul << endl;
            cout << "Tahun: " << B->tahun << endl;

            Lagu* C = B->firstLagu;

            if (C == nullptr) {
                cout << "Belum memiliki lagu." << endl;
            }

            while (C != nullptr) {
                cout << "  Lagu: " << C->judul << endl;
                cout << "  Genre: " << C->genre << endl;
                cout << "  Durasi: " << C->durasi << " menit" << endl;
                cout << "  Jumlah Putar: " << C->jumlahPutar << endl;

                C = C->next;
            }

            B = B->next;
        }

        A = A->next;
    }
}

void menuArtist(ListArtist &L) {
    int pilihan;
    string nama;

    do {
        cout << "\n===== MENU ARTIST =====" << endl;
        cout << "1. Tambah Artist" << endl;
        cout << "2. Cari Artist" << endl;
        cout << "3. Hapus Artist" << endl;
        cout << "4. Tampilkan Artist" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            cout << "Nama Artist: ";
            getline(cin, nama);

            if (findArtist(L, nama) == nullptr) {
                insertArtist(L, createArtist(nama));
                cout << "Artist berhasil ditambahkan." << endl;
            } else {
                cout << "Artist sudah tersedia." << endl;
            }

        } else if (pilihan == 2) {
            cout << "Nama Artist yang dicari: ";
            getline(cin, nama);
            printArtist(findArtist(L, nama));

        } else if (pilihan == 3) {
            cout << "Nama Artist yang dihapus: ";
            getline(cin, nama);
            deleteArtist(L, nama);

        } else if (pilihan == 4) {
            Artist* A = L.first;

            if (A == nullptr) {
                cout << "Data Artist masih kosong." << endl;
            }

            while (A != nullptr) {
                printArtist(A);
                A = A->next;
            }

        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);
}

void menuAlbum(ListArtist &L) {
    int pilihan;
    int tahun;
    string namaArtist;
    string judul;

    do {
        cout << "\n===== MENU ALBUM =====" << endl;
        cout << "1. Tambah Album" << endl;
        cout << "2. Cari Album" << endl;
        cout << "3. Hapus Album" << endl;
        cout << "4. Tampilkan Album" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album: ";
                getline(cin, judul);

                if (findAlbum(A, judul) == nullptr) {
                    cout << "Tahun Album: ";
                    cin >> tahun;
                    cin.ignore();

                    insertAlbum(A, createAlbum(judul, tahun));
                    cout << "Album berhasil ditambahkan." << endl;
                } else {
                    cout << "Album sudah tersedia pada Artist tersebut." << endl;
                }
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan == 2) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album yang dicari: ";
                getline(cin, judul);
                printAlbum(findAlbum(A, judul));
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan == 3) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album yang dihapus: ";
                getline(cin, judul);
                deleteAlbum(A, judul);
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan == 4) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                Album* B = A->firstAlbum;

                if (B == nullptr) {
                    cout << "Artist belum memiliki album." << endl;
                }

                while (B != nullptr) {
                    printAlbum(B);
                    cout << "--------------------" << endl;
                    B = B->next;
                }
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);
}

void menuLagu(ListArtist &L) {
    int pilihan;
    int durasi;
    int jumlahPutar;
    string namaArtist;
    string judulAlbum;
    string judulLagu;
    string genre;

    do {
        cout << "\n===== MENU LAGU =====" << endl;
        cout << "1. Tambah Lagu" << endl;
        cout << "2. Cari Lagu" << endl;
        cout << "3. Hapus Lagu" << endl;
        cout << "4. Tampilkan Lagu" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album: ";
                getline(cin, judulAlbum);

                Album* B = findAlbum(A, judulAlbum);

                if (B != nullptr) {
                    cout << "Judul Lagu: ";
                    getline(cin, judulLagu);

                    if (findLagu(B, judulLagu) == nullptr) {
                        cout << "Genre Lagu: ";
                        getline(cin, genre);

                        cout << "Durasi menit: ";
                        cin >> durasi;

                        cout << "Jumlah Putar: ";
                        cin >> jumlahPutar;
                        cin.ignore();

                        insertLagu(B, createLagu(judulLagu, genre, durasi, jumlahPutar));
                        cout << "Lagu berhasil ditambahkan." << endl;
                    } else {
                        cout << "Lagu sudah tersedia pada Album tersebut." << endl;
                    }
                } else {
                    cout << "Album tidak ditemukan." << endl;
                }
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan == 2) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album: ";
                getline(cin, judulAlbum);

                Album* B = findAlbum(A, judulAlbum);

                if (B != nullptr) {
                    cout << "Judul Lagu yang dicari: ";
                    getline(cin, judulLagu);
                    printLagu(findLagu(B, judulLagu));
                } else {
                    cout << "Album tidak ditemukan." << endl;
                }
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan == 3) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album: ";
                getline(cin, judulAlbum);

                Album* B = findAlbum(A, judulAlbum);

                if (B != nullptr) {
                    cout << "Judul Lagu yang dihapus: ";
                    getline(cin, judulLagu);
                    deleteLagu(B, judulLagu);
                } else {
                    cout << "Album tidak ditemukan." << endl;
                }
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan == 4) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album: ";
                getline(cin, judulAlbum);

                Album* B = findAlbum(A, judulAlbum);

                if (B != nullptr) {
                    Lagu* C = B->firstLagu;

                    if (C == nullptr) {
                        cout << "Album belum memiliki lagu." << endl;
                    }

                    while (C != nullptr) {
                        printLagu(C);
                        cout << "--------------------" << endl;
                        C = C->next;
                    }
                } else {
                    cout << "Album tidak ditemukan." << endl;
                }
            } else {
                cout << "Artist tidak ditemukan." << endl;
            }

        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);
}
