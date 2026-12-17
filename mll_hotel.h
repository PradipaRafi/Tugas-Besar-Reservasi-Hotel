#ifndef MLL_HOTEL_H
#define MLL_HOTEL_H

/*
 * ADT Multi Linked List model MLL-02 (Relasi M-N, List Relasi Terpisah)
 * Topik 13 - Reservasi Kamar Hotel
 *
 *   ListTamu (Parent)      : Singly Linked List, penambahan dengan insertFirst
 *   ListKamar (Child)      : Singly Linked List, penambahan dengan insertLast
 *   ListReservasi (Relasi) : Singly Linked List terpisah, penambahan dengan insertFirst
 *                            setiap elemen menunjuk ke 1 Tamu dan 1 Kamar
 */

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

/* ======================= PARENT : TAMU ======================= */
struct InfotypeTamu {
    string idTamu;
    string nama;
    string kewarganegaraan;
    bool statusMember;
};

typedef struct ElmTamu *adrTamu;

struct ElmTamu {
    InfotypeTamu info;
    adrTamu next;
};

struct ListTamu {
    adrTamu first;
};

/* ======================= CHILD : KAMAR ======================= */
struct InfotypeKamar {
    string nomorKamar;
    string tipe;          // "Standard", "Deluxe", "Suite"
    int hargaPerMalam;
    int lantai;
};

typedef struct ElmKamar *adrKamar;

struct ElmKamar {
    InfotypeKamar info;
    adrKamar next;
};

struct ListKamar {
    adrKamar first;
};

/* ==================== RELASI : RESERVASI ===================== */
struct InfotypeReservasi {
    string kodeReservasi;
    int tglCheckIn;       // format YYYYMMDD
    int tglCheckOut;      // format YYYYMMDD
    string status;        // "Booked", "Checked-In", "Checked-Out"
};

typedef struct ElmReservasi *adrReservasi;

struct ElmReservasi {
    InfotypeReservasi info;
    adrTamu pTamu;
    adrKamar pKamar;
    adrReservasi next;
};

struct ListReservasi {
    adrReservasi first;
};

/* ======================== CREATE LIST ======================== */

/* I.S. : L sembarang
   F.S. : L terdefinisi sebagai list tamu kosong (L.first = nullptr) */
void createListTamu(ListTamu &L);

/* I.S. : L sembarang
   F.S. : L terdefinisi sebagai list kamar kosong (L.first = nullptr) */
void createListKamar(ListKamar &L);

/* I.S. : L sembarang
   F.S. : L terdefinisi sebagai list reservasi kosong (L.first = nullptr) */
void createListReservasi(ListReservasi &L);

/* ==================== ALOKASI & DEALOKASI ==================== */

/* I.S. : x berisi data tamu yang valid
   F.S. : mengembalikan alamat elemen tamu baru berisi x dengan next = nullptr */
adrTamu alokasiTamu(InfotypeTamu x);

/* I.S. : x berisi data kamar yang valid
   F.S. : mengembalikan alamat elemen kamar baru berisi x dengan next = nullptr */
adrKamar alokasiKamar(InfotypeKamar x);

/* I.S. : x berisi data reservasi, pT dan pK menunjuk elemen tamu dan kamar yang ada
   F.S. : mengembalikan alamat elemen relasi baru berisi x, pTamu = pT, pKamar = pK, next = nullptr */
adrReservasi alokasiReservasi(InfotypeReservasi x, adrTamu pT, adrKamar pK);

/* I.S. : P menunjuk elemen tamu yang sudah terlepas dari list
   F.S. : memori P dibebaskan dan P = nullptr */
void dealokasiTamu(adrTamu &P);

/* I.S. : P menunjuk elemen kamar yang sudah terlepas dari list
   F.S. : memori P dibebaskan dan P = nullptr */
void dealokasiKamar(adrKamar &P);

/* I.S. : P menunjuk elemen reservasi yang sudah terlepas dari list
   F.S. : memori P dibebaskan dan P = nullptr */
