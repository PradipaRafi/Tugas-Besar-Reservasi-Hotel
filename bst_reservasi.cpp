#include "bst_reservasi.h"
#include "mll_hotel.h"   // formatTanggal & cetakGaris untuk tampilan

/* I.S. : root sembarang
   F.S. : root terdefinisi sebagai pohon kosong (root = nullptr) */
void createTree(BinTree &root) {
    root = nullptr;
}

/* I.S. : root terdefinisi
   F.S. : mengembalikan true jika pohon kosong */
bool isEmptyTree(BinTree root) {
    return root == nullptr;
}

/* I.S. : x berisi data jadwal reservasi yang valid
   F.S. : mengembalikan alamat node baru berisi x dengan left = right = nullptr */
adrNode alokasiNodeBST(InfotypeBST x) {
    adrNode P = new NodeBST;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

/* I.S. : root terdefinisi (mungkin kosong), P node baru
   F.S. : P tersisip pada posisi yang benar berdasarkan tglCheckIn;
          key kembar (>=) ditempatkan di subtree kanan */
void insertBST(BinTree &root, adrNode P) {
    if (root == nullptr) {
        root = P;
    } else if (P->info.tglCheckIn < root->info.tglCheckIn) {
        insertBST(root->left, P);
    } else {
        // P->info.tglCheckIn >= root->info.tglCheckIn  -> subtree kanan (aturan key kembar)
        insertBST(root->right, P);
    }
}

/* I.S. : root terdefinisi, tglCheckIn terdefinisi
   F.S. : mengembalikan alamat node pertama (paling dekat root) dengan key tglCheckIn,
          atau nullptr jika tidak ada */
adrNode searchBST(BinTree root, int tglCheckIn) {
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (tglCheckIn == root->info.tglCheckIn) {
            hasil = root;
        } else if (tglCheckIn < root->info.tglCheckIn) {
            hasil = searchBST(root->left, tglCheckIn);
        } else {
            hasil = searchBST(root->right, tglCheckIn);
        }
    }
    return hasil;
}

/* I.S. : root terdefinisi, tglCheckIn dan kodeReservasi terdefinisi
   F.S. : mengembalikan alamat node dengan key tglCheckIn DAN kodeReservasi tersebut,
          atau nullptr jika tidak ada */
adrNode searchBSTKode(BinTree root, int tglCheckIn, string kodeReservasi) {
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (tglCheckIn < root->info.tglCheckIn) {
            hasil = searchBSTKode(root->left, tglCheckIn, kodeReservasi);
        } else if (tglCheckIn == root->info.tglCheckIn &&
                   root->info.kodeReservasi == kodeReservasi) {
            hasil = root;
        } else {
            // key lebih besar, ATAU key sama tetapi kode berbeda (kembaran ada di kanan)
            hasil = searchBSTKode(root->right, tglCheckIn, kodeReservasi);
        }
    }
    return hasil;
}

/* I.S. : root terdefinisi, jumlah terdefinisi
   F.S. : seluruh node dengan key == tglCheckIn tercetak sebagai baris tabel,
          jumlah bertambah sebanyak node yang tercetak */
void tampilkanByKeyBST(BinTree root, int tglCheckIn, int &jumlah) {
    if (root != nullptr) {
        if (tglCheckIn < root->info.tglCheckIn) {
            tampilkanByKeyBST(root->left, tglCheckIn, jumlah);
        } else {
            if (tglCheckIn == root->info.tglCheckIn) {
                printNodeBST(root);
                jumlah++;
            }
            tampilkanByKeyBST(root->right, tglCheckIn, jumlah);
        }
    }
}

/* I.S. : P menunjuk sebuah node (bukan nullptr)
   F.S. : mengembalikan jenis kasus penghapusan P: "Daun", "Satu Anak", atau "Dua Anak" */
string kasusHapusBST(adrNode P) {
    string kasus = "Dua Anak";
    if (P->left == nullptr && P->right == nullptr) {
        kasus = "Daun";
    } else if (P->left == nullptr || P->right == nullptr) {
        kasus = "Satu Anak";
    }
    return kasus;
}

/* I.S. : root terdefinisi, tglCheckIn dan kodeReservasi terdefinisi
   F.S. : jika node (tglCheckIn, kodeReservasi) ada, node tersebut dihapus dengan menangani
          kasus daun, satu anak, dan dua anak (memakai inorder successor), lalu mengembalikan
          true; jika tidak ada, pohon tetap dan mengembalikan false */
