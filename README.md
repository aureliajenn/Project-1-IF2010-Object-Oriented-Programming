# Tugas Besar 1 IF2010 Pemrograman Berorientasi Objek

Permainan papan berbasis Monopoly yang dikembangkan dengan C++17 dan SFML

## Daftar Isi

- [Deskripsi Tugas](#deskripsi-tugas)
- [Fitur](#fitur)
- [Struktur Proyek](#struktur-proyek)
- [Cara Build Program](#cara-build-program)
- [Cara Menjalankan Program](#cara-menjalankan-program)
- [How to Play](#how-to-play)
- [Kontributor](#kontributor)

## Deskripsi Tugas

Nimonspoli merupakan permainan strategi berbasis giliran (turn-based) yang terinspirasi dari Monopoly. Pemain dapat membeli properti, membangun rumah/hotel, membayar sewa, berinteraksi dengan kartu aksi, mengikuti lelang, dan bersaing untuk menjadi pemain dengan kekayaan terbanyak. Permainan mendukung mode pemain manusia maupun komputer (COM) dengan strategi AI yang berbeda-beda.


## Fitur

- **Papan Konfigurasi Dinamis**: Ukuran papan dapat dikonfigurasi (20, 24, 28, ..., 60 tile per sisi)
- **Sistem Properti Lengkap**: Street, Railroad, dan Utility dengan sistem sewa dan hipotek
- **Pembangunan Rumah & Hotel**: Beli dan jual rumah/hotel di atas properti yang dimiliki
- **Sistem Kartu Aksi**: Chance Card, Community Chest, dan Skill Card (Teleport, Lasso, Shield, Discount, Demolition, Move)
- **Sistem Lelang**: Properti yang tidak dibeli langsung akan dilelang ke pemain lain
- **COM Player**: `SimpleCOMStrategy` dan `GreedyCOMStrategy`
- **Save & Load**: Simpan dan muat ulang state permainan dari file
- **Transaction Logger**: Mencatat setiap aksi dalam permainan untuk riwayat transaksi
- **Antarmuka Grafis (SFML)**: GUI interaktif dengan panel board, sidebar pemain, dan dialog


### Komponen Utama

| Komponen | Deskripsi |
|---|---|
| `core::Player` | Abstrak base class untuk pemain (HumanPlayer, COMPlayer) |
| `core::Tile` | Hierarki tile: PropertyTile (Street, Railroad, Utility), ActionTile (Go, Jail, Tax, Festival, Card) |
| `core::Property` | Representasi properti yang bisa dimiliki beserta logika sewa |
| `core::ActionCard` | Kartu aksi: Chance, Community Chest, Teleport, Shield, Lasso, Discount, Demolition, Move |
| `logic::Game` | Pengendali utama permainan: giliran, dadu, movement, state machine |
| `logic::Bank` | Pengelola keuangan: pembayaran, saldo bank |
| `logic::Board` | Representasi papan permainan |
| `logic::Auction` | Sistem lelang properti |
| `data::ConfigReader` | Pembaca konfigurasi papan dari file teks |
| `data::SaveLoadManager` | Simpan/muat state permainan (serialisasi/deserialisasi) |
| `data::TransactionLogger` | Pencatat log setiap aksi permainan |
| `ui::GameWindow` | Jendela utama SFML dan game loop |


## Struktur Proyek
```
.
├── README.md
├── CMakeLists.txt
├── assets/                         # Aset gambar/avatar
├── build/                          # Build artifact and executable
├── config/                         # File konfigurasi papan (per ukuran board)
│   ├── board_20/ ... board_60/
│   ├── misc.txt
│   ├── railroad.txt
│   ├── special.txt
│   ├── tax.txt
│   └── utility.txt
├── data/                           # File save/load permainan
├── docs/                           # Dokumentasi tambahan
├── include/
│   ├── core/                       # Domain entities
│   │   ├── card/                   # Semua tipe kartu aksi
│   │   ├── player/                 # Player, COMPlayer, AI Strategies
│   │   ├── GameContext.hpp
│   │   ├── GameException.hpp
│   │   ├── Property.hpp
│   │   └── Tiles.hpp
│   ├── data/                       # Data Access Layer
│   │   ├── ConfigReader.hpp
│   │   ├── SaveLoadManager.hpp
│   │   └── TransactionLogger.hpp
│   ├── logic/                      # Game logic
│   │   ├── Auction.hpp
│   │   ├── Bank.hpp
│   │   ├── Board.hpp
│   │   ├── Game.hpp
│   │   ├── GameLoader.hpp
│   │   └── InputMediator.hpp
│   └── ui/                         # GUI dengan SFML
│       ├── board/
│       ├── component/
│       ├── dialog/
│       ├── sidebar/
│       ├── AssetsManager.hpp
│       └── GameWindow.hpp
└── src/                            # Implementasi (.cpp)
    ├── core/
    ├── data/
    ├── logic/
    ├── ui/
    └── main.cpp
```


## Cara Build Program

### Prasyarat

Pastikan dependensi berikut telah terinstal:

| Dependensi | Versi Minimum |
|---|---|
| Compiler C++ (GCC / Clang / MSVC) | C++17 |
| CMake | 3.16+ |
| SFML | 2.5+ |

### Linux / WSL

1. Install dependensi:
   ```sh
   sudo apt install gcc cmake libsfml-dev
   # atau
   sudo apt install clang cmake libsfml-dev
   ```

2. Build menggunakan CMake:
   ```sh
   cmake -S . -B build
   cmake --build build
   ```

3. Jalankan executable:
   ```sh
   ./build/nimonspoli
   ```

### Windows (MSVC)

1. Install [CMake](https://cmake.org/download/) dan [SFML 2.5+](https://www.sfml-dev.org/download.php)

2. Konfigurasi dan build:
   ```powershell
   cmake -S . -B build
   cmake --build build --config Release
   ```

3. Jalankan:
   ```powershell
   .\build\Release\nimonspoli.exe
   ```

---

## Cara Menjalankan Program

### Mode Normal (GUI)
```sh
./build/nimonspoli
```

### Mode Debug (Preview Board CLI)
```sh
./build/nimonspoli --debug
```
Prompt akan meminta jumlah tile per sisi (antara 4–14), lalu membuka preview window.

### Mode Test Data Layer
```sh
./build/nimonspoli --test-data
```
Menjalankan serangkaian tes internal untuk `ConfigReader`, `TransactionLogger`, dan `SaveLoadManager`.


## How to Play

1. Buka aplikasi
2. Pilih jumlah pemain, nama, avatar (Copilot, Claude, Gemini, ChatGPT), dan mode (Human/COM).
3. Pilih ukuran papan sesuai preferensi.
4. Setiap giliran, klik **Roll Dice** untuk melempar dadu dan pindah ke tile tujuan.
5. Bergantung pada tile yang dituju:
   - **Properti kosong**: pilih beli atau lelang
   - **Properti milik lawan**: bayar sewa
   - **Tax tile**: bayar pajak (PPH/PBM)
   - **Kartu Chance/Community Chest**: ambil kartu dan ikuti instruksinya
   - **Festival tile**: aktifkan efek festival pada properti
   - **Go To Jail**: masuk penjara
6. Gunakan **Skill Card** yang dipegang untuk keuntungan strategis.
7. Pemain dengan kekayaan bersih tertinggi saat giliran habis atau pemain terakhir yang tidak bangkrut memenangkan permainan.


## Kontributor
| Nama | NIM |
|---|---|
| Samuelson Dharmawan Tanuraharja | 13524001 |
| Muhammad Iqbal Raihan | 13524011 |
| Aufa Rienaldifaza Ahmad | 13524027 |
| Aurelia Jennifer Gunawan | 13524089 |
| Muhammad Akmal | 13524099 |
