/*
 * Tugas Besar Struktur Data - Topik 13: Reservasi Kamar Hotel
 * Multi Linked List MLL-02 + Binary Search Tree (key: tanggal check-in)
 *
 * Kompilasi: g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app
 */

#include <iostream>
#include <string>
#include <iomanip>
#include "mll_hotel.h"
#include "bst_reservasi.h"
#include "hotel_service.h"

using namespace std;

/* ======================== HELPER INPUT ======================== */

/* I.S. : s terdefinisi
   F.S. : mengembalikan s tanpa BOM UTF-8, spasi, tab, dan carriage return di awal maupun akhir */
string trimString(string s) {
    if (s.length() >= 3 && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF) {
        s = s.substr(3);
    }
    int awal = 0;
    int akhir = (int)s.length() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) {
        awal++;
    }
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) {
        akhir--;
    }
    string hasil = "";
    if (awal <= akhir) {
        hasil = s.substr(awal, akhir - awal + 1);
    }
    return hasil;
}

/* I.S. : s terdefinisi, hasil sembarang
   F.S. : jika s adalah bilangan bulat valid, hasil berisi nilainya dan mengembalikan true;
          selain itu mengembalikan false dan hasil tidak berubah */
bool konversiStringKeInt(string s, int &hasil) {
    string t = trimString(s);
    int panjang = (int)t.length();
    bool ok = panjang > 0;
    bool negatif = false;
    long long nilai = 0;
    int i = 0;
    if (ok && t[0] == '-') {
        negatif = true;
        i = 1;
        ok = panjang > 1;
    }
    while (ok && i < panjang) {
        if (t[i] >= '0' && t[i] <= '9') {
            nilai = nilai * 10 + (t[i] - '0');
            if (nilai > 2147483647LL) {
                ok = false;
            }
            i++;
        } else {
            ok = false;
        }
    }
    if (ok) {
        hasil = (int)(negatif ? -nilai : nilai);
    }
    return ok;
}

/* I.S. : prompt terdefinisi
   F.S. : prompt tercetak; mengembalikan satu baris input (sudah di-trim),
          atau string kosong jika input berakhir (EOF) */
string bacaString(string prompt) {
    cout << prompt;
    string s = "";
    if (!getline(cin, s)) {
        s = "";
        cout << "\n";
    }
    return trimString(s);
}

/* I.S. : prompt terdefinisi
   F.S. : prompt tercetak hingga pengguna memasukkan bilangan bulat valid; mengembalikan
          bilangan tersebut, atau 0 jika input berakhir (EOF) */
int bacaInt(string prompt) {
    int hasil = 0;
    bool valid = false;
    while (!valid) {
        cout << prompt;
        string s = "";
        if (!getline(cin, s)) {
            hasil = 0;
            valid = true;
            cout << "\n";
        } else if (konversiStringKeInt(s, hasil)) {
            valid = true;
        } else {
            cout << "  [!] Input harus berupa bilangan bulat.\n";
        }
    }
    return hasil;
}

/* I.S. : prompt terdefinisi
   F.S. : prompt tercetak hingga pengguna memasukkan tanggal valid (YYYYMMDD); mengembalikan
          tanggal tersebut, atau 0 jika input berakhir (EOF) */
int bacaTanggal(string prompt) {
    int tgl = 0;
    bool selesai = false;
    while (!selesai) {
        tgl = bacaInt(prompt);
        if (isTanggalValid(tgl)) {
            selesai = true;
        } else if (cin.eof()) {
            tgl = 0;
            selesai = true;
        } else {
            cout << "  [!] Tanggal tidak valid. Gunakan format YYYYMMDD, contoh 20261201.\n";
        }
    }
    return tgl;
}

/* I.S. : prompt dan nilaiLama terdefinisi
   F.S. : prompt tercetak hingga input kosong atau bilangan bulat valid; mengembalikan
          nilaiLama jika input kosong/EOF, selain itu mengembalikan bilangan yang diinput */
int bacaIntOpsional(string prompt, int nilaiLama) {
    int hasil = nilaiLama;
    bool selesai = false;
    while (!selesai) {
        string s = bacaString(prompt);
        if (s == "") {
            hasil = nilaiLama;
            selesai = true;
        } else if (konversiStringKeInt(s, hasil)) {
            selesai = true;
        } else {
            cout << "  [!] Input harus berupa bilangan bulat (kosongkan untuk tetap).\n";
        }
    }
    return hasil;
}

