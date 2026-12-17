# Sistem Reservasi Kamar Hotel — Tugas Besar Struktur Data

**Topik 13: Reservasi Kamar Hotel** · Kelas **IF-49-REG10** · Program Studi S1 Informatika, Telkom University
Implementasi **Multi Linked List model MLL-02** dan **Binary Search Tree** dalam C++ (aplikasi console).

---

## 1. Deskripsi Studi Kasus

Hotel mencatat reservasi kamar oleh tamu. Satu tamu dapat memesan banyak kamar atau menginap berkali-kali,
dan satu kamar dapat dipesan banyak tamu pada waktu yang berbeda. Hubungannya **many-to-many (M-N)**,
dan setiap pemesanan punya data transaksinya sendiri (tanggal check-in, check-out, dan status). Karena itu
dipakai **MLL-02**: list parent, list child, dan list relasi disimpan **terpisah**.

Jadwal reservasi juga disusun dalam **BST** dengan key **tanggal check-in (YYYYMMDD)**. BST dipakai untuk
penelusuran rentang tanggal, mencari check-in paling awal atau akhir, dan menampilkan jadwal terurut.

| Komponen | Isi |
|---|---|
| **Parent** | Tamu (`idTamu`, `nama`, `kewarganegaraan`, `statusMember`) |
| **Child** | Kamar (`nomorKamar`, `tipe`, `hargaPerMalam`, `lantai`) |
| **Relasi** | Reservasi (`kodeReservasi`, `tglCheckIn`, `tglCheckOut`, `status`) + pointer ke Tamu & Kamar |
| **BST** | Jadwal reservasi, key = `tglCheckIn` (format `YYYYMMDD`) |

---

## 2. Struktur Folder

```
.
├── mll_hotel.h / .cpp        # ADT MLL-02 (Tamu, Kamar, Reservasi)
├── bst_reservasi.h / .cpp    # ADT BST JadwalReservasi
├── hotel_service.h / .cpp    # Logika bisnis: fungsionalitas khusus & saran
├── main.cpp                  # Menu console interaktif + initDummyData
├── tests/
│   ├── run_e2e.ps1 / run_e2e.sh      # runner test end-to-end (Windows / Linux-WSL-Git Bash)
│   ├── audit_kode.py                 # audit aturan: I.S./F.S., break/return di loop, include, global
│   └── e2e/NN_*.in + NN_*.expect     # 8 skenario: input stdin + output yang diharapkan
├── demo/
│   ├── DEMO.md                       # langkah-langkah demo + antisipasi pertanyaan
│   ├── demo_input.txt                # replay demo otomatis
│   └── demo_output.txt               # output acuan demo
├── docs/
│   ├── Laporan_Tubes_Topik13_Reservasi_Hotel.pdf   # laporan lengkap (Tahap 1 + Tahap 2)
│   ├── Presentasi_Topik13_Reservasi_Hotel.pptx     # slide presentasi + speaker notes
│   ├── assets/                       # tangkapan terminal asli per fitur (PNG) + manifest
│   └── src/
│       ├── kelompok.json             # ISI: nama kelompok, NIM, nama, dosen, asisten, repo
│       ├── capture_demo.py           # rekam sesi terminal asli -> PNG + jalankan test E2E
│       └── build_laporan.py          # susun PDF laporan
├── ATURAN_PROYEK.md          # ringkasan aturan proyek
└── README.md
```

---

## 3. Struktur Data

### 3.1 Multi Linked List — Model MLL-02 (Relasi M-N, List Relasi Terpisah)

```
 ListTamu (Parent, insertFirst)
   first ─► [T005] ─► [T004] ─► [T003] ─► [T002] ─► [T001] ─► nil
               ▲         ▲        ▲  ▲       ▲         ▲  ▲
               │pTamu    │        │  │       │         │  │
 ListReservasi (Relasi, insertFirst — berdiri sendiri)
   first ─► [RSV006] ─► [RSV005] ─► [RSV004] ─► [RSV003] ─► [RSV002] ─► [RSV001] ─► nil
               │pKamar     │           │           │           │           │
               ▼           ▼           ▼           ▼           ▼           ▼
 ListKamar (Child, insertLast)
   first ─► [101] ─► [102] ─► [201] ─► [202] ─► [301] ─► [302] ─► nil
```

