#include "hotel_service.h"

/* ======================= HELPER TANGGAL ======================= */

/* I.S. : tahun terdefinisi
   F.S. : mengembalikan true jika tahun adalah tahun kabisat */
bool isKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

/* I.S. : bulan 1..12, tahun terdefinisi
   F.S. : mengembalikan jumlah hari pada bulan tersebut (memperhitungkan kabisat) */
int jumlahHariDalamBulan(int bulan, int tahun) {
    int hari = 31;
    if (bulan == 2) {
        hari = isKabisat(tahun) ? 29 : 28;
    } else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        hari = 30;
    }
    return hari;
}

/* I.S. : tgl terdefinisi
   F.S. : mengembalikan true jika tgl adalah tanggal valid berformat YYYYMMDD */
bool isTanggalValid(int tgl) {
    int tahun = tgl / 10000;
    int bulan = (tgl / 100) % 100;
    int hari = tgl % 100;
    bool valid = (tgl >= 19000101 && tgl <= 99991231) && (bulan >= 1 && bulan <= 12);
    if (valid) {
        valid = hari >= 1 && hari <= jumlahHariDalamBulan(bulan, tahun);
    }
    return valid;
}

/* I.S. : tgl tanggal valid berformat YYYYMMDD
   F.S. : mengembalikan nomor hari absolut sejak 01-01-0001 (hari ke-1) */
long long konversiKeHari(int tgl) {
    int tahun = tgl / 10000;
    int bulan = (tgl / 100) % 100;
    int hari = tgl % 100;
    long long y = tahun - 1;
    // jumlah hari pada seluruh tahun sebelum 'tahun' (aturan kalender Gregorian)
    long long total = 365 * y + y / 4 - y / 100 + y / 400;
    for (int b = 1; b < bulan; b++) {
        total += jumlahHariDalamBulan(b, tahun);
    }
    total += hari;
    return total;
}

/* I.S. : tglAwal dan tglAkhir tanggal valid berformat YYYYMMDD
   F.S. : mengembalikan jumlah malam menginap (selisih hari), minimal 1 malam */
int hitungSelisihHari(int tglAwal, int tglAkhir) {
    long long selisih = konversiKeHari(tglAkhir) - konversiKeHari(tglAwal);
    if (selisih < 1) {
        selisih = 1;
    }
    return (int)selisih;
}

/* ===================== HELPER RESERVASI ====================== */

/* I.S. : in1 < out1 dan in2 < out2 (format YYYYMMDD)
   F.S. : mengembalikan true jika rentang [in1, out1) beririsan dengan [in2, out2) */
bool isRentangBentrok(int in1, int out1, int in2, int out2) {
    // format YYYYMMDD menjaga urutan kronologis sehingga cukup dibandingkan sebagai int
    return in1 < out2 && in2 < out1;
}

/* I.S. : status terdefinisi
   F.S. : mengembalikan true jika status reservasi masih aktif (bukan "Checked-Out") */
bool isStatusAktif(string status) {
    return status != "Checked-Out";
}

/* I.S. : LR terdefinisi, K alamat kamar, tglIn < tglOut, kodeDikecualikan terdefinisi
   F.S. : mengembalikan true jika K tidak memiliki reservasi aktif (selain kodeDikecualikan)
          yang bentrok dengan rentang [tglIn, tglOut) */
bool isKamarTersediaKecuali(ListReservasi LR, adrKamar K, int tglIn, int tglOut,
                            string kodeDikecualikan) {
    bool tersedia = true;
    adrReservasi R = LR.first;
    while (R != nullptr && tersedia) {
        if (R->pKamar == K && R->info.kodeReservasi != kodeDikecualikan &&
            isStatusAktif(R->info.status) &&
            isRentangBentrok(tglIn, tglOut, R->info.tglCheckIn, R->info.tglCheckOut)) {
            tersedia = false;
        }
        R = R->next;
    }
    return tersedia;
}

/* I.S. : LR terdefinisi, K alamat kamar, tglIn < tglOut
   F.S. : mengembalikan true jika K tidak memiliki reservasi aktif yang bentrok dengan
          rentang [tglIn, tglOut) */
bool isKamarTersedia(ListReservasi LR, adrKamar K, int tglIn, int tglOut) {
    return isKamarTersediaKecuali(LR, K, tglIn, tglOut, "");
}

/* I.S. : LR terdefinisi, K alamat kamar, tglIn < tglOut, kodeDikecualikan terdefinisi
   F.S. : seluruh reservasi aktif milik K (selain kodeDikecualikan) yang bentrok dengan
          [tglIn, tglOut) tercetak */
