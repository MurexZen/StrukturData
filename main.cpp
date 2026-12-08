#include "cinema.h"

int main()
{
    int pilih;
    bool selesai = false;

    ListFilm L;
    createListFilm(L);

    while (!selesai){
        tampilan();
        pilih = bacaAngka("Pilih (1/2/3/4/5/6): ");
        if (pilih == 1){
            if (isEmptyFilm(L)){
                cout << "Data kosong." << endl;
            } else {
                displayFilm(L);
            }
        } else if (pilih == 2){
            if (isEmptyFilm(L)){
                cout << "Data kosong." << endl;
            } else {
                displayStudioByFilm(L);
            }
        } else if (pilih == 3){
            pilih3(L);
        } else if (pilih == 4){
            if (isEmptyFilm(L)){
                cout << "Data kosong tidak bisa melakukan pencarian." << endl;
            } else {
                searchFilmByJudul(L);
            }
        } else if (pilih == 5){
            if (isEmptyFilm(L)){
                cout << "Data kosong." << endl;
            } else {
                statistik(L);
            }
        } else if (pilih == 6){
            selesai = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
    return 0;
}
