#include "music.h"
#include <iostream>

using namespace std;

int main() {
    ListArtist listArtist;
    int pilihan;

    createListArtist(listArtist);

    do {
        cout << "\n===== MUSIC MANAGEMENT =====\n";
        cout << "1. Kelola Artist\n";
        cout << "2. Kelola Album\n";
        cout << "3. Kelola Lagu\n";
        cout << "4. Tampilkan Semua Data\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        pilihan = inputAngka();

        if (pilihan == 1) {
            menuArtist(listArtist);
        } else if (pilihan == 2) {
            menuAlbum(listArtist);
        } else if (pilihan == 3) {
            menuLagu(listArtist);
        } else if (pilihan == 4) {
            printArtist(listArtist);
        } else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}