void tampilkanReservasiBentrok(ListReservasi LR, adrKamar K, int tglIn, int tglOut,
                               string kodeDikecualikan) {
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pKamar == K && R->info.kodeReservasi != kodeDikecualikan &&
            isStatusAktif(R->info.status) &&
            isRentangBentrok(tglIn, tglOut, R->info.tglCheckIn, R->info.tglCheckOut)) {
            cout << "    - " << R->info.kodeReservasi << " oleh " << R->pTamu->info.nama << " ("
                 << formatTanggal(R->info.tglCheckIn) << " s.d. "
                 << formatTanggal(R->info.tglCheckOut) << ", " << R->info.status << ")\n";
        }
        R = R->next;
    }
}

/* I.S. : tipe terdefinisi
   F.S. : mengembalikan tingkat tipe kamar: Standard = 1, Deluxe = 2, Suite = 3, lainnya = 0 */
int levelTipeKamar(string tipe) {
    int level = 0;
    if (tipe == "Standard") {
        level = 1;
    } else if (tipe == "Deluxe") {
        level = 2;
    } else if (tipe == "Suite") {
        level = 3;
    }
    return level;
}

/* I.S. : LK dan LR terdefinisi, K kamar yang diminta (bentrok), tglIn < tglOut
   F.S. : daftar kamar kosong bertipe sama atau satu tingkat di atasnya tercetak;
          mengembalikan saran terbaik (prioritas tipe sama, lalu upgrade) atau nullptr */
adrKamar sarankanKamarAlternatif(ListKamar LK, ListReservasi LR, adrKamar K, int tglIn, int tglOut) {
    int levelDiminta = levelTipeKamar(K->info.tipe);
    adrKamar saranSama = nullptr;
    adrKamar saranUpgrade = nullptr;
    int jumlah = 0;

    cout << "\n  >> SARAN KAMAR ALTERNATIF (tipe sama / upgrade 1 tingkat) <<\n";
    cout << "  " << left << setw(8) << "Kamar" << setw(10) << "Tipe" << setw(8) << "Lantai"
         << setw(16) << "Harga/Malam" << "Keterangan\n";
    cout << "  "; cetakGaris(58, '-');

    adrKamar P = LK.first;
    while (P != nullptr) {
        if (P != K && isKamarTersedia(LR, P, tglIn, tglOut)) {
            int level = levelTipeKamar(P->info.tipe);
            if (level == levelDiminta || level == levelDiminta + 1) {
                string ket = (level == levelDiminta) ? "Tipe sama" : "UPGRADE";
                cout << "  " << left << setw(8) << P->info.nomorKamar << setw(10) << P->info.tipe
                     << setw(8) << P->info.lantai << setw(16) << formatRupiah(P->info.hargaPerMalam)
                     << ket << "\n";
                jumlah++;
                if (level == levelDiminta && saranSama == nullptr) {
                    saranSama = P;
                } else if (level == levelDiminta + 1 && saranUpgrade == nullptr) {
                    saranUpgrade = P;
                }
            }
        }
        P = P->next;
    }
    if (jumlah == 0) {
        cout << "  (tidak ada kamar tipe sama / satu tingkat di atasnya yang kosong)\n";
    }

    adrKamar hasil = saranSama;
    if (hasil == nullptr) {
        hasil = saranUpgrade;
    }
    return hasil;
}

/* I.S. : LR terdefinisi
   F.S. : mengembalikan kode reservasi baru yang belum dipakai (format RSVnnn),
          yaitu angka terbesar yang pernah ada di LR ditambah satu */
string generateKodeReservasi(ListReservasi LR) {
    // cari angka terbesar dari kode berformat RSVnnn agar kode yang dibatalkan tidak dipakai ulang
    int maks = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        string k = R->info.kodeReservasi;
        if (k.length() > 3 && k.substr(0, 3) == "RSV") {
            int nilai = 0;
            bool angkaValid = true;
            int i = 3;
            while (i < (int)k.length() && angkaValid) {
                if (k[i] >= '0' && k[i] <= '9' && nilai < 100000) {
                    nilai = nilai * 10 + (k[i] - '0');
                } else {
                    angkaValid = false;
                }
                i++;
            }
            if (angkaValid && nilai > maks) {
                maks = nilai;
            }
        }
        R = R->next;
    }
    int n = maks + 1;
    string kode = "";
    bool unik = false;
    while (!unik) {
        string angka = to_string(n);
        if (n < 10) {
            angka = "00" + angka;
        } else if (n < 100) {
            angka = "0" + angka;
        }
        kode = "RSV" + angka;
        if (findReservasi(LR, kode) == nullptr) {
            unik = true;
        } else {
            n++;
        }
    }
    return kode;
}

