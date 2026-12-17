#include "mll_hotel.h"

/* ======================== CREATE LIST ======================== */

/* I.S. : L sembarang
   F.S. : L terdefinisi sebagai list tamu kosong (L.first = nullptr) */
void createListTamu(ListTamu &L) {
    L.first = nullptr;
}

/* I.S. : L sembarang
   F.S. : L terdefinisi sebagai list kamar kosong (L.first = nullptr) */
void createListKamar(ListKamar &L) {
    L.first = nullptr;
}

/* I.S. : L sembarang
   F.S. : L terdefinisi sebagai list reservasi kosong (L.first = nullptr) */
void createListReservasi(ListReservasi &L) {
    L.first = nullptr;
}

/* ==================== ALOKASI & DEALOKASI ==================== */

/* I.S. : x berisi data tamu yang valid
   F.S. : mengembalikan alamat elemen tamu baru berisi x dengan next = nullptr */
adrTamu alokasiTamu(InfotypeTamu x) {
    adrTamu P = new ElmTamu;
    P->info = x;
    P->next = nullptr;
    return P;
}

/* I.S. : x berisi data kamar yang valid
   F.S. : mengembalikan alamat elemen kamar baru berisi x dengan next = nullptr */
adrKamar alokasiKamar(InfotypeKamar x) {
    adrKamar P = new ElmKamar;
    P->info = x;
    P->next = nullptr;
    return P;
}

/* I.S. : x berisi data reservasi, pT dan pK menunjuk elemen tamu dan kamar yang ada
   F.S. : mengembalikan alamat elemen relasi baru berisi x, pTamu = pT, pKamar = pK, next = nullptr */
adrReservasi alokasiReservasi(InfotypeReservasi x, adrTamu pT, adrKamar pK) {
    adrReservasi P = new ElmReservasi;
    P->info = x;
    P->pTamu = pT;
    P->pKamar = pK;
    P->next = nullptr;
    return P;
}

/* I.S. : P menunjuk elemen tamu yang sudah terlepas dari list
   F.S. : memori P dibebaskan dan P = nullptr */
void dealokasiTamu(adrTamu &P) {
    delete P;
    P = nullptr;
}

/* I.S. : P menunjuk elemen kamar yang sudah terlepas dari list
   F.S. : memori P dibebaskan dan P = nullptr */
void dealokasiKamar(adrKamar &P) {
    delete P;
    P = nullptr;
}

/* I.S. : P menunjuk elemen reservasi yang sudah terlepas dari list
   F.S. : memori P dibebaskan dan P = nullptr */
void dealokasiReservasi(adrReservasi &P) {
    delete P;
    P = nullptr;
}

/* ========================== INSERT =========================== */

/* I.S. : L terdefinisi (mungkin kosong), P elemen tamu baru
   F.S. : P menjadi elemen pertama list tamu L */
void insertFirstTamu(ListTamu &L, adrTamu P) {
    P->next = L.first;
    L.first = P;
}

/* I.S. : L terdefinisi (mungkin kosong), P elemen kamar baru
   F.S. : P menjadi elemen terakhir list kamar L */