/* I.S. : prompt terdefinisi
   F.S. : prompt tercetak; mengembalikan true jika jawaban diawali 'y' atau 'Y' */
bool bacaYaTidak(string prompt) {
    string s = bacaString(prompt);
    return s.length() > 0 && (s[0] == 'y' || s[0] == 'Y');
}

/* I.S. : judul terdefinisi
   F.S. : judul tercetak di dalam kotak sebagai kepala menu */
void tampilkanJudul(string judul) {
    cout << "\n";
    cetakGaris(60, '=');
    cout << "  " << judul << "\n";
    cetakGaris(60, '=');
}

/* ========================= DUMMY DATA ========================= */

/* I.S. : LT terdefinisi
   F.S. : tamu baru dengan data yang diberikan tersisip di awal LT (insertFirst) */
void tambahTamuDummy(ListTamu &LT, string id, string nama, string negara, bool member) {
    InfotypeTamu x;
    x.idTamu = id;
    x.nama = nama;
    x.kewarganegaraan = negara;
    x.statusMember = member;
    insertFirstTamu(LT, alokasiTamu(x));
}

/* I.S. : LK terdefinisi
   F.S. : kamar baru dengan data yang diberikan tersisip di akhir LK (insertLast) */
void tambahKamarDummy(ListKamar &LK, string nomor, string tipe, int harga, int lantai) {
    InfotypeKamar x;
    x.nomorKamar = nomor;
    x.tipe = tipe;
    x.hargaPerMalam = harga;
    x.lantai = lantai;
    insertLastKamar(LK, alokasiKamar(x));
}

/* I.S. : LT, LK, LR, root terdefinisi; tamu idTamu dan kamar nomorKamar sudah ada
   F.S. : relasi reservasi tersisip di awal LR (insertFirst) dan node jadwal tersisip ke BST */
void tambahReservasiDummy(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root,
                          string kode, string idTamu, string nomorKamar, int tglIn, int tglOut,
                          string status) {
    adrTamu T = findTamu(LT, idTamu);
    adrKamar K = findKamar(LK, nomorKamar);
    if (T != nullptr && K != nullptr) {
        InfotypeReservasi r;
        r.kodeReservasi = kode;
        r.tglCheckIn = tglIn;
        r.tglCheckOut = tglOut;
        r.status = status;
        insertFirstReservasi(LR, alokasiReservasi(r, T, K));

        InfotypeBST b;
        b.tglCheckIn = tglIn;
        b.kodeReservasi = kode;
        b.idTamu = idTamu;
        b.nomorKamar = nomorKamar;
        b.tglCheckOut = tglOut;
        insertBST(root, alokasiNodeBST(b));
    }
}

/* I.S. : LT, LK, LR, root terdefinisi dan kosong
   F.S. : terisi 5 tamu (member & non-member), 6 kamar (lantai 1-3; Standard, Deluxe, Suite),
          dan 6 reservasi awal di MLL dan BST (termasuk key kembar 20261201) */
void initDummyData(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root) {
    tambahTamuDummy(LT, "T001", "Andi Pratama", "Indonesia", true);
    tambahTamuDummy(LT, "T002", "Sarah Johnson", "Australia", false);
    tambahTamuDummy(LT, "T003", "Budi Santoso", "Indonesia", true);
    tambahTamuDummy(LT, "T004", "Kenji Tanaka", "Jepang", false);
    tambahTamuDummy(LT, "T005", "Maria Garcia", "Spanyol", true);

    tambahKamarDummy(LK, "101", "Standard", 350000, 1);
    tambahKamarDummy(LK, "102", "Standard", 350000, 1);
    tambahKamarDummy(LK, "201", "Deluxe", 600000, 2);
    tambahKamarDummy(LK, "202", "Deluxe", 650000, 2);
    tambahKamarDummy(LK, "301", "Suite", 1200000, 3);
    tambahKamarDummy(LK, "302", "Suite", 1350000, 3);

    tambahReservasiDummy(LT, LK, LR, root, "RSV001", "T001", "101", 20261201, 20261204, "Booked");
    tambahReservasiDummy(LT, LK, LR, root, "RSV002", "T002", "201", 20261203, 20261206, "Checked-In");
    tambahReservasiDummy(LT, LK, LR, root, "RSV003", "T003", "301", 20261128, 20261202, "Checked-In");
    tambahReservasiDummy(LT, LK, LR, root, "RSV004", "T001", "202", 20261210, 20261212, "Booked");
    tambahReservasiDummy(LT, LK, LR, root, "RSV005", "T004", "102", 20261201, 20261203, "Booked");
    tambahReservasiDummy(LT, LK, LR, root, "RSV006", "T003", "101", 20261120, 20261123, "Checked-Out");
}