/* ============== FUNGSIONALITAS KHUSUS 1 : RESERVASI ============== */

/* I.S. : LT, LK, LR, root terdefinisi; data input reservasi terdefinisi
   F.S. : jika valid & tidak bentrok, relasi baru tersisip ke LR (insertFirst) dan node baru
          tersisip ke BST, mengembalikan RSV_SUKSES. Jika bentrok, mengembalikan RSV_BENTROK dan
          saran berisi kamar alternatif (atau nullptr). Selain itu mengembalikan kode galat. */
int buatReservasi(ListTamu LT, ListKamar LK, ListReservasi &LR, BinTree &root, string kode,
                  string idTamu, string nomorKamar, int tglIn, int tglOut, adrKamar &saran) {
    int hasil = RSV_SUKSES;
    saran = nullptr;
    adrTamu T = findTamu(LT, idTamu);
    adrKamar K = findKamar(LK, nomorKamar);

    if (T == nullptr) {
        hasil = RSV_TAMU_TIDAK_ADA;
        cout << "  [X] Tamu dengan ID '" << idTamu << "' tidak ditemukan.\n";
    } else if (K == nullptr) {
        hasil = RSV_KAMAR_TIDAK_ADA;
        cout << "  [X] Kamar nomor '" << nomorKamar << "' tidak ditemukan.\n";
    } else if (!isTanggalValid(tglIn) || !isTanggalValid(tglOut) || tglOut <= tglIn) {
        hasil = RSV_TANGGAL_TIDAK_VALID;
        cout << "  [X] Tanggal tidak valid. Pastikan format YYYYMMDD dan check-out > check-in.\n";
    } else if (kode == "" || findReservasi(LR, kode) != nullptr) {
        hasil = RSV_KODE_DUPLIKAT;
        cout << "  [X] Kode reservasi '" << kode << "' kosong atau sudah dipakai.\n";
    } else if (!isKamarTersedia(LR, K, tglIn, tglOut)) {
        hasil = RSV_BENTROK;
        cout << "  [!] BENTROK: kamar " << K->info.nomorKamar << " (" << K->info.tipe
             << ") sudah dipesan pada rentang " << formatTanggal(tglIn) << " s.d. "
             << formatTanggal(tglOut) << ":\n";
        tampilkanReservasiBentrok(LR, K, tglIn, tglOut, "");
        saran = sarankanKamarAlternatif(LK, LR, K, tglIn, tglOut);
    } else {
        // 1) tambah relasi ke MLL (insertFirst)
        InfotypeReservasi data;
        data.kodeReservasi = kode;
        data.tglCheckIn = tglIn;
        data.tglCheckOut = tglOut;
        data.status = "Booked";
        insertFirstReservasi(LR, alokasiReservasi(data, T, K));

        // 2) tambah node jadwal ke BST (key = tglCheckIn)
        InfotypeBST node;
        node.tglCheckIn = tglIn;
        node.kodeReservasi = kode;
        node.idTamu = T->info.idTamu;
        node.nomorKamar = K->info.nomorKamar;
        node.tglCheckOut = tglOut;
        insertBST(root, alokasiNodeBST(node));

        int malam = hitungSelisihHari(tglIn, tglOut);
        cout << "  [OK] Reservasi " << kode << " berhasil dibuat: " << T->info.nama << " -> kamar "
             << K->info.nomorKamar << " (" << K->info.tipe << "), " << malam << " malam, estimasi "
             << formatRupiah((long long)malam * K->info.hargaPerMalam) << ".\n";
    }
    return hasil;
}

/* ========== FUNGSIONALITAS KHUSUS 2 : RENTANG CHECK-IN BST ========== */

/* I.S. : root dan LR terdefinisi, tglAwal <= tglAkhir, jumlah terdefinisi
   F.S. : node BST dengan tglAwal <= key <= tglAkhir tercetak terurut naik (pruned in-order),
          jumlah bertambah sebanyak node yang tercetak */