void dealokasiReservasi(adrReservasi &P);

/* ========================== INSERT =========================== */

/* I.S. : L terdefinisi (mungkin kosong), P elemen tamu baru
   F.S. : P menjadi elemen pertama list tamu L */
void insertFirstTamu(ListTamu &L, adrTamu P);

/* I.S. : L terdefinisi (mungkin kosong), P elemen kamar baru
   F.S. : P menjadi elemen terakhir list kamar L */
void insertLastKamar(ListKamar &L, adrKamar P);

/* I.S. : L terdefinisi (mungkin kosong), P elemen relasi baru
   F.S. : P menjadi elemen pertama list reservasi L */
void insertFirstReservasi(ListReservasi &L, adrReservasi P);

/* ===================== DELETE PRIMITIF ======================= */

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = nullptr */
void deleteFirstTamu(ListTamu &L, adrTamu &P);

/* I.S. : Prec menunjuk elemen tamu di dalam list (bukan nullptr)
   F.S. : elemen sesudah Prec dilepas dan ditunjuk P (nullptr jika Prec elemen terakhir) */
void deleteAfterTamu(adrTamu Prec, adrTamu &P);

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = nullptr */
void deleteFirstKamar(ListKamar &L, adrKamar &P);

/* I.S. : Prec menunjuk elemen kamar di dalam list (bukan nullptr)
   F.S. : elemen sesudah Prec dilepas dan ditunjuk P (nullptr jika Prec elemen terakhir) */
void deleteAfterKamar(adrKamar Prec, adrKamar &P);

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = nullptr */
void deleteFirstReservasi(ListReservasi &L, adrReservasi &P);

/* I.S. : Prec menunjuk elemen reservasi di dalam list (bukan nullptr)
   F.S. : elemen sesudah Prec dilepas dan ditunjuk P (nullptr jika Prec elemen terakhir) */
void deleteAfterReservasi(adrReservasi Prec, adrReservasi &P);

/* =========================== FIND ============================ */

/* I.S. : L terdefinisi, idTamu terdefinisi
   F.S. : mengembalikan alamat tamu dengan idTamu tersebut, atau nullptr jika tidak ada */
adrTamu findTamu(ListTamu L, string idTamu);

/* I.S. : L terdefinisi, nomorKamar terdefinisi
   F.S. : mengembalikan alamat kamar dengan nomorKamar tersebut, atau nullptr jika tidak ada */
adrKamar findKamar(ListKamar L, string nomorKamar);

/* I.S. : L terdefinisi, kodeReservasi terdefinisi
   F.S. : mengembalikan alamat relasi dengan kodeReservasi tersebut, atau nullptr jika tidak ada */
adrReservasi findReservasi(ListReservasi L, string kodeReservasi);

/* I.S. : L terdefinisi, T dan K alamat tamu dan kamar (boleh nullptr)
   F.S. : mengembalikan true jika ada minimal satu relasi yang menghubungkan T dan K */
bool isBerelasi(ListReservasi L, adrTamu T, adrKamar K);

/* ====================== DELETE LENGKAP ======================= */

/* I.S. : L terdefinisi, P menunjuk salah satu elemen relasi di L
   F.S. : P dilepas dari L dan didealokasi */
void hapusElmReservasi(ListReservasi &L, adrReservasi P);

/* I.S. : L terdefinisi, T alamat tamu
   F.S. : seluruh relasi yang menunjuk T dihapus dari L; mengembalikan jumlah relasi terhapus */
int hapusRelasiByTamu(ListReservasi &L, adrTamu T);

/* I.S. : L terdefinisi, K alamat kamar
   F.S. : seluruh relasi yang menunjuk K dihapus dari L; mengembalikan jumlah relasi terhapus */
int hapusRelasiByKamar(ListReservasi &L, adrKamar K);