/* ===================== MENU 1 : KELOLA TAMU ===================== */

/* I.S. : LT terdefinisi
   F.S. : jika ID belum dipakai, tamu baru dari input pengguna tersisip ke LT (insertFirst) */
void aksiTambahTamu(ListTamu &LT) {
    InfotypeTamu x;
    x.idTamu = bacaString("  ID Tamu (contoh T006)  : ");
    if (x.idTamu == "") {
        cout << "  [X] ID tidak boleh kosong.\n";
    } else if (findTamu(LT, x.idTamu) != nullptr) {
        cout << "  [X] ID " << x.idTamu << " sudah terdaftar.\n";
    } else {
        x.nama = bacaString("  Nama                   : ");
        x.kewarganegaraan = bacaString("  Kewarganegaraan        : ");
        x.statusMember = bacaYaTidak("  Member hotel? (y/n)    : ");
        insertFirstTamu(LT, alokasiTamu(x));
        cout << "  [OK] Tamu " << x.nama << " berhasil ditambahkan (insertFirst).\n";
    }
}

/* I.S. : LT dan LR terdefinisi
   F.S. : data tamu sesuai input ID tercetak beserta jumlah kamar & reservasinya */
void aksiCariTamu(ListTamu LT, ListReservasi LR) {
    string id = bacaString("  ID Tamu yang dicari: ");
    adrTamu T = findTamu(LT, id);
    if (T == nullptr) {
        cout << "  [X] Tamu '" << id << "' tidak ditemukan.\n";
    } else {
        cout << "  [OK] Ditemukan:\n";
        cout << "    ID              : " << T->info.idTamu << "\n";
        cout << "    Nama            : " << T->info.nama << "\n";
        cout << "    Kewarganegaraan : " << T->info.kewarganegaraan << "\n";
        cout << "    Status          : " << (T->info.statusMember ? "Member" : "Non-Member") << "\n";
        cout << "    Jml Reservasi   : " << countReservasiByTamu(LR, T) << "\n";
        cout << "    Jml Kamar Unik  : " << countKamarByTamu(LR, T) << "\n";
    }
}

/* I.S. : LT dan LR terdefinisi
   F.S. : jumlah kamar (child) dan jumlah reservasi milik tamu sesuai input tercetak */
void aksiHitungKamarPerTamu(ListTamu LT, ListReservasi LR) {
    string id = bacaString("  ID Tamu: ");
    adrTamu T = findTamu(LT, id);
    if (T == nullptr) {
        cout << "  [X] Tamu '" << id << "' tidak ditemukan.\n";
    } else {
        cout << "  [OK] " << T->info.nama << " memesan " << countKamarByTamu(LR, T)
             << " kamar berbeda dalam " << countReservasiByTamu(LR, T) << " reservasi.\n";
    }
}

/* I.S. : LT terdefinisi
   F.S. : jika tamu ditemukan, nama/kewarganegaraan/status member diperbarui sesuai input
          (input kosong = data tetap); ID tidak dapat diubah karena menjadi kunci pencarian */
void aksiUbahTamu(ListTamu &LT) {
    string id = bacaString("  ID Tamu yang diubah: ");
    adrTamu T = findTamu(LT, id);
    if (T == nullptr) {
        cout << "  [X] Tamu '" << id << "' tidak ditemukan.\n";
    } else {
        cout << "  (kosongkan input untuk mempertahankan data lama)\n";
        string nama = bacaString("  Nama [" + T->info.nama + "]: ");
        string negara = bacaString("  Kewarganegaraan [" + T->info.kewarganegaraan + "]: ");
        string member = bacaString(string("  Member y/n [") + (T->info.statusMember ? "y" : "n") +
                                   "]: ");
        if (nama != "") {
            T->info.nama = nama;
        }
        if (negara != "") {
            T->info.kewarganegaraan = negara;
        }
        if (member != "") {
            T->info.statusMember = (member[0] == 'y' || member[0] == 'Y');
        }
        cout << "  [OK] Data tamu " << T->info.idTamu << " diperbarui: " << T->info.nama << " | "
             << T->info.kewarganegaraan << " | "
             << (T->info.statusMember ? "Member" : "Non-Member") << "\n";
    }
}