void telusuriRentangBST(BinTree root, ListReservasi LR, int tglAwal, int tglAkhir, int &jumlah) {
    if (root != nullptr) {
        int key = root->info.tglCheckIn;
        // subtree kiri hanya berisi key < key node -> kunjungi hanya jika masih mungkin >= tglAwal
        if (tglAwal < key) {
            telusuriRentangBST(root->left, LR, tglAwal, tglAkhir, jumlah);
        }
        if (key >= tglAwal && key <= tglAkhir) {
            adrReservasi R = findReservasi(LR, root->info.kodeReservasi);
            string nama = "-";
            string tipe = "-";
            string status = "-";
            if (R != nullptr) {
                nama = R->pTamu->info.nama;
                tipe = R->pKamar->info.tipe;
                status = R->info.status;
            }
            cout << left << setw(12) << formatTanggal(key) << setw(9) << root->info.kodeReservasi
                 << setw(7) << root->info.idTamu << setw(20) << nama << setw(7)
                 << root->info.nomorKamar << setw(10) << tipe << setw(12)
                 << formatTanggal(root->info.tglCheckOut) << setw(12) << status << "\n";
            jumlah++;
        }
        // subtree kanan berisi key >= key node (termasuk kembaran) -> kunjungi jika key <= tglAkhir
        if (key <= tglAkhir) {
            telusuriRentangBST(root->right, LR, tglAwal, tglAkhir, jumlah);
        }
    }
}

/* I.S. : root dan LR terdefinisi, tglAwal dan tglAkhir terdefinisi
   F.S. : seluruh reservasi, tamu, dan kamar yang check-in dalam [tglAwal, tglAkhir]
          tercetak dalam bentuk tabel */
void tampilkanCheckInRentang(BinTree root, ListReservasi LR, int tglAwal, int tglAkhir) {
    if (tglAwal > tglAkhir) {
        int tmp = tglAwal;
        tglAwal = tglAkhir;
        tglAkhir = tmp;
    }
    cout << "\n  Check-in dalam rentang " << formatTanggal(tglAwal) << " s.d. "
         << formatTanggal(tglAkhir) << " (penelusuran BST):\n";
    cetakGaris(89, '-');
    cout << left << setw(12) << "Check-In" << setw(9) << "Kode" << setw(7) << "ID" << setw(20)
         << "Nama Tamu" << setw(7) << "Kamar" << setw(10) << "Tipe" << setw(12) << "Check-Out"
         << setw(12) << "Status" << "\n";
    cetakGaris(89, '-');
    int jumlah = 0;
    telusuriRentangBST(root, LR, tglAwal, tglAkhir, jumlah);
    if (jumlah == 0) {
        cout << "  (tidak ada tamu yang check-in pada rentang tersebut)\n";
    }
    cetakGaris(89, '-');
    cout << "  Total: " << jumlah << " reservasi.\n";
}

/* ================= FUNGSIONALITAS TAMBAHAN : CHECK-IN ================= */

/* I.S. : LR terdefinisi, kode terdefinisi
   F.S. : jika reservasi ditemukan dan berstatus "Booked", status menjadi "Checked-In" dan
          mengembalikan true; selain itu status tetap dan mengembalikan false */
bool prosesCheckIn(ListReservasi &LR, string kode) {
    bool berhasil = false;
    adrReservasi R = findReservasi(LR, kode);
    if (R == nullptr) {
        cout << "  [X] Reservasi '" << kode << "' tidak ditemukan.\n";
    } else if (R->info.status != "Booked") {
        cout << "  [X] Reservasi " << kode << " berstatus " << R->info.status
             << ", tidak dapat check-in.\n";
    } else {
        R->info.status = "Checked-In";
        berhasil = true;
        cout << "  [OK] " << R->pTamu->info.nama << " berhasil check-in ke kamar "
             << R->pKamar->info.nomorKamar << ".\n";
    }
    return berhasil;
}

/* ============ FUNGSIONALITAS TAMBAHAN : UBAH JADWAL (RESCHEDULE) ============ */

/* I.S. : LR dan root terdefinisi, kode terdefinisi, tanggal baru terdefinisi
   F.S. : jika reservasi aktif ditemukan, tanggal valid, dan kamar tidak bentrok pada rentang
          baru: tanggal di MLL diperbarui, node BST lama dihapus lalu disisipkan ulang dengan
          key baru (posisi BST ikut berubah), dan mengembalikan true. Reservasi berstatus
          Checked-In hanya boleh mengubah tanggal check-out. Selain itu mengembalikan false. */
