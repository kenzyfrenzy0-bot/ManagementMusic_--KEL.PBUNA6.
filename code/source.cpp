#include "music.h"

void createList(ListArtist &L) {
    L.first = nullptr;
}

Artist* createArtist(string nama) {
    Artist* A = new Artist;
    A->nama = nama;
    A->firstAlbum = nullptr;
    A->next = nullptr;
    return A;
}

Album* createAlbum(string judul, int tahun) {
    Album* B = new Album;
    B->judul = judul;
    B->tahun = tahun;
    B->firstLagu = nullptr;
    B->next = nullptr;
    return B;
}

Lagu* createLagu(string judul, int durasi, int jumlahPutar) {
    Lagu* C = new Lagu;
    C->judul = judul;
    C->durasi = durasi;
    C->jumlahPutar = jumlahPutar;
    C->next = nullptr;
    return C;
}

Artist* findArtist(ListArtist L, string nama) {
    Artist* A = L.first;

    while (A != nullptr) {
        if (A->nama == nama) {
            return A;
        }
        A = A->next;
    }

    return nullptr;
}

Album* findAlbum(Artist* A, string judul) {
    if (A == nullptr) {
        return nullptr;
    }

    Album* B = A->firstAlbum;

    while (B != nullptr) {
        if (B->judul == judul) {
            return B;
        }
        B = B->next;
    }

    return nullptr;
}

Lagu* findLagu(Album* B, string judul) {
    if (B == nullptr) {
        return nullptr;
    }

    Lagu* C = B->firstLagu;

    while (C != nullptr) {
        if (C->judul == judul) {
            return C;
        }
        C = C->next;
    }

    return nullptr;
}

void insertArtist(ListArtist &L, Artist* A) {
    if (L.first == nullptr) {
        L.first = A;
    } else {
        Artist* temp = L.first;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = A;
    }
}

void insertAlbum(Artist* A, Album* B) {
    if (A == nullptr) {
        return;
    }

    if (A->firstAlbum == nullptr) {
        A->firstAlbum = B;
    } else {
        Album* temp = A->firstAlbum;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = B;
    }
}

void insertLagu(Album* B, Lagu* C) {
    if (B == nullptr) {
        return;
    }

    if (B->firstLagu == nullptr) {
        B->firstLagu = C;
    } else {
        Lagu* temp = B->firstLagu;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = C;
    }
}

void deleteLagu(Album* B, string judul) {
    if (B == nullptr) {
        cout << "Album tidak ditemukan.\n";
        return;
    }

    Lagu* temp = B->firstLagu;
    Lagu* prev = nullptr;

    while (temp != nullptr && temp->judul != judul) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Lagu tidak ditemukan.\n";
    } else {
        if (prev == nullptr) {
            B->firstLagu = temp->next;
        } else {
            prev->next = temp->next;
        }

        delete temp;
        cout << "Lagu berhasil dihapus.\n";
    }
}

void deleteAlbum(Artist* A, string judul) {
    if (A == nullptr) {
        cout << "Artist tidak ditemukan.\n";
        return;
    }

    Album* temp = A->firstAlbum;
    Album* prev = nullptr;

    while (temp != nullptr && temp->judul != judul) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Album tidak ditemukan.\n";
    } else {
        if (prev == nullptr) {
            A->firstAlbum = temp->next;
        } else {
            prev->next = temp->next;
        }

        Lagu* lagu = temp->firstLagu;

        while (lagu != nullptr) {
            Lagu* hapus = lagu;
            lagu = lagu->next;
            delete hapus;
        }

        delete temp;
        cout << "Album dan seluruh lagunya berhasil dihapus.\n";
    }
}

