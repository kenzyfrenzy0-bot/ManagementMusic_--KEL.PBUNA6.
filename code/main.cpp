
#include "header.h"

int main() {
    ListArtist L;
    int pilihan;

    createList(L);

    do {
        cout << "\n===== MUSIC MANAGEMENT =====" << endl;
        cout << "1. Menu Artist" << endl;
        cout << "2. Menu Album" << endl;
        cout << "3. Menu Lagu" << endl;
        cout << "4. Tampilkan Semua Data" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();
        
        if (pilihan == 1) {
            menuArtist(L);

        } else if (pilihan == 2) {
            menuAlbum(L);

        } else if (pilihan == 3) {
            menuLagu(L);

        } else if (pilihan == 4) {
            printAll(L);

        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;

        } else {
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);

    return 0;
}
