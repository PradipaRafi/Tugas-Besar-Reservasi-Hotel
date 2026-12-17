#ifndef HOTEL_SERVICE_H
#define HOTEL_SERVICE_H

/*
 * Layanan Logika Bisnis - Topik 13 Reservasi Kamar Hotel
 * Menggabungkan ADT MLL-02 (mll_hotel) dan ADT BST (bst_reservasi).
 *
 * Fungsionalitas Khusus (wajib):
 *   1. buatReservasi            - cek bentrok tanggal (+ Saran 1: upgrade kamar otomatis)
 *   2. tampilkanCheckInRentang  - penelusuran BST rentang tanggal check-in
 *   3. prosesCheckOut           - hitung biaya (+ Saran 2: diskon member 15%)
 *   4. laporanStatistikHotel    - tipe terlaris, tamu malam terbanyak
 *                                 (+ Saran 3: okupansi per lantai)
 */

#include <iostream>
#include <string>
#include <iomanip>
#include "mll_hotel.h"
#include "bst_reservasi.h"

using namespace std;

/* Kode hasil pemanggilan buatReservasi */
enum HasilReservasi {
    RSV_SUKSES = 0,
    RSV_TAMU_TIDAK_ADA,
    RSV_KAMAR_TIDAK_ADA,
    RSV_TANGGAL_TIDAK_VALID,
    RSV_KODE_DUPLIKAT,
    RSV_BENTROK
};

/* ======================= HELPER TANGGAL ======================= */

/* I.S. : tahun terdefinisi
   F.S. : mengembalikan true jika tahun adalah tahun kabisat */
bool isKabisat(int tahun);

/* I.S. : bulan 1..12, tahun terdefinisi
   F.S. : mengembalikan jumlah hari pada bulan tersebut (memperhitungkan kabisat) */
int jumlahHariDalamBulan(int bulan, int tahun);

/* I.S. : tgl terdefinisi
   F.S. : mengembalikan true jika tgl adalah tanggal valid berformat YYYYMMDD */
bool isTanggalValid(int tgl);

/* I.S. : tgl tanggal valid berformat YYYYMMDD
   F.S. : mengembalikan nomor hari absolut sejak 01-01-0001 (hari ke-1) */
long long konversiKeHari(int tgl);

/* I.S. : tglAwal dan tglAkhir tanggal valid berformat YYYYMMDD
   F.S. : mengembalikan jumlah malam menginap (selisih hari), minimal 1 malam */
int hitungSelisihHari(int tglAwal, int tglAkhir);

/* ===================== HELPER RESERVASI ====================== */

/* I.S. : in1 < out1 dan in2 < out2 (format YYYYMMDD)
   F.S. : mengembalikan true jika rentang [in1, out1) beririsan dengan [in2, out2) */
bool isRentangBentrok(int in1, int out1, int in2, int out2);

/* I.S. : status terdefinisi
   F.S. : mengembalikan true jika status reservasi masih aktif (bukan "Checked-Out") */
bool isStatusAktif(string status);

/* I.S. : LR terdefinisi, K alamat kamar, tglIn < tglOut, kodeDikecualikan terdefinisi
   F.S. : mengembalikan true jika K tidak memiliki reservasi aktif (selain kodeDikecualikan)
          yang bentrok dengan rentang [tglIn, tglOut) */
bool isKamarTersediaKecuali(ListReservasi LR, adrKamar K, int tglIn, int tglOut,
                            string kodeDikecualikan);

/* I.S. : LR terdefinisi, K alamat kamar, tglIn < tglOut
   F.S. : mengembalikan true jika K tidak memiliki reservasi aktif yang bentrok dengan
          rentang [tglIn, tglOut) */
bool isKamarTersedia(ListReservasi LR, adrKamar K, int tglIn, int tglOut);

/* I.S. : LR terdefinisi, K alamat kamar, tglIn < tglOut, kodeDikecualikan terdefinisi
   F.S. : seluruh reservasi aktif milik K (selain kodeDikecualikan) yang bentrok dengan
          [tglIn, tglOut) tercetak */
