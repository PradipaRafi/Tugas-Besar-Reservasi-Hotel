# Panduan Demo — Sistem Reservasi Kamar Hotel (Topik 13)

Durasi target: **± 12 menit demo** (setelah ± 8 menit presentasi slide) + sesi tanya jawab.
Semua input di bawah sama persis dengan [`demo_input.txt`](demo_input.txt). Hasil lengkap yang
diharapkan ada di [`demo_output.txt`](demo_output.txt), jadi bisa dicocokkan saat latihan.

> **Pembagian pembicara (saran):**
> Anggota 1 → Langkah 0–2 (persiapan & MLL) · Anggota 2 → Langkah 3–4 & 7–8 (BST) ·
> Anggota 3 → Langkah 5–6 & 9–11 (fungsionalitas khusus & laporan)

---

## Langkah 0 — Persiapan (sebelum dosen/asisten datang)

```powershell
cd <folder-proyek>
powershell -ExecutionPolicy Bypass -File tests\run_e2e.ps1     # Windows
# bash tests/run_e2e.sh                                       # Linux / WSL / Git Bash
```
Pastikan hasil akhirnya **`HASIL: 11 lulus, 0 gagal`**. Runner ini sekaligus mengompilasi ulang
`hotel_app` dengan `-Wall -Wextra -std=c++17`.

Tips tampilan: perbesar font terminal (Ctrl + scroll) dan maksimalkan jendela agar tabel 90 kolom
tidak terpotong.

**Yang diucapkan (± 30 detik):** "Sebelum demo, kami jalankan test end-to-end otomatis: kompilasi
tanpa warning, cek aturan (tanpa break/return di loop, tanpa STL, semua fungsi ber-I.S./F.S.), lalu
8 skenario yang menguji seluruh menu. Semuanya lulus."

---

## Langkah 1 — Jalankan program

```powershell
.\hotel_app.exe        # Windows
./hotel_app            # Linux / WSL
```
Tunjukkan banner: **"Data awal: 5 tamu, 6 kamar, 6 reservasi telah dimuat."**
Data awal ini diisi `initDummyData`: tamu dengan `insertFirst`, kamar dengan `insertLast`,
reservasi dengan `insertFirst` ke MLL sekaligus `insertBST`.

---

## Langkah 2 — MLL-02: parent ↔ child melalui list relasi

| Input | Tujuan |
|---|---|
| `1` → `4` → `0` | Tampilkan **semua tamu beserta kamarnya** (`showAllTamuWithKamar`) |
| `2` → `4` → `0` | Tampilkan **semua kamar beserta tamunya** (`showAllKamarWithTamu`) |

**Tunjukkan:**
- Urutan tamu **T005 → T001** membuktikan `insertFirst` pada list parent.
- Urutan kamar **101 → 302** membuktikan `insertLast` pada list child.
- T003 (Budi) memesan 2 kamar berbeda dan kamar 101 dipesan 2 tamu berbeda → relasi **M-N**.
- Data transaksi (tanggal & status) disimpan di **elemen relasi**, bukan di tamu ataupun kamar.

---

## Langkah 3 — BST: statistik & aturan key kembar

| Input | Tujuan |
|---|---|
| `4` → `5` | Statistik BST + bentuk pohon |

**Output yang diharapkan:**
```
  Check-in paling awal (Min) : 20-11-2026 (RSV006)
  Check-in paling akhir (Max): 10-12-2026 (RSV004)
  Tinggi pohon (level)       : 3
  Jumlah node                : 6
                                                            20261210 (RSV004)
                                        20261203 (RSV002)
                                                            20261201 (RSV005)   <-- key kembar
                    20261201 (RSV001)                                           <-- root
                                        20261128 (RSV003)
                                                            20261120 (RSV006)
```
**Ucapkan:** "RSV001 dan RSV005 sama-sama check-in 1 Desember. Aturan kami: key **≥** node masuk
ke **subtree kanan**, sehingga RSV005 berada di kanan root (paling kiri dari subtree kanannya)."

---

## Langkah 4 — Penelusuran rentang check-in (Fungsionalitas Khusus 2)

| Input | Tujuan |
|---|---|
| `4` → `20261201` → `20261205` → `0` | Tamu yang check-in 1–5 Desember 2026 |

**Hasil:** RSV001, RSV005, RSV002 → `Total: 3 reservasi.`
**Ucapkan:** "Penelusuran ini *pruned in-order*: subtree kiri dilewati bila key node ≤ tglAwal dan
subtree kanan dilewati bila key node > tglAkhir. Hasilnya otomatis terurut tanggal."

---

## Langkah 5 — Reservasi bentrok + saran upgrade (Fungsionalitas Khusus 1 + Saran 1)

| Input | Keterangan |
|---|---|
| `3` → `1` | Menu Transaksi → Buat Reservasi |
| `T002` | Sarah Johnson (non-member) |
| `101` | Kamar Standard |
| `20261202` → `20261205` | Bentrok dengan RSV001 (01–04 Des) |
| `y` | Terima saran upgrade |

**Output kunci:**
```
  [!] BENTROK: kamar 101 (Standard) sudah dipesan pada rentang 02-12-2026 s.d. 05-12-2026:
    - RSV001 oleh Andi Pratama (01-12-2026 s.d. 04-12-2026, Booked)
  202     Deluxe    2       Rp650.000       UPGRADE
  [OK] Reservasi RSV007 berhasil dibuat: Sarah Johnson -> kamar 202 (Deluxe), 3 malam, ...
```
**Ucapkan:** "Kamar 102 (Standard) juga terisi, begitu pula Deluxe 201, jadi sistem menawarkan
**upgrade satu tingkat** ke Deluxe 202 yang kosong. Pengecekan bentrok memakai interval setengah
terbuka `[in, out)`, sehingga check-in pada hari check-out tamu sebelumnya tetap boleh."

