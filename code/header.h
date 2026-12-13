
#ifndef MUSIC_H
#define MUSIC_H

#include <iostream>
using namespace std;

struct Lagu {
    string judul;
    string genre;
    int durasi;
    int jumlahPutar;
    Lagu* next;
};

struct Album {
    string judul;
    int tahun;
    Lagu* firstLagu;
    Album* next;
};

struct Artist {
    string nama;
    Album* firstAlbum;
    Artist* next;
};

struct ListArtist {
    Artist* first;
};

void createList(ListArtist &L);

Artist* createArtist(string nama);
Album* createAlbum(string judul, int tahun);
Lagu* createLagu(string judul, string genre, int durasi, int jumlahPutar);

Artist* findArtist(ListArtist L, string nama);
Album* findAlbum(Artist* A, string judul);
Lagu* findLagu(Album* B, string judul);

void insertArtist(ListArtist &L, Artist* P);
void insertAlbum(Artist* A, Album* P);
void insertLagu(Album* B, Lagu* P);

void deleteLagu(Album* B, string judul);
void deleteAlbum(Artist* A, string judul);
void deleteArtist(ListArtist &L, string nama);

void printArtist(Artist* A);
void printAlbum(Album* B);
void printLagu(Lagu* C);
void printAll(ListArtist L);

void menuArtist(ListArtist &L);
void menuAlbum(ListArtist &L);
void menuLagu(ListArtist &L);

#endif