void insertLastKamar(ListKamar &L, adrKamar P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrKamar Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/* I.S. : L terdefinisi (mungkin kosong), P elemen relasi baru
   F.S. : P menjadi elemen pertama list reservasi L */
void insertFirstReservasi(ListReservasi &L, adrReservasi P) {
    P->next = L.first;
    L.first = P;
}

/* ===================== DELETE PRIMITIF ======================= */

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = nullptr */
void deleteFirstTamu(ListTamu &L, adrTamu &P) {
    P = L.first;
    if (P != nullptr) {
        L.first = P->next;
        P->next = nullptr;
    }
}

/* I.S. : Prec menunjuk elemen tamu di dalam list (bukan nullptr)
   F.S. : elemen sesudah Prec dilepas dan ditunjuk P (nullptr jika Prec elemen terakhir) */
void deleteAfterTamu(adrTamu Prec, adrTamu &P) {
    P = Prec->next;
    if (P != nullptr) {
        Prec->next = P->next;
        P->next = nullptr;
    }
}

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = nullptr */
void deleteFirstKamar(ListKamar &L, adrKamar &P) {
    P = L.first;
    if (P != nullptr) {
        L.first = P->next;
        P->next = nullptr;
    }
}

/* I.S. : Prec menunjuk elemen kamar di dalam list (bukan nullptr)
   F.S. : elemen sesudah Prec dilepas dan ditunjuk P (nullptr jika Prec elemen terakhir) */
void deleteAfterKamar(adrKamar Prec, adrKamar &P) {
    P = Prec->next;
    if (P != nullptr) {
        Prec->next = P->next;
        P->next = nullptr;
    }
}

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : jika L tidak kosong, elemen pertama dilepas dan ditunjuk P; jika kosong P = nullptr */
void deleteFirstReservasi(ListReservasi &L, adrReservasi &P) {
    P = L.first;
    if (P != nullptr) {
        L.first = P->next;
        P->next = nullptr;
    }
}

/* I.S. : Prec menunjuk elemen reservasi di dalam list (bukan nullptr)
   F.S. : elemen sesudah Prec dilepas dan ditunjuk P (nullptr jika Prec elemen terakhir) */
void deleteAfterReservasi(adrReservasi Prec, adrReservasi &P) {
    P = Prec->next;
    if (P != nullptr) {
        Prec->next = P->next;
        P->next = nullptr;
    }
}

/* =========================== FIND ============================ */

/* I.S. : L terdefinisi, idTamu terdefinisi
   F.S. : mengembalikan alamat tamu dengan idTamu tersebut, atau nullptr jika tidak ada */
adrTamu findTamu(ListTamu L, string idTamu) {
    adrTamu P = L.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.idTamu == idTamu) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

/* I.S. : L terdefinisi, nomorKamar terdefinisi
   F.S. : mengembalikan alamat kamar dengan nomorKamar tersebut, atau nullptr jika tidak ada */
adrKamar findKamar(ListKamar L, string nomorKamar) {
    adrKamar P = L.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.nomorKamar == nomorKamar) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

/* I.S. : L terdefinisi, kodeReservasi terdefinisi
   F.S. : mengembalikan alamat relasi dengan kodeReservasi tersebut, atau nullptr jika tidak ada */
adrReservasi findReservasi(ListReservasi L, string kodeReservasi) {
    adrReservasi P = L.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.kodeReservasi == kodeReservasi) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

/* I.S. : L terdefinisi, T dan K alamat tamu dan kamar (boleh nullptr)
   F.S. : mengembalikan true jika ada minimal satu relasi yang menghubungkan T dan K */
bool isBerelasi(ListReservasi L, adrTamu T, adrKamar K) {
    bool found = false;
    adrReservasi R = L.first;
    while (R != nullptr && !found) {
        if (R->pTamu == T && R->pKamar == K) {
            found = true;
        }
        R = R->next;
    }
    return found;
}

/* ====================== DELETE LENGKAP ======================= */

/* I.S. : L terdefinisi, P menunjuk salah satu elemen relasi di L
   F.S. : P dilepas dari L dan didealokasi */
void hapusElmReservasi(ListReservasi &L, adrReservasi P) {
    adrReservasi Q = nullptr;
    if (P != nullptr) {
        if (P == L.first) {
            deleteFirstReservasi(L, Q);
        } else {
            adrReservasi Prec = L.first;
            while (Prec != nullptr && Prec->next != P) {
                Prec = Prec->next;
            }
            if (Prec != nullptr) {
                deleteAfterReservasi(Prec, Q);
            }
        }
    }
    if (Q != nullptr) {
        dealokasiReservasi(Q);
    }
}

/* I.S. : L terdefinisi, T alamat tamu
   F.S. : seluruh relasi yang menunjuk T dihapus dari L; mengembalikan jumlah relasi terhapus */
int hapusRelasiByTamu(ListReservasi &L, adrTamu T) {
    int jumlah = 0;
    adrReservasi R = L.first;
    while (R != nullptr) {
        adrReservasi berikut = R->next;
        if (R->pTamu == T) {
            hapusElmReservasi(L, R);
            jumlah++;
        }
        R = berikut;
    }
    return jumlah;
}

/* I.S. : L terdefinisi, K alamat kamar
   F.S. : seluruh relasi yang menunjuk K dihapus dari L; mengembalikan jumlah relasi terhapus */
int hapusRelasiByKamar(ListReservasi &L, adrKamar K) {
    int jumlah = 0;
    adrReservasi R = L.first;
    while (R != nullptr) {
        adrReservasi berikut = R->next;
        if (R->pKamar == K) {
            hapusElmReservasi(L, R);
            jumlah++;
        }
        R = berikut;
    }
    return jumlah;
}

/* I.S. : LT dan LR terdefinisi, idTamu terdefinisi
   F.S. : jika tamu ditemukan, tamu beserta seluruh relasi reservasinya dihapus dan
          mengembalikan true; jika tidak ditemukan mengembalikan false */
bool deleteTamu(ListTamu &LT, ListReservasi &LR, string idTamu) {
    bool berhasil = false;
    adrTamu T = findTamu(LT, idTamu);
    if (T != nullptr) {
        hapusRelasiByTamu(LR, T);
        adrTamu Q = nullptr;
        if (T == LT.first) {
            deleteFirstTamu(LT, Q);
        } else {
            adrTamu Prec = LT.first;
            while (Prec->next != T) {
                Prec = Prec->next;
            }
            deleteAfterTamu(Prec, Q);
        }
        dealokasiTamu(Q);
        berhasil = true;
    }
    return berhasil;
}

/* I.S. : LK dan LR terdefinisi, nomorKamar terdefinisi
   F.S. : jika kamar ditemukan, kamar beserta seluruh relasi reservasinya dihapus dan
          mengembalikan true; jika tidak ditemukan mengembalikan false */
bool deleteKamar(ListKamar &LK, ListReservasi &LR, string nomorKamar) {
    bool berhasil = false;
    adrKamar K = findKamar(LK, nomorKamar);
    if (K != nullptr) {
        hapusRelasiByKamar(LR, K);
        adrKamar Q = nullptr;
        if (K == LK.first) {
            deleteFirstKamar(LK, Q);
        } else {
            adrKamar Prec = LK.first;
            while (Prec->next != K) {
                Prec = Prec->next;
            }
            deleteAfterKamar(Prec, Q);
        }
        dealokasiKamar(Q);
        berhasil = true;
    }
    return berhasil;
}

/* I.S. : LR terdefinisi, kodeReservasi terdefinisi
   F.S. : jika relasi ditemukan, relasi tersebut dihapus dan mengembalikan true;
          jika tidak ditemukan mengembalikan false */
bool deleteReservasi(ListReservasi &LR, string kodeReservasi) {
    bool berhasil = false;
    adrReservasi R = findReservasi(LR, kodeReservasi);
    if (R != nullptr) {
        hapusElmReservasi(LR, R);
        berhasil = true;
    }
    return berhasil;
}

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : seluruh elemen L dilepas dengan deleteFirst dan didealokasi; L kosong */
void deleteAllTamu(ListTamu &L) {
    adrTamu P = nullptr;
    while (L.first != nullptr) {
        deleteFirstTamu(L, P);
        dealokasiTamu(P);
    }
}

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : seluruh elemen L dilepas dengan deleteFirst dan didealokasi; L kosong */
void deleteAllKamar(ListKamar &L) {
    adrKamar P = nullptr;
    while (L.first != nullptr) {
        deleteFirstKamar(L, P);
        dealokasiKamar(P);
    }
}

/* I.S. : L terdefinisi (mungkin kosong)
   F.S. : seluruh elemen L dilepas dengan deleteFirst dan didealokasi; L kosong */
void deleteAllReservasi(ListReservasi &L) {
    adrReservasi P = nullptr;
    while (L.first != nullptr) {
        deleteFirstReservasi(L, P);
        dealokasiReservasi(P);
    }
}

/* ========================== DISPLAY ========================== */

/* I.S. : n bilangan bulat 0..99
   F.S. : mengembalikan string dua digit (contoh 5 -> "05") */
string duaDigit(int n) {
    string hasil = to_string(n);
    if (n < 10) {
        hasil = "0" + hasil;
    }
    return hasil;
}

/* I.S. : tgl berformat YYYYMMDD
   F.S. : mengembalikan string tanggal berformat DD-MM-YYYY */
string formatTanggal(int tgl) {
    int tahun = tgl / 10000;
    int bulan = (tgl / 100) % 100;
    int hari = tgl % 100;
    return duaDigit(hari) + "-" + duaDigit(bulan) + "-" + to_string(tahun);
}

/* I.S. : nominal terdefinisi
   F.S. : mengembalikan string rupiah berpemisah ribuan (contoh 1250000 -> "Rp1.250.000") */
string formatRupiah(long long nominal) {
    bool negatif = nominal < 0;
    long long nilai = negatif ? -nominal : nominal;
    string angka = to_string(nilai);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)angka.length() - 1; i >= 0; i--) {
        hasil = angka[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i > 0) {
            hasil = "." + hasil;
        }
    }
    hasil = "Rp" + hasil;
    if (negatif) {
        hasil = "-" + hasil;
    }
    return hasil;
}