---

## Langkah 6 — Check-out & diskon member (Fungsionalitas Khusus 3 + Saran 2)

| Input | Keterangan |
|---|---|
| `3` → `RSV001` | Andi (member), 3 malam × Rp350.000 |
| `3` → `RSV002` | Sarah (non-member), pembanding |

**Output kunci:**
```
 Subtotal         :      Rp1.050.000
 Diskon Member 15%:       -Rp157.500
 TOTAL BAYAR      :        Rp892.500
 Status: Booked -> Checked-Out
```
**Ucapkan:** "Lama menginap dihitung `hitungSelisihHari` yang memperhitungkan jumlah hari tiap bulan
dan tahun kabisat; ini diuji otomatis untuk 28-02-2028 → 01-03-2028 = 2 malam."

---

## Langkah 7 — Ubah jadwal: node BST berpindah posisi

| Input | Keterangan |
|---|---|
| `6` → `RSV004` → `20261215` → `20261218` | Reschedule 10 Des → 15 Des |

**Output:** `Node BST lama 20261210 dihapus (kasus: Daun)` → `Node BST baru 20261215 disisipkan ulang`.
**Ucapkan:** "Karena key BST berubah, node tidak cukup diedit. Node dihapus lalu disisipkan ulang
agar sifat BST tetap terjaga."

---

## Langkah 8 — Hapus node BST dua anak

| Input | Keterangan |
|---|---|
| `4` → `RSV001` → `0` | Batalkan RSV001 yang menjadi **root** |
| `4` → `5` → `0` | Lihat bentuk pohon baru |

**Output:** `Node BST 20261201 (RSV001) kasus hapus: Dua Anak`, lalu root baru adalah
**20261201 (RSV005)**, yaitu *inorder successor* (minimum subtree kanan) yang kebetulan kembarannya.
Kasus satu anak & daun diuji di `tests/e2e/04_hapus_bst_tiga_kasus`.

---

## Langkah 9 — Hapus parent beserta relasinya

| Input | Keterangan |
|---|---|
| `1` → `2` → `T003` | Hapus Budi Santoso |
| `4` → `0` | Tampilkan tamu & kamar lagi |

**Output:** `Tamu Budi Santoso (T003) dihapus beserta 2 relasi reservasi dan 2 node BST.`
**Ucapkan:** "Relasi dihapus dulu agar tidak ada pointer `pTamu` yang menggantung; node BST-nya juga
ikut dihapus supaya MLL dan BST tetap sinkron."

---

## Langkah 10 — Cek relasi

| Input | Hasil |
|---|---|
| `2` → `6` → `T001` → `202` → `0` | `[OK] YA - Andi Pratama BERELASI dengan kamar 202.` |

---

## Langkah 11 — Laporan statistik (Fungsionalitas Khusus 4 + Saran 3)

| Input | Hasil |
|---|---|
| `5` → `4` → `0` | Tipe terlaris **Deluxe (3)**, tamu terbanyak **Sarah Johnson – 6 malam**, okupansi per lantai 50% / 50% / 0% (total 33,3%) |

Keluar dengan `0`. Tunjukkan pesan **"Seluruh memori MLL & BST telah dibebaskan."**

---

## Rencana Cadangan

Jika waktu sempit atau ada salah ketik saat demo live, jalankan replay otomatis seluruh langkah di atas:
```powershell
cmd /c ".\hotel_app.exe < demo\demo_input.txt"
```
```bash
./hotel_app < demo/demo_input.txt | less
```

---

## Antisipasi Pertanyaan

| Pertanyaan | Jawaban singkat |
|---|---|
| Kenapa MLL-02, bukan MLL-01? | Reservasi punya data transaksi sendiri (tanggal, status). Di MLL-02 data itu milik elemen relasi yang menunjuk tepat satu tamu & satu kamar, sehingga bisa ditelusuri dari dua arah tanpa menduplikasi data. |
| Bagaimana menghentikan loop tanpa `break`? | Memakai flag boolean pada kondisi loop, misalnya `while (P != nullptr && !found)`. `return` hanya ada di akhir fungsi. |
| Bagaimana menangani key kembar? | Key ≥ node masuk ke kanan. Node dikenali secara unik dengan pasangan (tanggal, kode reservasi). Bila key sama tetapi kode beda, pencarian lanjut ke kanan. |
| Kenapa successor pada hapus dua anak tidak merusak BST? | Successor = minimum subtree kanan, sehingga ≥ node lama > seluruh subtree kiri, dan ≤ seluruh sisa subtree kanan. |
| Kompleksitas pencarian rentang? | O(h + k): h = tinggi pohon, k = jumlah hasil, karena subtree di luar rentang dipangkas. |
| Kenapa okupansi tidak memakai BST? | Okupansi bergantung pada kamar & status relasi (data MLL). BST hanya terurut berdasarkan tanggal, jadi tidak membantu pengelompokan per lantai. |
| Bagaimana bentrok dicek? | Dua interval `[a1,b1)` dan `[a2,b2)` beririsan jika `a1 < b2 && a2 < b1`. Hanya reservasi berstatus selain `Checked-Out` yang dihitung. |
| Apa yang terjadi jika input huruf saat diminta angka? | Input dibaca per baris lalu diparse manual. Bila tidak valid, program meminta ulang; bila EOF, program keluar dengan rapi. |
