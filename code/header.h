#ifndef MUSIC_H
#define MUSIC_H

#include <iostream>
#include <string>

using namespace std;

struct Lagu {
    string judul;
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
Lagu* createLagu(string judul, int durasi, int jumlahPutar);

Artist* findArtist(ListArtist L, string nama);
Album* findAlbum(Artist* A, string judul);
Lagu* findLagu(Album* B, string judul);

void insertArtist(ListArtist &L, Artist* A);
void insertAlbum(Artist* A, Album* B);
void insertLagu(Album* B, Lagu* C);

void deleteArtist(ListArtist &L, string nama);
void deleteAlbum(Artist* A, string judul);
void deleteLagu(Album* B, string judul);

void printArtist(ListArtist L);
void printAlbum(Artist* A);
void printLagu(Album* B);
void printAll(ListArtist L);

void menuArtist(ListArtist &L);
void menuAlbum(ListArtist &L);
void menuLagu(ListArtist &L);

#endif