/* I.S. : panjang >= 0, c karakter pengisi
   F.S. : sebuah garis sepanjang 'panjang' karakter c tercetak lalu pindah baris */
void cetakGaris(int panjang, char c) {
    cout << string(panjang, c) << "\n";
}

/* I.S. : L terdefinisi
   F.S. : seluruh data tamu tercetak dalam bentuk tabel */
void showAllTamu(ListTamu L) {
    cetakGaris(70, '-');
    cout << left << setw(4) << "No" << setw(9) << "ID" << setw(26) << "Nama"
         << setw(18) << "Kewarganegaraan" << setw(12) << "Member" << "\n";
    cetakGaris(70, '-');
    adrTamu P = L.first;
    int no = 1;
    if (P == nullptr) {
        cout << "  (list tamu kosong)\n";
    }
    while (P != nullptr) {
        cout << left << setw(4) << no << setw(9) << P->info.idTamu << setw(26) << P->info.nama
             << setw(18) << P->info.kewarganegaraan
             << setw(12) << (P->info.statusMember ? "Member" : "Non-Member") << "\n";
        no++;
        P = P->next;
    }
    cetakGaris(70, '-');
}

/* I.S. : L terdefinisi
   F.S. : seluruh data kamar tercetak dalam bentuk tabel */
