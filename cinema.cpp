#include "cinema.h"

//List
void createListFilm(ListFilm &L){
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyFilm(ListFilm L){
    return L.first == nullptr;
}

bool isEmptyStudio(adrFilm p){
    return p->firstStudio == nullptr;
}

//Create Elemen
adrFilm createElemenFilm(int id, string judul, string genre, int durasi){
    adrFilm p = new elemenFilm;
    p->info.idFilm = id;
    p->info.judul = judul;
    p->info.genre = genre;
    p->info.durasi = durasi;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstStudio = nullptr;
    return p;
}

adrStudio createElemenStudio(int id, string nama, string jam, int kapasitas, int harga){
    adrStudio q = new elemenStudio;
    q->info.idStudio = id;
    q->info.namaStudio = nama;
    q->info.jamTayang = jam;
    q->info.kapasitas = kapasitas;
    q->info.harga = harga;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

//Add
void addFilm(ListFilm &L, adrFilm p){
    if (isEmptyFilm(L)){
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

void addStudio(adrFilm &p, adrStudio &q){
    if (isEmptyStudio(p)){
        p->firstStudio = q;
    } else {
        adrStudio r = p->firstStudio;
        while (r->next != nullptr){
            r = r->next;
        }
        r->next = q;
        q->prev = r;
    }
}

//Search
adrFilm searchFilm(ListFilm L, int id){
    adrFilm p = L.first;
    while (p != nullptr){
        if (p->info.idFilm == id){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrStudio searchStudio(adrFilm p, int id){
    adrStudio q = p->firstStudio;
    while (q != nullptr){
        if (q->info.idStudio == id){
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

// true jika ID studio sudah dipakai di film mana pun
bool cekIdStudio(ListFilm L, int id){
    adrFilm p = L.first;
    while (p != nullptr){
        if (searchStudio(p, id) != nullptr){
            return true;
        }
        p = p->next;
    }
    return false;
}

// true jika nama studio + jam tayang sudah dipakai (idKecuali = studio yang sedang diedit)
bool cekBentrok(ListFilm L, string nama, string jam, int idKecuali){
    adrFilm p = L.first;
    while (p != nullptr){
        adrStudio q = p->firstStudio;
        while (q != nullptr){
            if (q->info.idStudio != idKecuali && q->info.namaStudio == nama && q->info.jamTayang == jam){
                return true;
            }
            q = q->next;
        }
        p = p->next;
    }
    return false;
}

void searchFilmByJudul(ListFilm L){
    string kata;
    bool ketemu = false;
    cout << "Judul film yang dicari: ";
    cin >> ws;
    getline(cin, kata);

    adrFilm p = L.first;
    while (p != nullptr){
        if (p->info.judul.find(kata) != string::npos){
            cout << "[" << p->info.idFilm << "] " << p->info.judul
                 << " | " << p->info.genre << " | " << p->info.durasi << " menit"
                 << " | " << countStudioByFilm(p) << " studio" << endl;
            ketemu = true;
        }
        p = p->next;
    }
    if (!ketemu){
        cout << "Film tidak ditemukan." << endl;
    }
}

//Edit
void editFilm(ListFilm &L){
    int id = bacaAngka("Masukkan ID Film yang ingin diedit: ");
    adrFilm p = searchFilm(L, id);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    cout << "Judul baru : ";
    cin >> ws;
    getline(cin, p->info.judul);
    cout << "Genre baru : ";
    getline(cin, p->info.genre);
    p->info.durasi = bacaAngka("Durasi baru (menit): ");
    cout << "Film berhasil diedit." << endl;
}

void editStudio(ListFilm &L){
    string nama, jam;
    int idFilm = bacaAngka("Masukkan ID Film: ");
    adrFilm p = searchFilm(L, idFilm);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    int idStudio = bacaAngka("Masukkan ID Studio yang ingin diedit: ");
    adrStudio q = searchStudio(p, idStudio);

    if (q == nullptr){
        cout << "Studio tidak ditemukan pada film ini." << endl;
        return;
    }
    cout << "Nama studio baru : ";
    cin >> ws;
    getline(cin, nama);
    cout << "Jam tayang baru (contoh 19:30): ";
    cin >> jam;
    if (cekBentrok(L, nama, jam, idStudio)){
        cout << "Jadwal bentrok, studio dan jam tersebut sudah dipakai." << endl;
        return;
    }
    q->info.namaStudio = nama;
    q->info.jamTayang = jam;
    q->info.kapasitas = bacaAngka("Kapasitas baru     : ");
    q->info.harga = bacaAngka("Harga tiket baru   : ");
    cout << "Studio berhasil diedit." << endl;
}

//Delete
void deleteFilm(ListFilm &L){
    int id = bacaAngka("ID Film yang ingin dihapus: ");
    adrFilm p = searchFilm(L, id);

    if (isEmptyFilm(L)){
        cout << "List kosong, tidak ada film yang bisa dihapus." << endl;
        return;
    }
    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    // hapus semua studio (child) dulu
    while (p->firstStudio != nullptr){
        adrStudio q = p->firstStudio;
        p->firstStudio = q->next;
        delete q;
    }

    // lepas film (parent) dari list
    if (p == L.first){
        L.first = p->next;
        if (L.first != nullptr){
            L.first->prev = nullptr;
        } else {
            L.last = nullptr;
        }
    } else if (p == L.last){
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
    cout << "Film beserta seluruh studionya berhasil dihapus." << endl;
}

void deleteStudio(ListFilm &L){
    int idFilm = bacaAngka("ID Film: ");
    adrFilm p = searchFilm(L, idFilm);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    int idStudio = bacaAngka("ID Studio yang ingin dihapus: ");
    adrStudio q = searchStudio(p, idStudio);

    if (q == nullptr){
        cout << "Studio tidak ditemukan pada film ini." << endl;
        return;
    }

    if (q == p->firstStudio){          // node pertama
        p->firstStudio = q->next;
        if (p->firstStudio != nullptr){
            p->firstStudio->prev = nullptr;
        }
    } else {                           // node tengah / akhir
        q->prev->next = q->next;
        if (q->next != nullptr){
            q->next->prev = q->prev;
        }
    }
    delete q;
    cout << "Studio berhasil dihapus." << endl;
}

//Display
void tampilan(){
    cout << "========================================================" << endl;
    cout << "|             CINEMA MOVIE SCHEDULING SYSTEM           |" << endl;
    cout << "========================================================" << endl;
    cout << "| 1. Tampilkan Film                                    |" << endl;
    cout << "| 2. Tampilkan Studio Berdasarkan Film                 |" << endl;
    cout << "| 3. Update Film dan Studio                            |" << endl;
    cout << "| 4. Cari Film                                         |" << endl;
    cout << "| 5. Statistik                                         |" << endl;
    cout << "| 6. Keluar                                            |" << endl;
    cout << "========================================================" << endl;
}

void tampilan2(){
    cout << "========================================================" << endl;
    cout << "|                UPDATE FILM & STUDIO                  |" << endl;
    cout << "========================================================" << endl;
    cout << "| 1. Tambah Film                                       |" << endl;
    cout << "| 2. Tambah Studio ke Film                             |" << endl;
    cout << "| 3. Edit Film                                         |" << endl;
    cout << "| 4. Edit Studio                                       |" << endl;
    cout << "| 5. Hapus Film                                        |" << endl;
    cout << "| 6. Hapus Studio                                      |" << endl;
    cout << "========================================================" << endl;
}

void displayFilm(ListFilm L){
    adrFilm p = L.first;

    cout << "==========================================================================" << endl;
    cout << "|" << setw(5) << left << "ID" << "|" << setw(25) << left << "Judul" << "|"
         << setw(15) << left << "Genre" << "|" << setw(10) << left << "Durasi" << "|"
         << setw(12) << left << "Jml Studio" << "|" << endl;
    cout << "==========================================================================" << endl;
    while (p != nullptr){
        cout << "|" << setw(5) << left << p->info.idFilm << "|"
             << setw(25) << left << p->info.judul << "|"
             << setw(15) << left << p->info.genre << "|"
             << setw(10) << left << p->info.durasi << "|"
             << setw(12) << left << countStudioByFilm(p) << "|" << endl;
        p = p->next;
    }
    cout << "==========================================================================" << endl;
}

void displayStudioByFilm(ListFilm L){
    int id = bacaAngka("Masukkan ID Film: ");
    adrFilm p = searchFilm(L, id);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    cout << "Film: " << p->info.judul << endl;
    if (isEmptyStudio(p)){
        cout << "Film ini belum memiliki studio." << endl;
        return;
    }

    adrStudio q = p->firstStudio;
    cout << "==========================================================================" << endl;
    cout << "|" << setw(5) << left << "ID" << "|" << setw(20) << left << "Studio" << "|"
         << setw(10) << left << "Jam" << "|" << setw(12) << left << "Kapasitas" << "|"
         << setw(12) << left << "Harga" << "|" << endl;
    cout << "==========================================================================" << endl;
    while (q != nullptr){
        cout << "|" << setw(5) << left << q->info.idStudio << "|"
             << setw(20) << left << q->info.namaStudio << "|"
             << setw(10) << left << q->info.jamTayang << "|"
             << setw(12) << left << q->info.kapasitas << "|"
             << setw(12) << left << q->info.harga << "|" << endl;
        q = q->next;
    }
    cout << "==========================================================================" << endl;
}

int countStudioByFilm(adrFilm p){
    int n = 0;
    adrStudio q = p->firstStudio;
    while (q != nullptr){
        n++;
        q = q->next;
    }
    return n;
}

void statistik(ListFilm L){
    int n = 0;
    adrFilm p = L.first;
    while (p != nullptr){
        n++;
        p = p->next;
    }
    cout << "Jumlah film: " << n << endl;
    p = L.first;
    while (p != nullptr){
        cout << " - " << p->info.judul << ": " << countStudioByFilm(p) << " studio" << endl;
        p = p->next;
    }
}

//Pilihan
void pilih3(ListFilm &L){
    tampilan2();
    int pilih = bacaAngka("Pilih (1/2/3/4/5/6): ");

    if (pilih == 1){
        inputFilm(L);
    } else if (pilih >= 2 && pilih <= 6 && isEmptyFilm(L)){
        cout << "Film masih kosong." << endl;
    } else if (pilih == 2){
        inputStudio(L);
    } else if (pilih == 3){
        editFilm(L);
    } else if (pilih == 4){
        editStudio(L);
    } else if (pilih == 5){
        deleteFilm(L);
    } else if (pilih == 6){
        deleteStudio(L);
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

//Input User
int bacaAngka(string pesan){
    int x;
    cout << pesan;
    while (!(cin >> x)){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka. " << pesan;
    }
    return x;
}

void inputFilm(ListFilm &L){
    string judul, genre;
    int id = bacaAngka("ID Film: ");

    if (id <= 0){
        cout << "ID harus lebih dari 0." << endl;
        return;
    }
    if (searchFilm(L, id) != nullptr){
        cout << "ID film sudah digunakan." << endl;
        return;
    }
    cout << "Judul Film: ";
    cin >> ws;
    getline(cin, judul);
    cout << "Genre: ";
    getline(cin, genre);
    int durasi = bacaAngka("Durasi (menit): ");

    addFilm(L, createElemenFilm(id, judul, genre, durasi));
    cout << "Film berhasil ditambahkan." << endl;
}

void inputStudio(ListFilm &L){
    string nama, jam;
    int idFilm = bacaAngka("Masukkan ID Film: ");
    adrFilm p = searchFilm(L, idFilm);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    int idStudio = bacaAngka("ID Studio: ");
    if (idStudio <= 0){
        cout << "ID harus lebih dari 0." << endl;
        return;
    }
    if (cekIdStudio(L, idStudio)){
        cout << "ID studio sudah digunakan." << endl;
        return;
    }
    cout << "Nama Studio: ";
    cin >> ws;
    getline(cin, nama);
    cout << "Jam Tayang (contoh 19:30): ";
    cin >> jam;
    if (cekBentrok(L, nama, jam, 0)){
        cout << "Jadwal bentrok, studio dan jam tersebut sudah dipakai." << endl;
        return;
    }
    int kapasitas = bacaAngka("Kapasitas: ");
    int harga = bacaAngka("Harga Tiket: ");

    adrStudio q = createElemenStudio(idStudio, nama, jam, kapasitas, harga);
    addStudio(p, q);
    cout << "Studio berhasil ditambahkan." << endl;
}
