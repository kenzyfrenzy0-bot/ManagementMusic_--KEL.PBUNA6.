
#include "Music.h"

int main() {
    ListArtist LA;
    ListAlbum LB;

    createList(LA, LB);

    int pilihan;

    do {
        cout << "\n===== MUSIC MANAGEMENT =====\n";
        cout << "1. Artist\n";
        cout << "2. Album\n";
        cout << "0. Exit\n";
        cout << "Pilih Menu: ";

        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
                menuArtist(LA, LB);
                break;

            case 2:
                menuAlbum(LB, LA);
                break;

            case 0:
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    deleteAll(LA, LB);

    return 0;
}