void showAllKamar(ListKamar L) {
    cetakGaris(56, '-');
    cout << left << setw(4) << "No" << setw(10) << "Nomor" << setw(12) << "Tipe"
         << setw(18) << "Harga/Malam" << setw(8) << "Lantai" << "\n";
    cetakGaris(56, '-');
    adrKamar P = L.first;
    int no = 1;
    if (P == nullptr) {
        cout << "  (list kamar kosong)\n";
    }
    while (P != nullptr) {
        cout << left << setw(4) << no << setw(10) << P->info.nomorKamar << setw(12) << P->info.tipe
             << setw(18) << formatRupiah(P->info.hargaPerMalam) << setw(8) << P->info.lantai << "\n";
        no++;
        P = P->next;
    }
    cetakGaris(56, '-');
}

/* I.S. : L terdefinisi
   F.S. : seluruh data relasi reservasi tercetak dalam bentuk tabel */
void showAllReservasi(ListReservasi L) {
    cetakGaris(92, '-');
    cout << left << setw(9) << "Kode" << setw(8) << "ID" << setw(20) << "Nama Tamu"
         << setw(7) << "Kamar" << setw(10) << "Tipe" << setw(12) << "Check-In"
         << setw(12) << "Check-Out" << setw(12) << "Status" << "\n";
    cetakGaris(92, '-');
    adrReservasi R = L.first;
    if (R == nullptr) {
        cout << "  (belum ada reservasi)\n";
    }
    while (R != nullptr) {
        cout << left << setw(9) << R->info.kodeReservasi << setw(8) << R->pTamu->info.idTamu
             << setw(20) << R->pTamu->info.nama << setw(7) << R->pKamar->info.nomorKamar
             << setw(10) << R->pKamar->info.tipe << setw(12) << formatTanggal(R->info.tglCheckIn)
             << setw(12) << formatTanggal(R->info.tglCheckOut) << setw(12) << R->info.status << "\n";
        R = R->next;
    }
    cetakGaris(92, '-');
}

/* I.S. : LT dan LR terdefinisi
   F.S. : setiap tamu tercetak beserta daftar kamar yang dipesannya */