bool ubahJadwalReservasi(ListReservasi &LR, BinTree &root, string kode, int tglInBaru,
                         int tglOutBaru) {
    bool berhasil = false;
    adrReservasi R = findReservasi(LR, kode);
    if (R == nullptr) {
        cout << "  [X] Reservasi '" << kode << "' tidak ditemukan.\n";
    } else if (R->info.status == "Checked-Out") {
        cout << "  [X] Reservasi " << kode << " sudah Checked-Out, jadwal tidak dapat diubah.\n";
    } else if (!isTanggalValid(tglInBaru) || !isTanggalValid(tglOutBaru) ||
               tglOutBaru <= tglInBaru) {
        cout << "  [X] Tanggal tidak valid. Pastikan format YYYYMMDD dan check-out > check-in.\n";
    } else if (R->info.status == "Checked-In" && tglInBaru != R->info.tglCheckIn) {
        cout << "  [X] Tamu sudah Checked-In: hanya tanggal check-out yang dapat diubah"
             << " (check-in tetap " << formatTanggal(R->info.tglCheckIn) << ").\n";
    } else if (!isKamarTersediaKecuali(LR, R->pKamar, tglInBaru, tglOutBaru, kode)) {
        cout << "  [!] BENTROK: kamar " << R->pKamar->info.nomorKamar
             << " sudah dipesan pada rentang baru:\n";
        tampilkanReservasiBentrok(LR, R->pKamar, tglInBaru, tglOutBaru, kode);
    } else {
        int tglInLama = R->info.tglCheckIn;
        int tglOutLama = R->info.tglCheckOut;

        // 1) hapus node lama dari BST (key lama), lalu 2) sisipkan ulang dengan key baru
        InfotypeBST data;
        data.kodeReservasi = kode;
        data.idTamu = R->pTamu->info.idTamu;
        data.nomorKamar = R->pKamar->info.nomorKamar;
        adrNode N = searchBSTKode(root, tglInLama, kode);
        if (N != nullptr) {
            cout << "  - Node BST lama " << tglInLama << " dihapus (kasus: " << kasusHapusBST(N)
                 << ")\n";
            deleteNodeBST(root, tglInLama, kode);
        }
        data.tglCheckIn = tglInBaru;
        data.tglCheckOut = tglOutBaru;
        insertBST(root, alokasiNodeBST(data));
        cout << "  - Node BST baru " << tglInBaru << " disisipkan ulang\n";

        // 3) perbarui data transaksi pada relasi MLL
        R->info.tglCheckIn = tglInBaru;
        R->info.tglCheckOut = tglOutBaru;
        berhasil = true;
        cout << "  [OK] Jadwal " << kode << " diubah: " << formatTanggal(tglInLama) << " s.d. "
             << formatTanggal(tglOutLama) << "  ->  " << formatTanggal(tglInBaru) << " s.d. "
             << formatTanggal(tglOutBaru) << " ("
             << hitungSelisihHari(tglInBaru, tglOutBaru) << " malam).\n";
    }
    return berhasil;
}

/* ============== FUNGSIONALITAS KHUSUS 3 : CHECK-OUT ============== */

/* I.S. : LR terdefinisi, kode terdefinisi
   F.S. : jika reservasi ditemukan dan belum Checked-Out: total biaya dihitung
          (lama malam x harga, diskon 15% bila member), status menjadi "Checked-Out",
          struk tercetak, dan mengembalikan true; selain itu mengembalikan false */
bool prosesCheckOut(ListReservasi &LR, string kode) {
    bool berhasil = false;
    adrReservasi R = findReservasi(LR, kode);
    if (R == nullptr) {
        cout << "  [X] Reservasi '" << kode << "' tidak ditemukan.\n";
    } else if (R->info.status == "Checked-Out") {
        cout << "  [X] Reservasi " << kode << " sudah Checked-Out sebelumnya.\n";
    } else {
        adrTamu T = R->pTamu;
        adrKamar K = R->pKamar;
        int malam = hitungSelisihHari(R->info.tglCheckIn, R->info.tglCheckOut);
        long long harga = K->info.hargaPerMalam;
        long long subtotal = (long long)malam * harga;
        long long diskon = 0;
        if (T->info.statusMember) {
            diskon = subtotal * 15 / 100;   // Fitur Saran 2: diskon member 15%
        }
        long long total = subtotal - diskon;
        string statusLama = R->info.status;
        R->info.status = "Checked-Out";
        berhasil = true;

        cout << "\n";
        cetakGaris(50, '=');
        cout << "              STRUK CHECK-OUT HOTEL\n";
        cetakGaris(50, '=');
        cout << left << setw(18) << " Kode Reservasi" << ": " << R->info.kodeReservasi << "\n";
        cout << left << setw(18) << " Tamu" << ": " << T->info.nama << " (" << T->info.idTamu << ")\n";
        cout << left << setw(18) << " Status Member" << ": "
             << (T->info.statusMember ? "Member" : "Non-Member") << "\n";
        cout << left << setw(18) << " Kamar" << ": " << K->info.nomorKamar << " - " << K->info.tipe
             << " (Lantai " << K->info.lantai << ")\n";
        cout << left << setw(18) << " Check-In" << ": " << formatTanggal(R->info.tglCheckIn) << "\n";
        cout << left << setw(18) << " Check-Out" << ": " << formatTanggal(R->info.tglCheckOut) << "\n";
        cout << left << setw(18) << " Lama Menginap" << ": " << malam << " malam\n";
        cetakGaris(50, '-');
        cout << left << setw(18) << " Harga/Malam" << ": " << right << setw(16)
             << formatRupiah(harga) << "\n";
        cout << left << setw(18) << " Subtotal" << ": " << right << setw(16)
             << formatRupiah(subtotal) << "\n";
        if (T->info.statusMember) {
            cout << left << setw(18) << " Diskon Member 15%" << ": " << right << setw(16)
                 << formatRupiah(-diskon) << "\n";
        } else {
            cout << left << setw(18) << " Diskon" << ": " << right << setw(16) << formatRupiah(0)
                 << "  (bukan member)\n";
        }
        cetakGaris(50, '-');
        cout << left << setw(18) << " TOTAL BAYAR" << ": " << right << setw(16)
             << formatRupiah(total) << "\n";
        cetakGaris(50, '=');
        cout << left << " Status: " << statusLama << " -> " << R->info.status << "\n";
    }
    return berhasil;
}

