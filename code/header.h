#ifndef MUSIC_H
#define MUSIC_H

struct Lagu {
    char judul[100];
    int durasi;
    int jumlahPutar;
    Lagu *prev;
    Lagu *next;
};

struct ListLagu {
    Lagu *first;
    Lagu *last;
};

struct Album {
    char judul[100];
    int tahun;
    ListLagu listLagu;
    Album *prev;
    Album *next;
};

struct ListAlbum {
    Album *first;
    Album *last;
};

struct Artist {
    char nama[100];
    ListAlbum listAlbum;
    Artist *prev;
    Artist *next;
};

struct ListArtist {
    Artist *first;
    Artist *last;
};

void copyText(char tujuan[], const char sumber[]);
bool equalText(const char a[], const char b[]);
void inputText(char hasil[], const char pesan[]);
int inputAngka(const char pesan[], int minimum);
void tampilDurasi(int detik);

void createListLagu(ListLagu &L);
void createListAlbum(ListAlbum &L);
void createListArtist(ListArtist &L);

Artist* createArtist(const char nama[]);
Album* createAlbum(const char judul[], int tahun);
Lagu* createLagu(const char judul[], int durasi, int jumlahPutar);

Artist* findArtist(ListArtist L, const char nama[]);
Album* findAlbum(ListAlbum L, const char judul[]);
Lagu* findLagu(ListLagu L, const char judul[]);

void insertArtist(ListArtist &L, Artist *P);
void insertAlbum(ListAlbum &L, Album *P);
void insertLagu(ListLagu &L, Lagu *P);

void deleteAllLagu(ListLagu &L);
void deleteAllAlbum(ListAlbum &L);
void deleteAllArtist(ListArtist &L);
void deleteLagu(ListLagu &L, Lagu *P);
void deleteAlbum(ListAlbum &L, Album *P);
void deleteArtist(ListArtist &L, Artist *P);

void printLagu(ListLagu L);
void printAlbum(ListAlbum L);
void printArtist(ListArtist L);

void menuArtist(ListArtist &L);
void menuAlbum(ListArtist &L);
void menuLagu(ListArtist &L);

#endif
