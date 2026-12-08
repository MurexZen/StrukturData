# Cinema Scheduling

Tugas Besar Struktur Data: aplikasi konsol (C++) untuk mengelola data film dan jadwal tayangnya di studio bioskop.

## Deskripsi

Program ini menyimpan data film beserta studio dan jam tayangnya menggunakan struktur data **Multi Linked List** (relasi *one-to-many*):

- **Parent**: daftar film
- **Child**: daftar studio (beserta jam tayang) milik masing-masing film

Kedua list berbentuk **Doubly Linked List** (punya pointer `next` dan `prev`).

## Struktur Data

```
ListFilm
  first, last
     |
     v
 [Film 1] <-> [Film 2] <-> [Film 3] ...
     |            |
     v            v
 [Studio A]   [Studio C]
     <->          <->
 [Studio B]   [Studio D]
```

| Struct | Isi |
| --- | --- |
| `Film` | `idFilm`, `judul`, `genre`, `durasi` |
| `Studio` | `idStudio`, `namaStudio`, `jamTayang`, `kapasitas`, `harga` |
| `elemenFilm` | `info` (Film), `next`, `prev`, `firstStudio` (penghubung ke list child) |
| `elemenStudio` | `info` (Studio), `next`, `prev` |
| `ListFilm` | `first`, `last` |

## Fitur

Menu utama pada `main.cpp`:

| Pilihan | Fitur |
| --- | --- |
| 1 | Menampilkan seluruh data film |
| 2 | Menampilkan studio dan jadwal tayang berdasarkan film |
| 3 | Mengelola data (menu `pilih3`: input, edit, dan hapus data film/studio) |
| 4 | Mencari film berdasarkan judul |
| 5 | Menampilkan statistik |
| 6 | Keluar dari program |

Fitur tambahan yang tersedia di `cinema.h`:

- Pengecekan **ID studio** agar tidak duplikat (`cekIdStudio`)
- Pengecekan **jadwal bentrok** berdasarkan nama studio dan jam tayang (`cekBentrok`)
- Menghitung jumlah studio per film (`countStudioByFilm`)
- Validasi input angka (`bacaAngka`)

## Daftar Fungsi

**List dan pembuatan elemen**

- `createListFilm`, `isEmptyFilm`, `isEmptyStudio`
- `createElemenFilm`, `createElemenStudio`

**Tambah**

- `addFilm`, `addStudio`

**Cari**

- `searchFilm`, `searchStudio`, `searchFilmByJudul`
- `cekIdStudio`, `cekBentrok`

**Ubah**

- `editFilm`, `editStudio`

**Hapus**

- `deleteFilm`, `deleteStudio`

**Tampilan**

- `tampilan`, `tampilan2`, `displayFilm`, `displayStudioByFilm`
- `statistik`, `countStudioByFilm`

**Input pengguna**

- `bacaAngka`, `inputFilm`, `inputStudio`, `pilih3`

## Struktur Folder

```
.
├── main.cpp                 # Program utama dan menu
├── cinema.h                 # Deklarasi struct dan prototipe fungsi
├── cinema.cpp               # Implementasi fungsi
├── TubesAjahSendiri.cbp     # File project Code::Blocks
└── TubesAjahSendiri.layout  # Layout editor Code::Blocks
```

## Cara Menjalankan

**Dengan Code::Blocks**

1. Buka file `TubesAjahSendiri.cbp`.
2. Klik **Build and Run** (F9).

**Dengan g++ (command line)**

```
g++ main.cpp cinema.cpp -o cinema
./cinema          # Windows: cinema.exe
```

## Teknologi

- Bahasa C++
- IDE Code::Blocks
- Struktur data: Multi Linked List (Doubly Linked List)

## Penulis

MurexZen
