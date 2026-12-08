#ifndef CINEMA_H_INCLUDED
#define CINEMA_H_INCLUDED
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

typedef struct elemenFilm *adrFilm;
typedef struct elemenStudio *adrStudio;

// Data Film (parent)
struct Film {
    int idFilm, durasi;
    string judul, genre;
};

// Data Studio + jadwal tayang (child)
struct Studio {
    int idStudio, kapasitas, harga;
    string namaStudio, jamTayang;
};

struct elemenFilm {
    Film info;
    adrFilm next, prev;
    adrStudio firstStudio;   // penghubung ke list child
};

struct elemenStudio {
    Studio info;
    adrStudio next, prev;
};

struct ListFilm {
    adrFilm first, last;
};

// List
void createListFilm(ListFilm &L);
bool isEmptyFilm(ListFilm L);
bool isEmptyStudio(adrFilm p);

// Create Elemen
adrFilm createElemenFilm(int id, string judul, string genre, int durasi);
adrStudio createElemenStudio(int id, string nama, string jam, int kapasitas, int harga);

// Add
void addFilm(ListFilm &L, adrFilm p);
void addStudio(adrFilm &p, adrStudio &q);

// Search
adrFilm searchFilm(ListFilm L, int id);
adrStudio searchStudio(adrFilm p, int id);
bool cekIdStudio(ListFilm L, int id);
bool cekBentrok(ListFilm L, string nama, string jam, int idKecuali);
void searchFilmByJudul(ListFilm L);

// Edit
void editFilm(ListFilm &L);
void editStudio(ListFilm &L);

// Delete
void deleteFilm(ListFilm &L);
void deleteStudio(ListFilm &L);

// Display
void tampilan();
void tampilan2();
void displayFilm(ListFilm L);
void displayStudioByFilm(ListFilm L);
void statistik(ListFilm L);
int countStudioByFilm(adrFilm p);

// Pilihan
void pilih3(ListFilm &L);

// Input User
int bacaAngka(string pesan);
void inputFilm(ListFilm &L);
void inputStudio(ListFilm &L);

#endif // CINEMA_H_INCLUDED