/* I.S. : LT, LR, root terdefinisi
   F.S. : submenu kelola tamu dijalankan hingga pengguna memilih 0 */
void menuKelolaTamu(ListTamu &LT, ListReservasi &LR, BinTree &root) {
    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanJudul("MENU 1 - KELOLA DATA TAMU (Parent)");
        cout << "  1. Tambah Tamu (insertFirst)\n";
        cout << "  2. Hapus Tamu beserta Relasi\n";
        cout << "  3. Cari Tamu\n";
        cout << "  4. Tampilkan Semua Tamu & Kamarnya\n";
        cout << "  5. Hitung Kamar per Tamu\n";
        cout << "  6. Tampilkan Daftar Tamu (tabel)\n";
        cout << "  7. Ubah Data Tamu\n";
        cout << "  0. Kembali\n";
        pilihan = bacaInt("  Pilihan: ");
        if (pilihan == 1) {
            aksiTambahTamu(LT);
        } else if (pilihan == 7) {
            aksiUbahTamu(LT);
        } else if (pilihan == 2) {
            string id = bacaString("  ID Tamu yang dihapus: ");
            hapusTamuLengkap(LT, LR, root, id);
        } else if (pilihan == 3) {
            aksiCariTamu(LT, LR);
        } else if (pilihan == 4) {
            showAllTamuWithKamar(LT, LR);
        } else if (pilihan == 5) {
            aksiHitungKamarPerTamu(LT, LR);
        } else if (pilihan == 6) {
            showAllTamu(LT);
        } else if (pilihan != 0) {
            cout << "  [!] Pilihan tidak tersedia.\n";
        }
    }
}

/* ===================== MENU 2 : KELOLA KAMAR ===================== */

/* I.S. : LK terdefinisi
   F.S. : jika nomor belum dipakai dan data valid, kamar baru tersisip ke LK (insertLast) */
void aksiTambahKamar(ListKamar &LK) {
    InfotypeKamar x;
    x.nomorKamar = bacaString("  Nomor Kamar (contoh 303)          : ");
    if (x.nomorKamar == "") {
        cout << "  [X] Nomor kamar tidak boleh kosong.\n";
    } else if (findKamar(LK, x.nomorKamar) != nullptr) {
        cout << "  [X] Kamar " << x.nomorKamar << " sudah terdaftar.\n";
    } else {
        int t = bacaInt("  Tipe (1=Standard 2=Deluxe 3=Suite) : ");
        if (t == 1) {
            x.tipe = "Standard";
        } else if (t == 2) {
            x.tipe = "Deluxe";
        } else if (t == 3) {
            x.tipe = "Suite";
        } else {
            x.tipe = "";
        }
        if (x.tipe == "") {
            cout << "  [X] Tipe kamar tidak valid.\n";
        } else {
            x.hargaPerMalam = bacaInt("  Harga per malam (Rp)              : ");
            x.lantai = bacaInt("  Lantai                            : ");
            if (x.hargaPerMalam <= 0) {
                cout << "  [X] Harga harus lebih dari 0.\n";
            } else {
                insertLastKamar(LK, alokasiKamar(x));
                cout << "  [OK] Kamar " << x.nomorKamar << " (" << x.tipe
                     << ") berhasil ditambahkan (insertLast).\n";
            }
        }
    }
}

/* I.S. : LK dan LR terdefinisi
   F.S. : data kamar sesuai input nomor tercetak beserta jumlah tamu & reservasinya */