Setiap elemen relasi menyimpan **data transaksi** serta pointer `pTamu` dan `pKamar`. List parent dan child
**tidak dimodifikasi**: keduanya tetap singly linked list standar. Penghapusan memakai primitif
`deleteFirst` / `deleteAfter`.

| List | Tipe | Metode Insert |
|---|---|---|
| `ListTamu` | Singly Linked List | **`insertFirstTamu`** |
| `ListKamar` | Singly Linked List | **`insertLastKamar`** |
| `ListReservasi` | Singly Linked List (terpisah) | **`insertFirstReservasi`** |

→ Dua list memakai *insert first* dan satu list memakai *insert last*, sesuai ketentuan bahwa cara insert
harus berbeda antar-list.

**Tipe bentukan (ringkas):**

```cpp
struct InfotypeTamu      { string idTamu, nama, kewarganegaraan; bool statusMember; };
struct InfotypeKamar     { string nomorKamar, tipe; int hargaPerMalam, lantai; };
struct InfotypeReservasi { string kodeReservasi; int tglCheckIn, tglCheckOut; string status; };
struct ElmReservasi      { InfotypeReservasi info; adrTamu pTamu; adrKamar pKamar; adrReservasi next; };
```

### 3.2 Binary Search Tree — `JadwalReservasi`

```cpp
struct InfotypeBST { int tglCheckIn; string kodeReservasi, idTamu, nomorKamar; int tglCheckOut; };
struct NodeBST     { InfotypeBST info; adrNode left, right; };
typedef adrNode BinTree;
```

- **Key:** `tglCheckIn` (int `YYYYMMDD`). Format ini menjaga urutan kronologis sehingga cukup dibandingkan sebagai bilangan bulat.
- **Aturan key kembar:** jika `key baru >= key node`, node baru ditempatkan di **subtree kanan**.
  Invarian pohon: `kiri < node <= kanan`.
- **Identitas unik node:** pasangan `(tglCheckIn, kodeReservasi)`. `searchBSTKode` dan `deleteNodeBST`
  memakai pasangan ini. Jika key sama tetapi kode berbeda, pencarian dilanjutkan ke kanan karena kembarannya
  pasti ada di sana.
- **Penghapusan 3 kasus:** (1) daun langsung dihapus, (2) node dengan satu anak digantikan anaknya,
  (3) node dengan dua anak disalin dari **inorder successor** (minimum subtree kanan), lalu successor dihapus.
  Invarian tetap terjaga karena successor ≥ node lama > seluruh subtree kiri.

Bentuk BST dari data awal (diputar 90°, subtree kanan di atas). Key kembar `20261201` berada di kanan:

```
                              20261210 (RSV004)
                    20261203 (RSV002)
                              20261201 (RSV005)   ◄─ key kembar → subtree kanan
          20261201 (RSV001)                       ◄─ root
                    20261128 (RSV003)
                              20261120 (RSV006)
```

---

## 4. Daftar Fitur

### 4.1 Fungsionalitas Umum MLL (wajib)
| Kebutuhan | Subprogram |
|---|---|
| Create & alokasi | `createListTamu/Kamar/Reservasi`, `alokasiTamu/Kamar/Reservasi`, `dealokasi*` |
| Tambah parent/child/relasi | `insertFirstTamu`, `insertLastKamar`, `insertFirstReservasi` |
| Hapus parent + relasi | `deleteTamu` (dan `hapusTamuLengkap` yang juga menghapus node BST) |
| Hapus child + relasi | `deleteKamar` (dan `hapusKamarLengkap`) |
| Hapus relasi tertentu | `deleteReservasi` (dan `batalkanReservasi`) |
| Cari parent / child / relasi | `findTamu`, `findKamar`, `findReservasi` |
| Cek dua elemen berelasi | `isBerelasi` |
| Tampil parent + child-nya | `showAllTamuWithKamar` |
| Tampil child + parent-nya | `showAllKamarWithTamu` |
| Hitung child per parent / parent per child | `countKamarByTamu`, `countTamuByKamar` (jumlah unik) + `countReservasiBy*` |