/* ================ PENGHAPUSAN TERSINKRONISASI ================= */

/* I.S. : LR dan root terdefinisi, kode terdefinisi
   F.S. : jika reservasi ditemukan, node BST dan relasi MLL-nya dihapus (kasus hapus BST
          tercetak) dan mengembalikan true; selain itu mengembalikan false */
bool batalkanReservasi(ListReservasi &LR, BinTree &root, string kode) {
    bool berhasil = false;
    adrReservasi R = findReservasi(LR, kode);
    if (R == nullptr) {
        cout << "  [X] Reservasi '" << kode << "' tidak ditemukan.\n";
    } else {
        int tglIn = R->info.tglCheckIn;
        adrNode N = searchBSTKode(root, tglIn, kode);
        if (N != nullptr) {
            cout << "  - Node BST " << tglIn << " (" << kode << ") kasus hapus: "
                 << kasusHapusBST(N) << "\n";
            deleteNodeBST(root, tglIn, kode);
        }
        deleteReservasi(LR, kode);
        berhasil = true;
        cout << "  [OK] Reservasi " << kode << " dihapus dari MLL dan BST.\n";
    }
    return berhasil;
}

/* I.S. : LT, LR, root terdefinisi, idTamu terdefinisi
   F.S. : jika tamu ditemukan, seluruh node BST reservasinya, seluruh relasinya, dan elemen
          tamu dihapus, lalu mengembalikan true; selain itu mengembalikan false */
bool hapusTamuLengkap(ListTamu &LT, ListReservasi &LR, BinTree &root, string idTamu) {
    bool berhasil = false;
    adrTamu T = findTamu(LT, idTamu);
    if (T == nullptr) {
        cout << "  [X] Tamu '" << idTamu << "' tidak ditemukan.\n";
    } else {
        string nama = T->info.nama;
        int jumlahNode = 0;
        adrReservasi R = LR.first;
        while (R != nullptr) {
            if (R->pTamu == T &&
                deleteNodeBST(root, R->info.tglCheckIn, R->info.kodeReservasi)) {
                jumlahNode++;
            }
            R = R->next;
        }
        int jumlahRelasi = countReservasiByTamu(LR, T);
        deleteTamu(LT, LR, idTamu);
        berhasil = true;
        cout << "  [OK] Tamu " << nama << " (" << idTamu << ") dihapus beserta " << jumlahRelasi
             << " relasi reservasi dan " << jumlahNode << " node BST.\n";
    }
    return berhasil;
}

/* I.S. : LK, LR, root terdefinisi, nomorKamar terdefinisi
   F.S. : jika kamar ditemukan, seluruh node BST reservasinya, seluruh relasinya, dan elemen
          kamar dihapus, lalu mengembalikan true; selain itu mengembalikan false */
bool hapusKamarLengkap(ListKamar &LK, ListReservasi &LR, BinTree &root, string nomorKamar) {
    bool berhasil = false;
    adrKamar K = findKamar(LK, nomorKamar);
    if (K == nullptr) {
        cout << "  [X] Kamar '" << nomorKamar << "' tidak ditemukan.\n";
    } else {
        int jumlahNode = 0;
        adrReservasi R = LR.first;
        while (R != nullptr) {
            if (R->pKamar == K &&
                deleteNodeBST(root, R->info.tglCheckIn, R->info.kodeReservasi)) {
                jumlahNode++;
            }
            R = R->next;
        }
        int jumlahRelasi = countReservasiByKamar(LR, K);
        deleteKamar(LK, LR, nomorKamar);
        berhasil = true;
        cout << "  [OK] Kamar " << nomorKamar << " dihapus beserta " << jumlahRelasi
             << " relasi reservasi dan " << jumlahNode << " node BST.\n";
    }
    return berhasil;
}