void deleteArtist(ListArtist &L, string nama) {
    Artist* temp = L.first;
    Artist* prev = nullptr;

    while (temp != nullptr && temp->nama != nama) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Artist tidak ditemukan.\n";
    } else {
        if (prev == nullptr) {
            L.first = temp->next;
        } else {
            prev->next = temp->next;
        }

        Album* album = temp->firstAlbum;

        while (album != nullptr) {
            Album* hapusAlbum = album;
            album = album->next;

            Lagu* lagu = hapusAlbum->firstLagu;

            while (lagu != nullptr) {
                Lagu* hapusLagu = lagu;
                lagu = lagu->next;
                delete hapusLagu;
            }

            delete hapusAlbum;
        }

        delete temp;
        cout << "Artist beserta seluruh album dan lagunya berhasil dihapus.\n";
    }
}

void printArtist(ListArtist L) {
    Artist* A = L.first;

    if (A == nullptr) {
        cout << "Belum ada artist.\n";
    }

    while (A != nullptr) {
        cout << "\nNama Artist: " << A->nama << endl;
        A = A->next;
    }
}

void printLagu(Album* B) {
    if (B == nullptr) {
        cout << "Album tidak ditemukan.\n";
        return;
    }

    Lagu* C = B->firstLagu;

    if (C == nullptr) {
        cout << "Belum ada lagu.\n";
        return;
    }

    while (C != nullptr) {
        cout << "Judul Lagu: " << C->judul << endl;
        cout << "Durasi: " << C->durasi / 60 << " menit "
             << C->durasi % 60 << " detik" << endl;
        cout << "Jumlah Putar: " << C->jumlahPutar << endl;
        C = C->next;
    }
}

void printAlbum(Artist* A) {
    if (A == nullptr) {
        cout << "Artist tidak ditemukan.\n";
        return;
    }

    Album* B = A->firstAlbum;

    cout << "\nArtist: " << A->nama << endl;

    if (B == nullptr) {
        cout << "Belum ada album.\n";
        return;
    }

    while (B != nullptr) {
        cout << "\nJudul Album: " << B->judul << endl;
        cout << "Tahun: " << B->tahun << endl;
        cout << "Daftar Lagu:\n";
        printLagu(B);
        B = B->next;
    }
}