void aksiCariKamar(ListKamar LK, ListReservasi LR) {
    string nomor = bacaString("  Nomor Kamar yang dicari: ");
    adrKamar K = findKamar(LK, nomor);
    if (K == nullptr) {
        cout << "  [X] Kamar '" << nomor << "' tidak ditemukan.\n";
    } else {
        cout << "  [OK] Ditemukan:\n";
        cout << "    Nomor          : " << K->info.nomorKamar << "\n";
        cout << "    Tipe           : " << K->info.tipe << "\n";
        cout << "    Harga/Malam    : " << formatRupiah(K->info.hargaPerMalam) << "\n";
        cout << "    Lantai         : " << K->info.lantai << "\n";
        cout << "    Status Saat Ini: " << (isKamarTerisiAktif(LR, K) ? "Ada reservasi aktif" : "Kosong")
             << "\n";
        cout << "    Jml Reservasi  : " << countReservasiByKamar(LR, K) << "\n";
        cout << "    Jml Tamu Unik  : " << countTamuByKamar(LR, K) << "\n";
    }
}

/* I.S. : LK dan LR terdefinisi
   F.S. : jumlah tamu (parent) dan jumlah reservasi milik kamar sesuai input tercetak */
void aksiHitungTamuPerKamar(ListKamar LK, ListReservasi LR) {
    string nomor = bacaString("  Nomor Kamar: ");
    adrKamar K = findKamar(LK, nomor);
    if (K == nullptr) {
        cout << "  [X] Kamar '" << nomor << "' tidak ditemukan.\n";
    } else {
        cout << "  [OK] Kamar " << nomor << " dipesan oleh " << countTamuByKamar(LR, K)
             << " tamu berbeda dalam " << countReservasiByKamar(LR, K) << " reservasi.\n";
    }
}

/* I.S. : LT, LK, LR terdefinisi
   F.S. : hasil pengecekan relasi antara tamu dan kamar sesuai input tercetak */
void aksiCekRelasi(ListTamu LT, ListKamar LK, ListReservasi LR) {
    string id = bacaString("  ID Tamu    : ");
    string nomor = bacaString("  Nomor Kamar: ");
    adrTamu T = findTamu(LT, id);
    adrKamar K = findKamar(LK, nomor);
    if (T == nullptr || K == nullptr) {
        cout << "  [X] Tamu atau kamar tidak ditemukan.\n";
    } else if (isBerelasi(LR, T, K)) {
        cout << "  [OK] YA - " << T->info.nama << " BERELASI dengan kamar " << nomor << ".\n";
    } else {
        cout << "  [OK] TIDAK - " << T->info.nama << " tidak memiliki reservasi di kamar " << nomor
             << ".\n";
    }
}

/* I.S. : LK terdefinisi
   F.S. : jika kamar ditemukan, tipe/harga/lantai diperbarui sesuai input (input kosong = tetap);
          nomor kamar tidak dapat diubah karena menjadi kunci pencarian */
void aksiUbahKamar(ListKamar &LK) {
    string nomor = bacaString("  Nomor Kamar yang diubah: ");
    adrKamar K = findKamar(LK, nomor);
    if (K == nullptr) {
        cout << "  [X] Kamar '" << nomor << "' tidak ditemukan.\n";
    } else {
        cout << "  (kosongkan input untuk mempertahankan data lama)\n";
        int t = bacaIntOpsional("  Tipe 1=Standard 2=Deluxe 3=Suite [" + K->info.tipe + "]: ", 0);
        int harga = bacaIntOpsional("  Harga per malam [" + to_string(K->info.hargaPerMalam) + "]: ",
                                    K->info.hargaPerMalam);
        int lantai = bacaIntOpsional("  Lantai [" + to_string(K->info.lantai) + "]: ", K->info.lantai);
        if (t == 1) {
            K->info.tipe = "Standard";
        } else if (t == 2) {
            K->info.tipe = "Deluxe";
        } else if (t == 3) {
            K->info.tipe = "Suite";
        }
        if (harga > 0) {
            K->info.hargaPerMalam = harga;
        } else {
            cout << "  [!] Harga harus > 0, harga lama dipertahankan.\n";
        }
        K->info.lantai = lantai;
        cout << "  [OK] Kamar " << K->info.nomorKamar << " diperbarui: " << K->info.tipe << " | "
             << formatRupiah(K->info.hargaPerMalam) << " | Lantai " << K->info.lantai << "\n";
    }
}

/* I.S. : LT, LK, LR, root terdefinisi
   F.S. : submenu kelola kamar dijalankan hingga pengguna memilih 0 */