/* ============== FUNGSIONALITAS KHUSUS 4 : LAPORAN ============== */

/* I.S. : LR terdefinisi, tipe terdefinisi
   F.S. : mengembalikan jumlah reservasi (semua status) untuk kamar bertipe tersebut */
int hitungReservasiPerTipe(ListReservasi LR, string tipe) {
    int jumlah = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pKamar->info.tipe == tipe) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

/* I.S. : LK dan LR terdefinisi
   F.S. : jumlah pemesanan per tipe kamar tercetak beserta tipe yang paling sering dipesan */
void tampilkanTipeKamarTerlaris(ListKamar LK, ListReservasi LR) {
    cout << "\n  [1] TIPE KAMAR PALING SERING DIPESAN\n";
    cout << "  "; cetakGaris(36, '-');
    cout << "  " << left << setw(14) << "Tipe" << setw(12) << "Jml Kamar" << "Jml Pesan\n";
    cout << "  "; cetakGaris(36, '-');

    string tipeTerlaris = "";
    int maks = 0;
    adrKamar K = LK.first;
    while (K != nullptr) {
        // proses setiap tipe sekali saja (lewati jika tipe sudah muncul di kamar sebelumnya)
        bool sudahDihitung = false;
        adrKamar Q = LK.first;
        while (Q != K && !sudahDihitung) {
            if (Q->info.tipe == K->info.tipe) {
                sudahDihitung = true;
            }
            Q = Q->next;
        }
        if (!sudahDihitung) {
            int jumlahKamar = 0;
            adrKamar S = LK.first;
            while (S != nullptr) {
                if (S->info.tipe == K->info.tipe) {
                    jumlahKamar++;
                }
                S = S->next;
            }
            int jumlahPesan = hitungReservasiPerTipe(LR, K->info.tipe);
            cout << "  " << left << setw(14) << K->info.tipe << setw(12) << jumlahKamar
                 << jumlahPesan << "\n";
            if (jumlahPesan > maks) {
                maks = jumlahPesan;
                tipeTerlaris = K->info.tipe;
            }
        }
        K = K->next;
    }
    cout << "  "; cetakGaris(36, '-');
    if (maks == 0) {
        cout << "  Belum ada data pemesanan.\n";
    } else {
        cout << "  >> Terlaris: " << tipeTerlaris << " (" << maks << " kali dipesan)\n";
    }
}

/* I.S. : LR terdefinisi, T alamat tamu
   F.S. : mengembalikan total malam menginap T dari seluruh reservasinya */
int totalMalamTamu(ListReservasi LR, adrTamu T) {
    int total = 0;
    adrReservasi R = LR.first;
    while (R != nullptr) {
        if (R->pTamu == T) {
            total += hitungSelisihHari(R->info.tglCheckIn, R->info.tglCheckOut);
        }
        R = R->next;
    }
    return total;
}

/* I.S. : LT dan LR terdefinisi
   F.S. : total malam setiap tamu tercetak beserta tamu dengan total malam terbanyak */
void tampilkanTamuMalamTerbanyak(ListTamu LT, ListReservasi LR) {
    cout << "\n  [2] TAMU DENGAN TOTAL MALAM MENGINAP TERBANYAK\n";
    cout << "  "; cetakGaris(56, '-');
    cout << "  " << left << setw(8) << "ID" << setw(22) << "Nama" << setw(14) << "Jml Reservasi"
         << "Total Malam\n";
    cout << "  "; cetakGaris(56, '-');

    adrTamu terbaik = nullptr;
    int maks = 0;
    adrTamu T = LT.first;
    while (T != nullptr) {
        int malam = totalMalamTamu(LR, T);
        cout << "  " << left << setw(8) << T->info.idTamu << setw(22) << T->info.nama << setw(14)
             << countReservasiByTamu(LR, T) << malam << "\n";
        if (malam > maks) {
            maks = malam;
            terbaik = T;
        }
        T = T->next;
    }
    cout << "  "; cetakGaris(56, '-');
    if (terbaik == nullptr) {
        cout << "  Belum ada data menginap.\n";
    } else {
        cout << "  >> Terbanyak: " << terbaik->info.nama << " (" << terbaik->info.idTamu << ") - "
             << maks << " malam\n";
    }
}