### 4.2 Fungsionalitas Umum BST (wajib)
`createTree`, `alokasiNodeBST`, `insertBST`, `searchBST` (by tanggal), `searchBSTKode` (tanggal + kode),
`deleteNodeBST` (3 kasus), `inOrder`, `preOrder`, `postOrder`, `findMinBST`, `findMaxBST`, `heightBST`,
`countNodesBST`.

### 4.3 Fungsionalitas Khusus (wajib) — `hotel_service`
1. **`buatReservasi`**: memvalidasi tamu, kamar, tanggal, dan kode; mengecek bentrok rentang `[checkIn, checkOut)`
   terhadap seluruh reservasi aktif kamar tersebut (`status != "Checked-Out"`); jika valid, data dimasukkan ke MLL (insertFirst) **dan** BST.
2. **`tampilkanCheckInRentang`**: penelusuran BST *pruned in-order* untuk check-in dalam `[tglAwal, tglAkhir]`,
   lengkap dengan data tamu, kamar, dan status (diambil dari MLL).
3. **`prosesCheckOut`**: menghitung lama malam (`hitungSelisihHari`, memperhitungkan jumlah hari per bulan
   dan tahun kabisat) × harga per malam, lalu mengubah status menjadi `Checked-Out` dan mencetak struk.
4. **`laporanStatistikHotel`**: tipe kamar paling sering dipesan dan tamu dengan total malam terbanyak.

### 4.4 Fungsionalitas Saran (semua diimplementasikan)
| Saran | Implementasi |
|---|---|
| **Upgrade kamar otomatis** | `sarankanKamarAlternatif`: bila kamar bentrok, sistem menampilkan kamar kosong bertipe **sama** atau **satu tingkat di atasnya** (Standard → Deluxe → Suite) dan menawarkan saran terbaik untuk langsung dipesan. |
| **Diskon member 15%** | Di `prosesCheckOut`, tamu dengan `statusMember == true` otomatis mendapat potongan 15% pada struk. |
| **Okupansi per lantai** | `laporanOkupansiPerLantai`: persentase kamar dengan reservasi aktif per lantai (terurut naik), grafik batang ASCII, dan okupansi total hotel. |

### 4.5 Fitur Eksplorasi Tambahan
- Proses **Check-In** (`Booked → Checked-In`).
- **Ubah jadwal reservasi (reschedule)** — `ubahJadwalReservasi`: cek bentrok (mengabaikan reservasi itu
  sendiri), lalu node BST lama dihapus dan **disisipkan ulang dengan key baru**. Tamu yang sudah
  Checked-In hanya boleh mengubah tanggal check-out.
- **Ubah data tamu** (nama, kewarganegaraan, status member) dan **ubah data kamar** (tipe, harga, lantai).
- **Pembebasan memori** seluruh MLL & BST saat program keluar (`hapusSemuaData`).
- Visualisasi **bentuk pohon BST** dan keterangan **kasus hapus** (Daun / Satu Anak / Dua Anak) saat menghapus node.
- **Kode reservasi otomatis** (`RSVnnn`, tidak memakai ulang kode yang sudah dibatalkan).
- **Sinkronisasi MLL ↔ BST**: menghapus tamu atau kamar juga menghapus seluruh node BST reservasinya.
- **Validasi input** yang tahan salah ketik (angka, tanggal kalender valid) dan tahan EOF (aman untuk input piping).
- Tampilan tabel rapi dengan `<iomanip>` dan format Rupiah (`Rp1.250.000`).

---

## 5. Cara Kompilasi & Menjalankan

### 5.1 Perintah kompilasi
```bash
g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app
```
Hasil yang diharapkan: **0 error, 0 warning** (sudah diverifikasi dengan GCC 15.2.0).

### 5.2 Menjalankan
```powershell
# Windows (PowerShell / CMD)
.\hotel_app.exe
```
```bash
# Linux / WSL / macOS
./hotel_app
```

### 5.3 Test end-to-end otomatis
```powershell
# Windows
powershell -ExecutionPolicy Bypass -File tests\run_e2e.ps1
```
```bash
# Linux / WSL / Git Bash
bash tests/run_e2e.sh
```
Runner menjalankan 4 tahap dan keluar dengan kode ≠ 0 bila ada yang gagal:

1. **Kompilasi** `-Wall -Wextra -std=c++17` (gagal bila ada satu warning saja).
2. **Cek statis**: include terlarang, `switch`, `break`, `goto`.
3. **Audit** `tests/audit_kode.py`: I.S./F.S. pada setiap fungsi, `return`/`break` di dalam loop,
   variabel global (dilewati jika Python tidak ada).
4. **8 skenario E2E**: setiap `tests/e2e/NN_*.in` dikirim ke stdin program, lalu setiap baris
   `NN_*.expect` harus muncul **berurutan** di output (baris `!teks` = teks tidak boleh muncul lagi).

| Skenario | Yang diuji |
|---|---|
| 01 BST traversal & statistik | in/pre/post-order, min/max/tinggi/jumlah node, cari key kembar, rentang (termasuk input terbalik & kosong) |
| 02 Reservasi bentrok & upgrade | saran upgrade diterima, saran tipe sama ditolak, tanpa alternatif, batas interval `[in,out)`, validasi tamu/kamar/tanggal |
| 03 Check-in/out & diskon | diskon member 15%, non-member, tahun kabisat, check-out ganda, aturan status check-in |
| 04 Hapus BST 3 kasus | dua anak (root → successor kembar), satu anak, daun; relasi MLL ikut hilang |
| 05 CRUD MLL | insertFirst/insertLast terbukti dari urutan, cari, hitung, cek relasi, ubah tamu/kamar, hapus child & parent + relasi + node BST |
| 06 Reschedule | node BST berpindah posisi, bentrok, aturan Checked-In, penolakan Checked-Out |
| 07 Laporan | tipe terlaris, tamu malam terbanyak (lintas bulan), okupansi sebelum & sesudah check-out |
| 08 Validasi & EOF | input non-angka, pilihan salah, 30 Feb / bulan 13 / 29 Feb 1900, lintas tahun, EOF di tengah menu |

Output setiap skenario disimpan di `tests/output/` untuk diperiksa. Panduan demo ada di
[`demo/DEMO.md`](demo/DEMO.md).

### 5.4 Membuat ulang laporan PDF (setelah mengisi data kelompok)
1. Isi `docs/src/kelompok.json` (nama kelompok, NIM, nama anggota, dosen, asisten, tautan repo).
2. Jalankan:
```bash
pip install --user reportlab pillow
g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app
python docs/src/capture_demo.py     # rekam ulang tangkapan terminal & hasil test E2E
python docs/src/build_laporan.py    # -> docs/Laporan_Tubes_Topik13_Reservasi_Hotel.pdf
```
Nama anggota di slide presentasi cukup diedit langsung di PowerPoint (slide 1).

### 5.5 Instalasi compiler di level user (TANPA admin)

> Semua langkah di bawah **tidak** memerlukan hak administrator, UAC, `sudo`, atau penulisan ke `HKLM`.

**Windows — Scoop (cara yang dipakai saat pengembangan):**
```powershell
# 1) Izinkan skrip untuk user saat ini saja (HKCU, tanpa admin)
Set-ExecutionPolicy -Scope CurrentUser RemoteSigned

# 2) Pasang Scoop ke %USERPROFILE%\scoop
Invoke-RestMethod -Uri https://get.scoop.sh -OutFile "$env:TEMP\install-scoop.ps1"
& "$env:TEMP\install-scoop.ps1" -ScoopDir "$env:USERPROFILE\scoop"

# 3) Pasang GCC (MinGW, ~60 MB) ke folder user
scoop install gcc

# 4) Buka terminal BARU agar PATH user terbarui, lalu cek
g++ --version
```
Jika terminal belum mengenali `g++`, tambahkan sementara ke PATH sesi:
```powershell
$env:PATH = "$env:USERPROFILE\scoop\apps\gcc\current\bin;$env:PATH"
```