bool deleteNodeBST(BinTree &root, int tglCheckIn, string kodeReservasi) {
    bool berhasil = false;
    if (root != nullptr) {
        if (tglCheckIn < root->info.tglCheckIn) {
            berhasil = deleteNodeBST(root->left, tglCheckIn, kodeReservasi);
        } else if (tglCheckIn > root->info.tglCheckIn ||
                   root->info.kodeReservasi != kodeReservasi) {
            berhasil = deleteNodeBST(root->right, tglCheckIn, kodeReservasi);
        } else {
            adrNode hapus = root;
            if (root->left == nullptr && root->right == nullptr) {
                // Kasus 1: node daun
                root = nullptr;
                delete hapus;
            } else if (root->left == nullptr) {
                // Kasus 2a: hanya punya anak kanan
                root = root->right;
                delete hapus;
            } else if (root->right == nullptr) {
                // Kasus 2b: hanya punya anak kiri
                root = root->left;
                delete hapus;
            } else {
                // Kasus 3: dua anak -> salin inorder successor (min subtree kanan),
                // lalu hapus successor dari subtree kanan
                adrNode succ = findMinBST(root->right);
                InfotypeBST dataSucc = succ->info;
                root->info = dataSucc;
                deleteNodeBST(root->right, dataSucc.tglCheckIn, dataSucc.kodeReservasi);
            }
            berhasil = true;
        }
    }
    return berhasil;
}

/* I.S. : root terdefinisi (mungkin kosong)
   F.S. : seluruh node didealokasi secara post-order; root = nullptr */
void deleteAllBST(BinTree &root) {
    if (root != nullptr) {
        deleteAllBST(root->left);
        deleteAllBST(root->right);
        delete root;
        root = nullptr;
    }
}

/* I.S. : -
   F.S. : header tabel jadwal reservasi tercetak */
void printHeaderBST() {
    cetakGaris(66, '-');
    cout << left << setw(14) << "Check-In" << setw(12) << "Kode" << setw(10) << "ID Tamu"
         << setw(10) << "Kamar" << setw(14) << "Check-Out" << "Key" << "\n";
    cetakGaris(66, '-');
}

/* I.S. : P menunjuk sebuah node (bukan nullptr)
   F.S. : data node P tercetak sebagai satu baris tabel */
void printNodeBST(adrNode P) {
    cout << left << setw(14) << formatTanggal(P->info.tglCheckIn) << setw(12)
         << P->info.kodeReservasi << setw(10) << P->info.idTamu << setw(10) << P->info.nomorKamar
         << setw(14) << formatTanggal(P->info.tglCheckOut) << P->info.tglCheckIn << "\n";
}

/* I.S. : -
   F.S. : garis penutup tabel jadwal reservasi tercetak */
void printFooterBST() {
    cetakGaris(66, '-');
}

/* I.S. : root terdefinisi
   F.S. : seluruh node tercetak dengan urutan in-order (kiri - akar - kanan),
          yaitu terurut naik berdasarkan tanggal check-in */
void inOrder(BinTree root) {
    if (root != nullptr) {
        inOrder(root->left);
        printNodeBST(root);
        inOrder(root->right);
    }
}

/* I.S. : root terdefinisi
   F.S. : seluruh node tercetak dengan urutan pre-order (akar - kiri - kanan) */
void preOrder(BinTree root) {
    if (root != nullptr) {
        printNodeBST(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

/* I.S. : root terdefinisi
   F.S. : seluruh node tercetak dengan urutan post-order (kiri - kanan - akar) */
void postOrder(BinTree root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        printNodeBST(root);
    }
}

/* I.S. : root terdefinisi, level >= 0
   F.S. : bentuk pohon tercetak menyamping (subtree kanan di atas, subtree kiri di bawah) */
void tampilkanStrukturBST(BinTree root, int level) {
    if (root != nullptr) {
        tampilkanStrukturBST(root->right, level + 1);
        for (int i = 0; i < level; i++) {
            cout << "                    ";
        }
        cout << root->info.tglCheckIn << " (" << root->info.kodeReservasi << ")\n";
        tampilkanStrukturBST(root->left, level + 1);
    }
}

/* I.S. : root terdefinisi
   F.S. : mengembalikan node dengan tanggal check-in paling awal, atau nullptr jika kosong */
adrNode findMinBST(BinTree root) {
    adrNode P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

/* I.S. : root terdefinisi
   F.S. : mengembalikan node dengan tanggal check-in paling akhir, atau nullptr jika kosong */
adrNode findMaxBST(BinTree root) {
    adrNode P = root;
    if (P != nullptr) {
        while (P->right != nullptr) {
            P = P->right;
        }
    }
    return P;
}

/* I.S. : root terdefinisi
   F.S. : mengembalikan tinggi pohon dalam jumlah level (pohon kosong = 0, satu node = 1) */
int heightBST(BinTree root) {
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = heightBST(root->left);
        int kanan = heightBST(root->right);
        tinggi = 1 + (kiri > kanan ? kiri : kanan);
    }
    return tinggi;
}

/* I.S. : root terdefinisi
   F.S. : mengembalikan jumlah seluruh node pada pohon */
int countNodesBST(BinTree root) {
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return jumlah;
}