void tampilkanReservasiBentrok(ListReservasi LR, adrKamar K, int tglIn, int tglOut,
                               string kodeDikecualikan);

/* I.S. : tipe terdefinisi
   F.S. : mengembalikan tingkat tipe kamar: Standard = 1, Deluxe = 2, Suite = 3, lainnya = 0 */
int levelTipeKamar(string tipe);

/* I.S. : LK dan LR terdefinisi, K kamar yang diminta (bentrok), tglIn < tglOut
   F.S. : daftar kamar kosong bertipe sama atau satu tingkat di atasnya tercetak;
          mengembalikan saran terbaik (prioritas tipe sama, lalu upgrade) atau nullptr */
adrKamar sarankanKamarAlternatif(ListKamar LK, ListReservasi LR, adrKamar K, int tglIn, int tglOut);

/* I.S. : LR terdefinisi
   F.S. : mengembalikan kode reservasi baru yang belum dipakai (format RSVnnn),
          yaitu angka terbesar yang pernah ada di LR ditambah satu */
string generateKodeReservasi(ListReservasi LR);

/* ============== FUNGSIONALITAS KHUSUS 1 : RESERVASI ============== */

/* I.S. : LT, LK, LR, root terdefinisi; data input reservasi terdefinisi
   F.S. : jika valid & tidak bentrok, relasi baru tersisip ke LR (insertFirst) dan node baru
          tersisip ke BST, mengembalikan RSV_SUKSES. Jika bentrok, mengembalikan RSV_BENTROK dan
          saran berisi kamar alternatif (atau nullptr). Selain itu mengembalikan kode galat. */
int buatReservasi(ListTamu LT, ListKamar LK, ListReservasi &LR, BinTree &root, string kode,
                  string idTamu, string nomorKamar, int tglIn, int tglOut, adrKamar &saran);

/* ========== FUNGSIONALITAS KHUSUS 2 : RENTANG CHECK-IN BST ========== */

/* I.S. : root dan LR terdefinisi, tglAwal <= tglAkhir, jumlah terdefinisi
   F.S. : node BST dengan tglAwal <= key <= tglAkhir tercetak terurut naik (pruned in-order),
          jumlah bertambah sebanyak node yang tercetak */
void telusuriRentangBST(BinTree root, ListReservasi LR, int tglAwal, int tglAkhir, int &jumlah);

/* I.S. : root dan LR terdefinisi, tglAwal dan tglAkhir terdefinisi
   F.S. : seluruh reservasi, tamu, dan kamar yang check-in dalam [tglAwal, tglAkhir]
          tercetak dalam bentuk tabel */
void tampilkanCheckInRentang(BinTree root, ListReservasi LR, int tglAwal, int tglAkhir);

/* ================= FUNGSIONALITAS TAMBAHAN : CHECK-IN ================= */

/* I.S. : LR terdefinisi, kode terdefinisi
   F.S. : jika reservasi ditemukan dan berstatus "Booked", status menjadi "Checked-In" dan
          mengembalikan true; selain itu status tetap dan mengembalikan false */
bool prosesCheckIn(ListReservasi &LR, string kode);

/* ============ FUNGSIONALITAS TAMBAHAN : UBAH JADWAL (RESCHEDULE) ============ */

/* I.S. : LR dan root terdefinisi, kode terdefinisi, tanggal baru terdefinisi
   F.S. : jika reservasi aktif ditemukan, tanggal valid, dan kamar tidak bentrok pada rentang
          baru: tanggal di MLL diperbarui, node BST lama dihapus lalu disisipkan ulang dengan
          key baru (posisi BST ikut berubah), dan mengembalikan true. Reservasi berstatus
          Checked-In hanya boleh mengubah tanggal check-out. Selain itu mengembalikan false. */
bool ubahJadwalReservasi(ListReservasi &LR, BinTree &root, string kode, int tglInBaru,
                         int tglOutBaru);

/* ============== FUNGSIONALITAS KHUSUS 3 : CHECK-OUT ============== */