/* I.S. : LT dan LR terdefinisi, idTamu terdefinisi
   F.S. : jika tamu ditemukan, tamu beserta seluruh relasi reservasinya dihapus dan
          mengembalikan true; jika tidak ditemukan mengembalikan false */
bool deleteTamu(ListTamu &LT, ListReservasi &LR, string idTamu);

/* I.S. : LK dan LR terdefinisi, nomorKamar terdefinisi
   F.S. : jika kamar ditemukan, kamar beserta seluruh relasi reservasinya dihapus dan
          mengembalikan true; jika tidak ditemukan mengembalikan false */
bool deleteKamar(ListKamar &LK, ListReservasi &LR, string nomorKamar);

/* I.S. : LR terdefinisi, kodeReservasi terdefinisi
   F.S. : jika relasi ditemukan, relasi tersebut dihapus dan mengembalikan true;
          jika tidak ditemukan mengembalikan false */
bool deleteReservasi(ListReservasi &LR, string kodeReservasi);

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : seluruh elemen L dilepas dengan deleteFirst dan didealokasi; L kosong */
void deleteAllTamu(ListTamu &L);

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : seluruh elemen L dilepas dengan deleteFirst dan didealokasi; L kosong */
void deleteAllKamar(ListKamar &L);

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : seluruh elemen L dilepas dengan deleteFirst dan didealokasi; L kosong */
void deleteAllReservasi(ListReservasi &L);

/* ========================== DISPLAY ========================== */

/* I.S. : n bilangan bulat 0..99
   F.S. : mengembalikan string dua digit (contoh 5 -> "05") */
string duaDigit(int n);

/* I.S. : tgl berformat YYYYMMDD
   F.S. : mengembalikan string tanggal berformat DD-MM-YYYY */
string formatTanggal(int tgl);

/* I.S. : nominal terdefinisi
   F.S. : mengembalikan string rupiah berpemisah ribuan (contoh 1250000 -> "Rp1.250.000") */
string formatRupiah(long long nominal);

/* I.S. : panjang >= 0, c karakter pengisi
   F.S. : sebuah garis sepanjang 'panjang' karakter c tercetak lalu pindah baris */
void cetakGaris(int panjang, char c);

/* I.S. : L terdefinisi
   F.S. : seluruh data tamu tercetak dalam bentuk tabel */
void showAllTamu(ListTamu L);

/* I.S. : L terdefinisi
   F.S. : seluruh data kamar tercetak dalam bentuk tabel */
void showAllKamar(ListKamar L);

/* I.S. : L terdefinisi
   F.S. : seluruh data relasi reservasi tercetak dalam bentuk tabel */
void showAllReservasi(ListReservasi L);

/* I.S. : LT dan LR terdefinisi
   F.S. : setiap tamu tercetak beserta daftar kamar yang dipesannya */
void showAllTamuWithKamar(ListTamu LT, ListReservasi LR);

/* I.S. : LK dan LR terdefinisi
   F.S. : setiap kamar tercetak beserta daftar tamu yang memesannya */
void showAllKamarWithTamu(ListKamar LK, ListReservasi LR);

/* =========================== COUNT =========================== */

/* I.S. : LR terdefinisi, T alamat tamu
   F.S. : mengembalikan jumlah kamar BERBEDA (child) yang pernah dipesan T */
int countKamarByTamu(ListReservasi LR, adrTamu T);

/* I.S. : LR terdefinisi, K alamat kamar
   F.S. : mengembalikan jumlah tamu BERBEDA (parent) yang pernah memesan K */
int countTamuByKamar(ListReservasi LR, adrKamar K);

/* I.S. : LR terdefinisi, T alamat tamu
   F.S. : mengembalikan jumlah seluruh relasi reservasi milik T */
int countReservasiByTamu(ListReservasi LR, adrTamu T);

/* I.S. : LR terdefinisi, K alamat kamar
   F.S. : mengembalikan jumlah seluruh relasi reservasi milik K */
int countReservasiByKamar(ListReservasi LR, adrKamar K);

#endif
