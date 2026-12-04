
#ifndef MUSIC_H
#define MUSIC_H

#include <iostream>
#include <string>
using namespace std;

// ================= STRUCT =================

struct Track {
    string judul;
    string genre;
    int durasi;
    Track *next;
};

struct Artist {
    string nama;
    Track *firstTrack;
    Artist *next;
};

struct AlbumTrack {
    Track *lagu;
    Artist *pemilik;
    AlbumTrack *next;
};

struct Album {
    string judul;
    int tahun;
    AlbumTrack *firstTrack;
    Album *next;
};

struct ListArtist {
    Artist *first;
};

struct ListAlbum {
    Album *first;
};

// ================= DEKLARASI FUNGSI =================

// Create List
void createList(ListArtist &LA, ListAlbum &LB);

// Artist
Artist* searchArtist(ListArtist LA, string nama);
void insertArtist(ListArtist &LA);
void showArtist(ListArtist LA);
void deleteArtist(ListArtist &LA, ListAlbum LB);
Artist* pilihArtist(ListArtist LA);

// Track
Track* searchTrack(Artist *A, string judul);
void insertTrack(Artist *A);
void showTrack(Artist *A);
void deleteTrack(Artist *A, ListAlbum LB);
void menuTrack(Artist *A, ListAlbum LB);

// Menu Artist
void menuArtist(ListArtist &LA, ListAlbum LB);

// Album
Album* searchAlbum(ListAlbum LB, string judul);
Album* insertAlbum(ListAlbum &LB);
void showAlbum(ListAlbum LB);
Album* pilihAlbum(ListAlbum LB);
void deleteAlbum(ListAlbum &LB);

// Lagu dalam Album
bool trackDipakai(ListAlbum LB, Track *T);
void tambahLaguAlbum(Album *A, Artist *Art, Track *T);
void searchLaguAlbum(Album *A, ListArtist LA);
void showSemuaLagu(ListArtist LA);
void pilihDariDaftar(Album *A, ListArtist LA);
void showLaguAlbum(Album *A);
void deleteLaguAlbum(Album *A);

// Menu Album
void menuKelolaAlbum(Album *A, ListArtist LA);
void menuAlbum(ListAlbum &LB, ListArtist LA);

// Hapus semua data
void deleteAll(ListArtist &LA, ListAlbum &LB);

#endif