void menuKelolaKamar(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root) {
    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanJudul("MENU 2 - KELOLA DATA KAMAR (Child)");
        cout << "  1. Tambah Kamar (insertLast)\n";
        cout << "  2. Hapus Kamar beserta Relasi\n";
        cout << "  3. Cari Kamar\n";
        cout << "  4. Tampilkan Semua Kamar & Tamunya\n";
        cout << "  5. Hitung Tamu per Kamar\n";
        cout << "  6. Cek Relasi Tamu-Kamar\n";
        cout << "  7. Tampilkan Daftar Kamar (tabel)\n";
        cout << "  8. Ubah Data Kamar\n";
        cout << "  0. Kembali\n";
        pilihan = bacaInt("  Pilihan: ");
        if (pilihan == 1) {
            aksiTambahKamar(LK);
        } else if (pilihan == 8) {
            aksiUbahKamar(LK);
        } else if (pilihan == 2) {
            string nomor = bacaString("  Nomor Kamar yang dihapus: ");
            hapusKamarLengkap(LK, LR, root, nomor);
        } else if (pilihan == 3) {
            aksiCariKamar(LK, LR);
        } else if (pilihan == 4) {
            showAllKamarWithTamu(LK, LR);
        } else if (pilihan == 5) {
            aksiHitungTamuPerKamar(LK, LR);
        } else if (pilihan == 6) {
            aksiCekRelasi(LT, LK, LR);
        } else if (pilihan == 7) {
            showAllKamar(LK);
        } else if (pilihan != 0) {
            cout << "  [!] Pilihan tidak tersedia.\n";
        }
    }
}

/* ================== MENU 3 : TRANSAKSI RESERVASI ================== */

/* I.S. : LT, LK, LR, root terdefinisi
   F.S. : reservasi baru dibuat bila valid; bila bentrok, saran kamar ditawarkan dan
          reservasi dibuat pada kamar saran jika pengguna menyetujui */
void aksiBuatReservasi(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root) {
    string kode = generateKodeReservasi(LR);
    cout << "  Kode reservasi otomatis : " << kode << "\n";
    string idTamu = bacaString("  ID Tamu                 : ");
    string nomorKamar = bacaString("  Nomor Kamar             : ");
    int tglIn = bacaTanggal("  Tgl Check-In (YYYYMMDD) : ");
    int tglOut = bacaTanggal("  Tgl Check-Out(YYYYMMDD) : ");

    adrKamar saran = nullptr;
    int hasil = buatReservasi(LT, LK, LR, root, kode, idTamu, nomorKamar, tglIn, tglOut, saran);
    if (hasil == RSV_BENTROK && saran != nullptr) {
        string tawaran = "  >> Saran terbaik: kamar " + saran->info.nomorKamar + " (" +
                         saran->info.tipe + "). Pesan kamar ini? (y/n): ";
        if (bacaYaTidak(tawaran)) {
            adrKamar saranLain = nullptr;
            buatReservasi(LT, LK, LR, root, kode, idTamu, saran->info.nomorKamar, tglIn, tglOut,
                          saranLain);
        } else {
            cout << "  Reservasi dibatalkan oleh pengguna.\n";
        }
    } else if (hasil == RSV_BENTROK) {
        cout << "  Reservasi tidak dapat dibuat: tidak ada kamar alternatif.\n";
    }
}

/* I.S. : LR dan root terdefinisi
   F.S. : jadwal reservasi sesuai input kode diubah (MLL & posisi BST diperbarui) bila valid */
void aksiUbahJadwal(ListReservasi &LR, BinTree &root) {
    string kode = bacaString("  Kode Reservasi: ");
    adrReservasi R = findReservasi(LR, kode);
    if (R == nullptr) {
        cout << "  [X] Reservasi '" << kode << "' tidak ditemukan.\n";
    } else {
        cout << "  Jadwal saat ini: " << formatTanggal(R->info.tglCheckIn) << " s.d. "
             << formatTanggal(R->info.tglCheckOut) << " (" << R->info.status << ")\n";
        int tglIn = bacaTanggal("  Check-In baru  (YYYYMMDD): ");
        int tglOut = bacaTanggal("  Check-Out baru (YYYYMMDD): ");
        ubahJadwalReservasi(LR, root, kode, tglIn, tglOut);
    }
}

/* I.S. : LT, LK, LR, root terdefinisi
   F.S. : submenu transaksi reservasi dijalankan hingga pengguna memilih 0 */
