#include "music.h"

int main() {
    ListArtist L;
    createList(L);

    int pilihan;

    do {
        cout << "\n================================\n";
        cout << "       MUSIC MANAGEMENT\n";
        cout << "================================\n";
        cout << "1. Kelola Artist\n";
        cout << "2. Kelola Album\n";
        cout << "3. Kelola Lagu\n";
        cout << "4. Tampilkan Semua Data\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            menuArtist(L);
        } else if (pilihan == 2) {
            menuAlbum(L);
        } else if (pilihan == 3) {
            menuLagu(L);
        } else if (pilihan == 4) {
            printAll(L);
        } else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}