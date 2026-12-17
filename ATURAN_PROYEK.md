# Aturan Proyek — Tugas Besar Struktur Data, Topik 13: Reservasi Kamar Hotel

Referensi aturan proyek untuk seluruh anggota kelompok yang mengubah kode di repo ini.
Sumber aturan: *Buku Panduan Tugas Besar Struktur Data IF-49-REG10* (Bab II & IV).

## Ringkasan Proyek
- Bahasa: C++17, aplikasi **console**.
- Struktur data wajib: **Multi Linked List model MLL-02** (relasi M-N, list relasi terpisah) + **Binary Search Tree**.
- Parent = Tamu, Child = Kamar, Relasi = Reservasi, BST key = `tglCheckIn` (YYYYMMDD).
- Aturan key kembar BST: `key baru >= key node` → masuk **subtree kanan**.

## Struktur File
| File | Isi |
|---|---|
| `mll_hotel.h/.cpp` | ADT MLL-02: ListTamu (insertFirst), ListKamar (insertLast), ListReservasi (insertFirst) |
| `bst_reservasi.h/.cpp` | ADT BST JadwalReservasi (insert, search, delete 3 kasus, traversal, statistik) |
| `hotel_service.h/.cpp` | Logika bisnis: tanggal, buatReservasi + upgrade, rentang check-in, check-out + diskon, laporan |
| `main.cpp` | Menu console interaktif + `initDummyData` |
| `tests/` | `run_e2e.ps1` / `run_e2e.sh` (kompilasi + cek aturan + audit + 8 skenario E2E), `audit_kode.py` |
| `demo/` | `DEMO.md` (langkah demo), `demo_input.txt` (replay), `demo_output.txt` |
| `docs/` | Laporan PDF, presentasi PPTX, `src/` generator laporan & tangkapan terminal |

Setiap perubahan perilaku program **wajib** diikuti pembaruan `tests/e2e/*.expect` yang relevan, lalu
`tests/run_e2e.ps1` harus kembali `0 gagal`. Jika output yang tampil di laporan berubah, jalankan ulang
`docs/src/capture_demo.py` dan `docs/src/build_laporan.py`.

## Aturan Environment (WAJIB)
1. **Dilarang** menjalankan perintah yang butuh admin/root: `sudo`, `su`, `runas`, instalasi ke
   `C:\Program Files`, `/usr/local`, atau menulis registry `HKLM`.
2. Cek dulu compiler (`g++`/`clang++`) di `PATH` atau direktori user (Scoop, MSYS2 user, MinGW portable, WSL).
3. Jika perlu instal, lakukan **hanya di level user**:
   - Windows: Scoop (`%USERPROFILE%\scoop`) → `scoop install gcc`, atau `winget install --scope user`,
     atau arsip portable MinGW/LLVM ke `%USERPROFILE%\.local\bin` + PATH user (`HKCU`).
   - Linux/WSL: ekstrak binary ke `~/.local/bin`, lalu `export PATH="$HOME/.local/bin:$PATH"`.
4. Compiler yang dipakai di mesin pengembang: **GCC 15.2.0 via Scoop** (user-level).

## Aturan Kompilasi
```
g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app
```
Target: **0 error, 0 warning**.

## Aturan Ketat Struktur Data (WAJIB 100%)
1. **Library yang diizinkan hanya**: `<iostream>`, `<string>`, `<iomanip>`, `<cstdlib>`, `<ctime>`.
   **Dilarang**: `<vector>`, `<list>`, `<map>`, `<set>`, `<queue>`, `<stack>`, `<algorithm>`, `<array>`,
   `<limits>`, dan seluruh container/algoritma STL lainnya (termasuk `sort`).
2. **Dilarang `break` dan `return` di dalam perulangan** (`for`, `while`, `do-while`).
   - Hentikan loop dengan **flag boolean** (`bool found = false;`, `bool stop = false;`).
   - Menu di dalam loop memakai **`if / else if`**, **bukan `switch-case`**.
   - `return` hanya boleh di akhir fungsi (di luar loop).
3. **Dilarang variabel global.** Semua struktur (`ListTamu`, `ListKamar`, `ListReservasi`, `BinTree`)
   dideklarasikan lokal di `main()` dan dikirim lewat parameter. (Definisi tipe/`struct`/`enum` boleh.)
4. **Setiap** deklarasi & definisi fungsi/prosedur di `.h` dan `.cpp` **wajib** diawali komentar
   `I.S.` (Initial State) dan `F.S.` (Final State).
5. ADT dasar list tidak dimodifikasi: gunakan primitif standar (create, alokasi, dealokasi,
   insertFirst/insertLast, deleteFirst/deleteAfter, find).
6. Setiap fungsionalitas khusus berada di subprogram tersendiri (di `hotel_service`).

## Checklist Audit Sebelum Commit
- [ ] Kompilasi bersih (0 error, 0 warning) dengan flag di atas.
- [ ] Tidak ada `break`/`return` di dalam blok loop; tidak ada `switch`.
- [ ] Tidak ada `#include` terlarang dan tidak ada variabel global.
- [ ] Semua fungsi punya komentar `I.S.` dan `F.S.`.
- [ ] Uji otomatis (`tests/`) berjalan dan hasilnya sesuai.
