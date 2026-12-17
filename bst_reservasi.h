#ifndef BST_RESERVASI_H
#define BST_RESERVASI_H

/*
 * ADT Binary Search Tree - Jadwal Reservasi
 * Topik 13 - Reservasi Kamar Hotel
 *
 *   Key utama        : tglCheckIn (int, format YYYYMMDD)
 *   Aturan key kembar: jika key baru >= key node, node baru ditempatkan di SUBTREE KANAN.
 *                      Invarian: seluruh key subtree kiri < key node <= seluruh key subtree kanan.
 *   Identitas unik   : pasangan (tglCheckIn, kodeReservasi)
 */

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct InfotypeBST {
    int tglCheckIn;          // key
    string kodeReservasi;
    string idTamu;
    string nomorKamar;
    int tglCheckOut;
};

typedef struct NodeBST *adrNode;

struct NodeBST {
    InfotypeBST info;
    adrNode left;
    adrNode right;
};

typedef adrNode BinTree;

/* I.S. : root sembarang
   F.S. : root terdefinisi sebagai pohon kosong (root = nullptr) */
void createTree(BinTree &root);

/* I.S. : root terdefinisi
   F.S. : mengembalikan true jika pohon kosong */
bool isEmptyTree(BinTree root);

/* I.S. : x berisi data jadwal reservasi yang valid
   F.S. : mengembalikan alamat node baru berisi x dengan left = right = nullptr */
adrNode alokasiNodeBST(InfotypeBST x);

/* I.S. : root terdefinisi (mungkin kosong), P node baru
   F.S. : P tersisip pada posisi yang benar berdasarkan tglCheckIn;
          key kembar (>=) ditempatkan di subtree kanan */
void insertBST(BinTree &root, adrNode P);

/* I.S. : root terdefinisi, tglCheckIn terdefinisi
   F.S. : mengembalikan alamat node pertama (paling dekat root) dengan key tglCheckIn,
          atau nullptr jika tidak ada */
adrNode searchBST(BinTree root, int tglCheckIn);

/* I.S. : root terdefinisi, tglCheckIn dan kodeReservasi terdefinisi
   F.S. : mengembalikan alamat node dengan key tglCheckIn DAN kodeReservasi tersebut,
          atau nullptr jika tidak ada */
adrNode searchBSTKode(BinTree root, int tglCheckIn, string kodeReservasi);

/* I.S. : root terdefinisi, jumlah terdefinisi
   F.S. : seluruh node dengan key == tglCheckIn tercetak sebagai baris tabel,
          jumlah bertambah sebanyak node yang tercetak */
void tampilkanByKeyBST(BinTree root, int tglCheckIn, int &jumlah);

/* I.S. : P menunjuk sebuah node (bukan nullptr)
   F.S. : mengembalikan jenis kasus penghapusan P: "Daun", "Satu Anak", atau "Dua Anak" */
string kasusHapusBST(adrNode P);

/* I.S. : root terdefinisi, tglCheckIn dan kodeReservasi terdefinisi
   F.S. : jika node (tglCheckIn, kodeReservasi) ada, node tersebut dihapus dengan menangani
          kasus daun, satu anak, dan dua anak (memakai inorder successor), lalu mengembalikan
          true; jika tidak ada, pohon tetap dan mengembalikan false */
bool deleteNodeBST(BinTree &root, int tglCheckIn, string kodeReservasi);

/* I.S. : root terdefinisi (mungkin kosong)
   F.S. : seluruh node didealokasi secara post-order; root = nullptr */
void deleteAllBST(BinTree &root);

/* I.S. : -
   F.S. : header tabel jadwal reservasi tercetak */
void printHeaderBST();

/* I.S. : P menunjuk sebuah node (bukan nullptr)
   F.S. : data node P tercetak sebagai satu baris tabel */
void printNodeBST(adrNode P);

/* I.S. : -
   F.S. : garis penutup tabel jadwal reservasi tercetak */
void printFooterBST();

/* I.S. : root terdefinisi
   F.S. : seluruh node tercetak dengan urutan in-order (kiri - akar - kanan),
          yaitu terurut naik berdasarkan tanggal check-in */
void inOrder(BinTree root);

/* I.S. : root terdefinisi
   F.S. : seluruh node tercetak dengan urutan pre-order (akar - kiri - kanan) */
void preOrder(BinTree root);

/* I.S. : root terdefinisi
   F.S. : seluruh node tercetak dengan urutan post-order (kiri - kanan - akar) */
void postOrder(BinTree root);

/* I.S. : root terdefinisi, level >= 0
   F.S. : bentuk pohon tercetak menyamping (subtree kanan di atas, subtree kiri di bawah) */
void tampilkanStrukturBST(BinTree root, int level);

/* I.S. : root terdefinisi
   F.S. : mengembalikan node dengan tanggal check-in paling awal, atau nullptr jika kosong */
adrNode findMinBST(BinTree root);

/* I.S. : root terdefinisi
   F.S. : mengembalikan node dengan tanggal check-in paling akhir, atau nullptr jika kosong */
adrNode findMaxBST(BinTree root);

/* I.S. : root terdefinisi
   F.S. : mengembalikan tinggi pohon dalam jumlah level (pohon kosong = 0, satu node = 1) */
int heightBST(BinTree root);

/* I.S. : root terdefinisi
   F.S. : mengembalikan jumlah seluruh node pada pohon */
int countNodesBST(BinTree root);

#endif