void printAll(ListArtist L) {
    Artist* A = L.first;

    if (A == nullptr) {
        cout << "Belum ada artist.\n";
        return;
    }

    while (A != nullptr) {
        cout << "\n================================\n";
        cout << "Artist: " << A->nama << endl;

        Album* B = A->firstAlbum;

        if (B == nullptr) {
            cout << "Belum ada album.\n";
        }

        while (B != nullptr) {
            cout << "\nAlbum: " << B->judul << endl;
            cout << "Tahun: " << B->tahun << endl;

            Lagu* C = B->firstLagu;

            if (C == nullptr) {
                cout << "Belum ada lagu.\n";
            }

            while (C != nullptr) {
                cout << "  Lagu: " << C->judul << endl;
                cout << "  Durasi: " << C->durasi / 60
                     << " menit " << C->durasi % 60 << " detik\n";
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
        cout << "\n===== MENU ARTIST =====\n";
        cout << "1. Tambah Artist\n";
        cout << "2. Cari Artist\n";
        cout << "3. Hapus Artist\n";
        cout << "4. Tampilkan Artist\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            cout << "Nama Artist: ";
            getline(cin, nama);

            if (findArtist(L, nama) == nullptr) {
                insertArtist(L, createArtist(nama));
                cout << "Artist berhasil ditambahkan.\n";
            } else {
                cout << "Artist sudah terdaftar.\n";
            }
        } else if (pilihan == 2) {
            cout << "Nama Artist yang dicari: ";
            getline(cin, nama);

            Artist* A = findArtist(L, nama);

            if (A != nullptr) {
                cout << "Artist ditemukan: " << A->nama << endl;
                printAlbum(A);
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 3) {
            cout << "Nama Artist yang dihapus: ";
            getline(cin, nama);
            deleteArtist(L, nama);
        } else if (pilihan == 4) {
            printArtist(L);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);
}

void menuAlbum(ListArtist &L) {
    int pilihan;
    int tahun;
    string namaArtist;
    string judul;

    do {
        cout << "\n===== MENU ALBUM =====\n";
        cout << "1. Tambah Album\n";
        cout << "2. Cari Album\n";
        cout << "3. Hapus Album\n";
        cout << "4. Tampilkan Album Artist\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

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
                    cin.ignore(1000, '\n');

                    insertAlbum(A, createAlbum(judul, tahun));
                    cout << "Album berhasil ditambahkan.\n";
                } else {
                    cout << "Album sudah terdaftar pada Artist tersebut.\n";
                }
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 2) {
            cout << "Judul Album yang dicari: ";
            getline(cin, judul);

            Artist* A = L.first;
            bool ditemukan = false;

            while (A != nullptr) {
                Album* B = findAlbum(A, judul);

                if (B != nullptr) {
                    cout << "\nAlbum ditemukan.\n";
                    cout << "Judul Album: " << B->judul << endl;
                    cout << "Artist: " << A->nama << endl;
                    cout << "Tahun: " << B->tahun << endl;
                    cout << "Daftar Lagu:\n";
                    printLagu(B);
                    ditemukan = true;
                }

                A = A->next;
            }

            if (!ditemukan) {
                cout << "Album tidak ditemukan.\n";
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
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);
            printAlbum(A);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);
}

void menuLagu(ListArtist &L) {
    int pilihan;
    int menit;
    int detik;
    int jumlahPutar;
    string namaArtist;
    string judulAlbum;
    string judulLagu;

    do {
        cout << "\n===== MENU LAGU =====\n";
        cout << "1. Tambah Lagu\n";
        cout << "2. Cari Lagu\n";
        cout << "3. Hapus Lagu\n";
        cout << "4. Tampilkan Lagu dalam Album\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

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
                        cout << "Durasi menit: ";
                        cin >> menit;
                        cout << "Durasi detik: ";
                        cin >> detik;
                        cout << "Jumlah Putar: ";
                        cin >> jumlahPutar;
                        cin.ignore(1000, '\n');

                        int durasi = menit * 60 + detik;

                        insertLagu(B, createLagu(judulLagu, durasi, jumlahPutar));
                        cout << "Lagu berhasil ditambahkan.\n";
                    } else {
                        cout << "Lagu sudah ada dalam album tersebut.\n";
                    }
                } else {
                    cout << "Album tidak ditemukan.\n";
                }
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 2) {
            cout << "Judul Lagu yang dicari: ";
            getline(cin, judulLagu);

            Artist* A = L.first;
            bool ditemukan = false;

            while (A != nullptr) {
                Album* B = A->firstAlbum;

                while (B != nullptr) {
                    Lagu* C = findLagu(B, judulLagu);

                    if (C != nullptr) {
                        cout << "\nLagu ditemukan.\n";
                        cout << "Judul Lagu: " << C->judul << endl;
                        cout << "Album: " << B->judul << endl;
                        cout << "Artist: " << A->nama << endl;
                        cout << "Tahun Album: " << B->tahun << endl;
                        cout << "Durasi: " << C->durasi / 60
                             << " menit " << C->durasi % 60 << " detik\n";
                        cout << "Jumlah Putar: " << C->jumlahPutar << endl;
                        ditemukan = true;
                    }

                    B = B->next;
                }

                A = A->next;
            }

            if (!ditemukan) {
                cout << "Lagu tidak ditemukan.\n";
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
                    cout << "Album tidak ditemukan.\n";
                }
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            cout << "Nama Artist: ";
            getline(cin, namaArtist);

            Artist* A = findArtist(L, namaArtist);

            if (A != nullptr) {
                cout << "Judul Album: ";
                getline(cin, judulAlbum);

                Album* B = findAlbum(A, judulAlbum);
                printLagu(B);
            } else {
                cout << "Artist tidak ditemukan.\n";
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);
}