void menuTransaksi(ListTamu &LT, ListKamar &LK, ListReservasi &LR, BinTree &root) {
    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanJudul("MENU 3 - TRANSAKSI RESERVASI (Relasi)");
        cout << "  1. Buat Reservasi Baru (cek bentrok + saran upgrade)\n";
        cout << "  2. Proses Check-In\n";
        cout << "  3. Proses Check-Out (+ diskon member 15%)\n";
        cout << "  4. Batalkan / Hapus Reservasi\n";
        cout << "  5. Tampilkan Semua Reservasi\n";
        cout << "  6. Ubah Jadwal Reservasi (reschedule)\n";
        cout << "  0. Kembali\n";
        pilihan = bacaInt("  Pilihan: ");
        if (pilihan == 1) {
            aksiBuatReservasi(LT, LK, LR, root);
        } else if (pilihan == 6) {
            aksiUbahJadwal(LR, root);
        } else if (pilihan == 2) {
            prosesCheckIn(LR, bacaString("  Kode Reservasi: "));
        } else if (pilihan == 3) {
            prosesCheckOut(LR, bacaString("  Kode Reservasi: "));
        } else if (pilihan == 4) {
            batalkanReservasi(LR, root, bacaString("  Kode Reservasi yang dibatalkan: "));
        } else if (pilihan == 5) {
            showAllReservasi(LR);
        } else if (pilihan != 0) {
            cout << "  [!] Pilihan tidak tersedia.\n";
        }
    }
}

/* ================== MENU 4 : JADWAL & PENELUSURAN BST ================== */

/* I.S. : root terdefinisi
   F.S. : tanggal check-in minimum, maksimum, tinggi pohon, jumlah node, dan bentuk pohon
          tercetak */
void aksiStatistikBST(BinTree root) {
    if (isEmptyTree(root)) {
        cout << "  (BST kosong)\n";
    } else {
        adrNode minNode = findMinBST(root);
        adrNode maxNode = findMaxBST(root);
        cout << "  Check-in paling awal (Min) : " << formatTanggal(minNode->info.tglCheckIn) << " ("
             << minNode->info.kodeReservasi << ")\n";
        cout << "  Check-in paling akhir (Max): " << formatTanggal(maxNode->info.tglCheckIn) << " ("
             << maxNode->info.kodeReservasi << ")\n";
        cout << "  Tinggi pohon (level)       : " << heightBST(root) << "\n";
        cout << "  Jumlah node                : " << countNodesBST(root) << "\n";
        cout << "\n  Bentuk pohon (diputar 90 derajat, kanan di atas):\n";
        tampilkanStrukturBST(root, 1);
    }
}

/* I.S. : root terdefinisi
   F.S. : seluruh reservasi dengan tanggal check-in sesuai input tercetak (searchBST) */
void aksiCariTanggalBST(BinTree root) {
    int tgl = bacaTanggal("  Tanggal check-in (YYYYMMDD): ");
    adrNode P = searchBST(root, tgl);
    if (P == nullptr) {
        cout << "  [X] Tidak ada reservasi dengan check-in " << formatTanggal(tgl) << ".\n";
    } else {
        int jumlah = 0;
        printHeaderBST();
        tampilkanByKeyBST(root, tgl, jumlah);
        printFooterBST();
        cout << "  [OK] " << jumlah << " reservasi check-in pada " << formatTanggal(tgl) << ".\n";
    }
}

/* I.S. : LR dan root terdefinisi
   F.S. : submenu jadwal & penelusuran BST dijalankan hingga pengguna memilih 0 */