/* I.S. : LR terdefinisi, K alamat kamar
   F.S. : mengembalikan true jika K memiliki minimal satu reservasi aktif (bukan Checked-Out) */
bool isKamarTerisiAktif(ListReservasi LR, adrKamar K) {
    bool terisi = false;
    adrReservasi R = LR.first;
    while (R != nullptr && !terisi) {
        if (R->pKamar == K && isStatusAktif(R->info.status)) {
            terisi = true;
        }
        R = R->next;
    }
    return terisi;
}

/* I.S. : LK terdefinisi, batas terdefinisi
   F.S. : mengembalikan nomor lantai terkecil yang > batas; ada = true jika lantai tersebut
          ditemukan, ada = false jika tidak ada lagi */
int cariLantaiBerikutnya(ListKamar LK, int batas, bool &ada) {
    int hasil = 0;
    ada = false;
    adrKamar K = LK.first;
    while (K != nullptr) {
        if (K->info.lantai > batas && (!ada || K->info.lantai < hasil)) {
            hasil = K->info.lantai;
            ada = true;
        }
        K = K->next;
    }
    return hasil;
}

/* I.S. : LK dan LR terdefinisi
   F.S. : persentase okupansi kamar aktif untuk setiap lantai (terurut naik) tercetak
          beserta grafik batang sederhana dan okupansi total hotel */
void laporanOkupansiPerLantai(ListKamar LK, ListReservasi LR) {
    cout << "\n  [3] TINGKAT OKUPANSI KAMAR PER LANTAI (reservasi aktif: Booked/Checked-In)\n";
    cout << "  "; cetakGaris(70, '-');
    cout << "  " << left << setw(8) << "Lantai" << setw(8) << "Total" << setw(8) << "Terisi"
         << setw(10) << "Okupansi" << "Grafik\n";
    cout << "  "; cetakGaris(70, '-');

    int totalHotel = 0;
    int terisiHotel = 0;
    bool ada = false;
    int lantai = cariLantaiBerikutnya(LK, -1000000, ada);
    if (!ada) {
        cout << "  (belum ada data kamar)\n";
    }
    while (ada) {
        int total = 0;
        int terisi = 0;
        adrKamar K = LK.first;
        while (K != nullptr) {
            if (K->info.lantai == lantai) {
                total++;
                if (isKamarTerisiAktif(LR, K)) {
                    terisi++;
                }
            }
            K = K->next;
        }
        double persen = (total > 0) ? (100.0 * terisi / total) : 0.0;
        int panjangBar = (int)(persen / 5.0 + 0.5);   // 20 karakter = 100%
        string bar = "[" + string(panjangBar, '#') + string(20 - panjangBar, '.') + "]";
        cout << "  " << left << setw(8) << lantai << setw(8) << total << setw(8) << terisi
             << right << setw(6) << fixed << setprecision(1) << persen << "%   " << left << bar
             << "\n";
        totalHotel += total;
        terisiHotel += terisi;
        lantai = cariLantaiBerikutnya(LK, lantai, ada);
    }
    cout << "  "; cetakGaris(70, '-');
    double persenHotel = (totalHotel > 0) ? (100.0 * terisiHotel / totalHotel) : 0.0;
    cout << "  >> Okupansi total hotel: " << terisiHotel << "/" << totalHotel << " kamar ("
         << fixed << setprecision(1) << persenHotel << "%)\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}

/* I.S. : LT, LK, LR terdefinisi
   F.S. : laporan statistik lengkap (tipe terlaris, tamu malam terbanyak, okupansi per lantai)
          tercetak */
void laporanStatistikHotel(ListTamu LT, ListKamar LK, ListReservasi LR) {
    cetakGaris(74, '=');
    cout << "                    LAPORAN STATISTIK HOTEL\n";
    cetakGaris(74, '=');
    tampilkanTipeKamarTerlaris(LK, LR);
    tampilkanTamuMalamTerbanyak(LT, LR);
    laporanOkupansiPerLantai(LK, LR);
    cetakGaris(74, '=');
}

/* ======================= PEMBERSIHAN MEMORI ======================= */

/* I.S. : LT, LK, LR, root terdefinisi
   F.S. : seluruh elemen relasi, tamu, kamar, dan node BST didealokasi; semua struktur kosong */
void hapusSemuaData(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root) {
    // relasi dihapus lebih dulu agar tidak ada pointer pTamu/pKamar yang menggantung
    deleteAllReservasi(LR);
    deleteAllTamu(LT);
    deleteAllKamar(LK);
    deleteAllBST(root);
}