/* I.S. : LR terdefinisi, kode terdefinisi
   F.S. : jika reservasi ditemukan dan belum Checked-Out: total biaya dihitung
          (lama malam x harga, diskon 15% bila member), status menjadi "Checked-Out",
          struk tercetak, dan mengembalikan true; selain itu mengembalikan false */
bool prosesCheckOut(ListReservasi &LR, string kode);

/* ================ PENGHAPUSAN TERSINKRONISASI ================= */

/* I.S. : LR dan root terdefinisi, kode terdefinisi
   F.S. : jika reservasi ditemukan, node BST dan relasi MLL-nya dihapus (kasus hapus BST
          tercetak) dan mengembalikan true; selain itu mengembalikan false */
bool batalkanReservasi(ListReservasi &LR, BinTree &root, string kode);

/* I.S. : LT, LR, root terdefinisi, idTamu terdefinisi
   F.S. : jika tamu ditemukan, seluruh node BST reservasinya, seluruh relasinya, dan elemen
          tamu dihapus, lalu mengembalikan true; selain itu mengembalikan false */
bool hapusTamuLengkap(ListTamu &LT, ListReservasi &LR, BinTree &root, string idTamu);

/* I.S. : LK, LR, root terdefinisi, nomorKamar terdefinisi
   F.S. : jika kamar ditemukan, seluruh node BST reservasinya, seluruh relasinya, dan elemen
          kamar dihapus, lalu mengembalikan true; selain itu mengembalikan false */
bool hapusKamarLengkap(ListKamar &LK, ListReservasi &LR, BinTree &root, string nomorKamar);

/* ============== FUNGSIONALITAS KHUSUS 4 : LAPORAN ============== */

/* I.S. : LR terdefinisi, tipe terdefinisi
   F.S. : mengembalikan jumlah reservasi (semua status) untuk kamar bertipe tersebut */
int hitungReservasiPerTipe(ListReservasi LR, string tipe);

/* I.S. : LK dan LR terdefinisi
   F.S. : jumlah pemesanan per tipe kamar tercetak beserta tipe yang paling sering dipesan */
void tampilkanTipeKamarTerlaris(ListKamar LK, ListReservasi LR);

/* I.S. : LR terdefinisi, T alamat tamu
   F.S. : mengembalikan total malam menginap T dari seluruh reservasinya */
int totalMalamTamu(ListReservasi LR, adrTamu T);

/* I.S. : LT dan LR terdefinisi
   F.S. : total malam setiap tamu tercetak beserta tamu dengan total malam terbanyak */
void tampilkanTamuMalamTerbanyak(ListTamu LT, ListReservasi LR);

/* I.S. : LR terdefinisi, K alamat kamar
   F.S. : mengembalikan true jika K memiliki minimal satu reservasi aktif (bukan Checked-Out) */
bool isKamarTerisiAktif(ListReservasi LR, adrKamar K);

/* I.S. : LK terdefinisi, batas terdefinisi
   F.S. : mengembalikan nomor lantai terkecil yang > batas; ada = true jika lantai tersebut
          ditemukan, ada = false jika tidak ada lagi */
int cariLantaiBerikutnya(ListKamar LK, int batas, bool &ada);

/* I.S. : LK dan LR terdefinisi
   F.S. : persentase okupansi kamar aktif untuk setiap lantai (terurut naik) tercetak
          beserta grafik batang sederhana dan okupansi total hotel */
void laporanOkupansiPerLantai(ListKamar LK, ListReservasi LR);

/* I.S. : LT, LK, LR terdefinisi
   F.S. : laporan statistik lengkap (tipe terlaris, tamu malam terbanyak, okupansi per lantai)
          tercetak */
void laporanStatistikHotel(ListTamu LT, ListKamar LK, ListReservasi LR);

/* ======================= PEMBERSIHAN MEMORI ======================= */

/* I.S. : LT, LK, LR, root terdefinisi
   F.S. : seluruh elemen relasi, tamu, kamar, dan node BST didealokasi; semua struktur kosong */
void hapusSemuaData(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root);

#endif