void showAllTamuWithKamar(ListTamu LT, ListReservasi LR) {
    adrTamu T = LT.first;
    if (T == nullptr) {
        cout << "  (list tamu kosong)\n";
    }
    while (T != nullptr) {
        cetakGaris(78, '=');
        cout << " [" << T->info.idTamu << "] " << T->info.nama << " (" << T->info.kewarganegaraan
             << ") - " << (T->info.statusMember ? "Member" : "Non-Member") << "\n";
        cetakGaris(78, '-');
        cout << "   " << left << setw(9) << "Kode" << setw(7) << "Kamar" << setw(10) << "Tipe"
             << setw(8) << "Lantai" << setw(12) << "Check-In" << setw(12) << "Check-Out"
             << setw(12) << "Status" << "\n";
        adrReservasi R = LR.first;
        int jumlah = 0;
        while (R != nullptr) {
            if (R->pTamu == T) {
                cout << "   " << left << setw(9) << R->info.kodeReservasi << setw(7)
                     << R->pKamar->info.nomorKamar << setw(10) << R->pKamar->info.tipe << setw(8)
                     << R->pKamar->info.lantai << setw(12) << formatTanggal(R->info.tglCheckIn)
                     << setw(12) << formatTanggal(R->info.tglCheckOut) << setw(12)
                     << R->info.status << "\n";
                jumlah++;
            }
            R = R->next;
        }
        if (jumlah == 0) {
            cout << "   (belum memesan kamar)\n";
        }
        T = T->next;
    }
    cetakGaris(78, '=');
}

/* I.S. : LK dan LR terdefinisi
   F.S. : setiap kamar tercetak beserta daftar tamu yang memesannya */
void showAllKamarWithTamu(ListKamar LK, ListReservasi LR) {
    adrKamar K = LK.first;
    if (K == nullptr) {
        cout << "  (list kamar kosong)\n";
    }
    while (K != nullptr) {
        cetakGaris(78, '=');
        cout << " Kamar " << K->info.nomorKamar << " | " << K->info.tipe << " | Lantai "
             << K->info.lantai << " | " << formatRupiah(K->info.hargaPerMalam) << "/malam\n";
        cetakGaris(78, '-');
        cout << "   " << left << setw(9) << "Kode" << setw(8) << "ID" << setw(20) << "Nama Tamu"
             << setw(12) << "Check-In" << setw(12) << "Check-Out" << setw(12) << "Status" << "\n";
        adrReservasi R = LR.first;
        int jumlah = 0;
        while (R != nullptr) {
            if (R->pKamar == K) {
                cout << "   " << left << setw(9) << R->info.kodeReservasi << setw(8)
                     << R->pTamu->info.idTamu << setw(20) << R->pTamu->info.nama << setw(12)
                     << formatTanggal(R->info.tglCheckIn) << setw(12)
                     << formatTanggal(R->info.tglCheckOut) << setw(12) << R->info.status << "\n";
                jumlah++;
            }
            R = R->next;
        }
        if (jumlah == 0) {
            cout << "   (belum pernah dipesan)\n";
        }
        K = K->next;
    }
    cetakGaris(78, '=');
}

/* =========================== COUNT =========================== */

/* I.S. : LR terdefinisi, T alamat tamu
   F.S. : mengembalikan jumlah kamar BERBEDA (child) yang pernah dipesan T */
int countKamarByTamu(ListReservasi LR, adrTamu T) {
    int jumlah = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pTamu == T) {
            // cek apakah kamar ini sudah pernah dihitung pada relasi sebelumnya
            bool sudahAda = false;
            adrReservasi Q = LR.first;
            while (Q != R && !sudahAda) {
                if (Q->pTamu == T && Q->pKamar == R->pKamar) {
                    sudahAda = true;
                }
                Q = Q->next;
            }
            if (!sudahAda) {
                jumlah++;
            }
        }
        R = R->next;
    }
    return jumlah;
}

/* I.S. : LR terdefinisi, K alamat kamar
   F.S. : mengembalikan jumlah tamu BERBEDA (parent) yang pernah memesan K */
int countTamuByKamar(ListReservasi LR, adrKamar K) {
    int jumlah = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pKamar == K) {
            bool sudahAda = false;
            adrReservasi Q = LR.first;
            while (Q != R && !sudahAda) {
                if (Q->pKamar == K && Q->pTamu == R->pTamu) {
                    sudahAda = true;
                }
                Q = Q->next;
            }
            if (!sudahAda) {
                jumlah++;
            }
        }
        R = R->next;
    }
    return jumlah;
}

/* I.S. : LR terdefinisi, T alamat tamu
   F.S. : mengembalikan jumlah seluruh relasi reservasi milik T */
int countReservasiByTamu(ListReservasi LR, adrTamu T) {
    int jumlah = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pTamu == T) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

/* I.S. : LR terdefinisi, K alamat kamar
   F.S. : mengembalikan jumlah seluruh relasi reservasi milik K */
int countReservasiByKamar(ListReservasi LR, adrKamar K) {
    int jumlah = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pKamar == K) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}