**Windows — alternatif:**
- `winget install --scope user BrechtSanders.WinLibs.POSIX.UCRT` (paket portable WinLibs).
- Unduh arsip portable **WinLibs/MinGW-w64** atau **LLVM-MinGW**, ekstrak ke `%USERPROFILE%\.local\mingw64`,
  lalu tambahkan folder `bin`-nya ke PATH **user** (Settings → *Edit environment variables for your account*).

**Linux / WSL (tanpa sudo):**
```bash
# jika g++ belum ada dan tidak punya sudo, contohnya dengan micromamba (user-space):
mkdir -p ~/.local/bin
curl -Ls https://micro.mamba.pm/api/micromamba/linux-64/latest | tar -xvj -C ~/.local bin/micromamba
~/.local/bin/micromamba create -y -p ~/.local/gcc -c conda-forge gxx
export PATH="$HOME/.local/gcc/bin:$HOME/.local/bin:$PATH"   # tambahkan ke ~/.bashrc
g++ --version
```

---

## 6. Data Simulasi Awal (`initDummyData`)

| Tamu | Nama | Negara | Member |
|---|---|---|---|
| T001 | Andi Pratama | Indonesia | Ya |
| T002 | Sarah Johnson | Australia | Tidak |
| T003 | Budi Santoso | Indonesia | Ya |
| T004 | Kenji Tanaka | Jepang | Tidak |
| T005 | Maria Garcia | Spanyol | Ya |

| Kamar | Tipe | Harga/Malam | Lantai |
|---|---|---|---|
| 101, 102 | Standard | Rp350.000 | 1 |
| 201 / 202 | Deluxe | Rp600.000 / Rp650.000 | 2 |
| 301 / 302 | Suite | Rp1.200.000 / Rp1.350.000 | 3 |

| Kode | Tamu | Kamar | Check-In | Check-Out | Status |
|---|---|---|---|---|---|
| RSV001 | T001 | 101 | 01-12-2026 | 04-12-2026 | Booked |
| RSV002 | T002 | 201 | 03-12-2026 | 06-12-2026 | Checked-In |
| RSV003 | T003 | 301 | 28-11-2026 | 02-12-2026 | Checked-In |
| RSV004 | T001 | 202 | 10-12-2026 | 12-12-2026 | Booked |
| RSV005 | T004 | 102 | 01-12-2026 | 03-12-2026 | Booked |
| RSV006 | T003 | 101 | 20-11-2026 | 23-11-2026 | Checked-Out |

**Coba demo upgrade:** Menu 3 → 1, tamu `T002`, kamar `101`, tanggal `20261202`–`20261205`.
Kamar 101 bentrok dengan RSV001, dan semua Standard serta Deluxe 201 juga terisi, sehingga sistem menyarankan
**upgrade ke Deluxe 202**.

---

## 7. Kepatuhan Batasan Teknis

| Aturan | Status |
|---|---|
| Kompilasi `-Wall -Wextra -std=c++17` tanpa warning | Terpenuhi (0 error, 0 warning) |
| Library hanya `<iostream>`, `<string>`, `<iomanip>` (tanpa STL container/algoritma) | Terpenuhi |
| Tidak ada `break` / `return` di dalam perulangan (memakai flag boolean) | Terpenuhi (diaudit otomatis) |
| Tidak ada `switch-case`; menu memakai `if / else if` | Terpenuhi |
| Tidak ada variabel global; semua struktur dikirim lewat parameter | Terpenuhi |
| Setiap fungsi/prosedur di `.h` & `.cpp` memiliki komentar **I.S.** dan **F.S.** | Terpenuhi (223 deklarasi/definisi) |
| ADT dasar list tidak dimodifikasi (primitif standar) | Terpenuhi |
| Fungsionalitas khusus dalam subprogram terpisah (≥ 4) | Terpenuhi |

---

## 8. Anggota Kelompok

| No | NIM | Nama | Peran |
|---|---|---|---|
| 1 | _isi NIM_ | _isi nama_ | _contoh: ADT MLL-02_ |
| 2 | _isi NIM_ | _isi nama_ | _contoh: ADT BST_ |
| 3 | _isi NIM_ | _isi nama_ | _contoh: Service & Menu_ |

**Nama Kelompok:** _isi nama kelompok_ · **Repository:** _isi tautan GitHub (public)_