void menuJadwalBST(ListReservasi &LR, BinTree &root) {
    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanJudul("MENU 4 - JADWAL & PENELUSURAN BST (key: tgl check-in)");
        cout << "  1. Traversal In-Order (terurut tanggal)\n";
        cout << "  2. Traversal Pre-Order\n";
        cout << "  3. Traversal Post-Order\n";
        cout << "  4. Cari Check-In pada Rentang Tanggal\n";
        cout << "  5. Statistik BST (Min, Max, Tinggi, Jumlah Node)\n";
        cout << "  6. Cari Reservasi berdasarkan Tanggal Check-In\n";
        cout << "  0. Kembali\n";
        pilihan = bacaInt("  Pilihan: ");
        if (pilihan == 1) {
            cout << "  In-Order:\n";
            printHeaderBST();
            inOrder(root);
            printFooterBST();
        } else if (pilihan == 2) {
            cout << "  Pre-Order:\n";
            printHeaderBST();
            preOrder(root);
            printFooterBST();
        } else if (pilihan == 3) {
            cout << "  Post-Order:\n";
            printHeaderBST();
            postOrder(root);
            printFooterBST();
        } else if (pilihan == 4) {
            int a = bacaTanggal("  Dari tanggal   (YYYYMMDD): ");
            int b = bacaTanggal("  Sampai tanggal (YYYYMMDD): ");
            tampilkanCheckInRentang(root, LR, a, b);
        } else if (pilihan == 5) {
            aksiStatistikBST(root);
        } else if (pilihan == 6) {
            aksiCariTanggalBST(root);
        } else if (pilihan != 0) {
            cout << "  [!] Pilihan tidak tersedia.\n";
        }
    }
}

/* ================== MENU 5 : LAPORAN & STATISTIK ================== */

/* I.S. : LT, LK, LR terdefinisi
   F.S. : submenu laporan & statistik hotel dijalankan hingga pengguna memilih 0 */
void menuLaporan(ListTamu &LT, ListKamar &LK, ListReservasi &LR) {
    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanJudul("MENU 5 - LAPORAN & STATISTIK HOTEL");
        cout << "  1. Tipe Kamar Terlaris\n";
        cout << "  2. Tamu dengan Total Malam Terbanyak\n";
        cout << "  3. Okupansi Kamar per Lantai\n";
        cout << "  4. Laporan Lengkap\n";
        cout << "  0. Kembali\n";
        pilihan = bacaInt("  Pilihan: ");
        if (pilihan == 1) {
            tampilkanTipeKamarTerlaris(LK, LR);
        } else if (pilihan == 2) {
            tampilkanTamuMalamTerbanyak(LT, LR);
        } else if (pilihan == 3) {
            laporanOkupansiPerLantai(LK, LR);
        } else if (pilihan == 4) {
            laporanStatistikHotel(LT, LK, LR);
        } else if (pilihan != 0) {
            cout << "  [!] Pilihan tidak tersedia.\n";
        }
    }
}

/* ============================ MAIN ============================ */

/* I.S. : -
   F.S. : seluruh struktur data dibuat & diisi data dummy, menu utama dijalankan hingga
          pengguna memilih 0, program berakhir */
int main() {
    ListTamu LT;
    ListKamar LK;
    ListReservasi LR;
    BinTree root;

    createListTamu(LT);
    createListKamar(LK);
    createListReservasi(LR);
    createTree(root);
    initDummyData(LT, LK, LR, root);

    cout << "\n";
    cetakGaris(60, '*');
    cout << "   SISTEM RESERVASI KAMAR HOTEL  -  Tubes Struktur Data\n";
    cout << "   Topik 13 | MLL-02 (Tamu-Reservasi-Kamar) + BST Check-In\n";
    cetakGaris(60, '*');
    cout << "   Data awal: 5 tamu, 6 kamar, 6 reservasi telah dimuat.\n";

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanJudul("MENU UTAMA");
        cout << "  1. Kelola Data Tamu\n";
        cout << "  2. Kelola Data Kamar\n";
        cout << "  3. Transaksi Reservasi\n";
        cout << "  4. Jadwal & Penelusuran BST\n";
        cout << "  5. Laporan & Statistik Hotel\n";
        cout << "  0. Keluar Program\n";
        pilihan = bacaInt("  Pilihan: ");
        if (pilihan == 1) {
            menuKelolaTamu(LT, LR, root);
        } else if (pilihan == 2) {
            menuKelolaKamar(LT, LK, LR, root);
        } else if (pilihan == 3) {
            menuTransaksi(LT, LK, LR, root);
        } else if (pilihan == 4) {
            menuJadwalBST(LR, root);
        } else if (pilihan == 5) {
            menuLaporan(LT, LK, LR);
        } else if (pilihan != 0) {
            cout << "  [!] Pilihan tidak tersedia.\n";
        }
    }
    hapusSemuaData(LT, LK, LR, root);
    cout << "\n  Seluruh memori MLL & BST telah dibebaskan.\n";
    cout << "  Terima kasih telah menggunakan Sistem Reservasi Hotel.\n";
    return 0;
}
