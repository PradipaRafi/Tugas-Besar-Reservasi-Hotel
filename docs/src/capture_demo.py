"""
Merekam sesi terminal ASLI dari hotel_app lalu merendernya menjadi gambar terminal (PNG)
untuk laporan dan presentasi.

Cara kerja: program dijalankan dengan stdin/stdout berupa pipe. Setiap baris input dikirim
SETELAH program diam (menunggu input), dan input tersebut dicatat ke transkrip seolah-olah
diketik pengguna. Hasilnya identik dengan tampilan di terminal interaktif.

Pemakaian (dari root proyek, setelah hotel_app dikompilasi):
    python docs/src/capture_demo.py
Kebutuhan: Pillow  (pip install --user pillow)
Keluaran : docs/assets/*.png, docs/src/captures/*.txt, docs/assets/manifest.json
"""
import json
import os
import subprocess
import sys
import threading
import time

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ASSETS = os.path.join(ROOT, "docs", "assets")
CAPTURES = os.path.join(ROOT, "docs", "src", "captures")
EXE = os.path.join(ROOT, "hotel_app.exe" if os.name == "nt" else "hotel_app")
IN_START, IN_END = "\x01", "\x02"          # penanda teks yang "diketik" pengguna
MENU_RULE = "=" * 60                        # garis kepala menu (tampilkanJudul)


# ----------------------------------------------------------------------------- rekam sesi
def rekam_sesi(inputs, idle=0.18, maks_tunggu=6.0):
    """Jalankan hotel_app, kirim input satu per satu, kembalikan transkrip (str)."""
    p = subprocess.Popen([EXE], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, bufsize=0, cwd=ROOT)
    buf = bytearray()
    status = {"t": time.time(), "n": 0}
    kunci = threading.Lock()

    def pembaca():
        while True:
            data = os.read(p.stdout.fileno(), 4096)
            if not data:
                break
            with kunci:
                buf.extend(data)
                status["t"] = time.time()
                status["n"] += len(data)

    th = threading.Thread(target=pembaca, daemon=True)
    th.start()

    def tunggu_diam(n_awal):
        mulai = time.time()
        while time.time() - mulai < maks_tunggu:
            with kunci:
                ada_baru = status["n"] > n_awal
                diam = time.time() - status["t"] > idle
            if ada_baru and diam:
                return
            time.sleep(0.02)

    segmen = []          # segmen[i] = output program sebelum input ke-i; segmen[-1] = output akhir
    posisi = 0
    tunggu_diam(0)
    for baris in inputs:
        with kunci:
            segmen.append(bytes(buf[posisi:]).decode("utf-8", "replace").replace("\r\n", "\n"))
            posisi = len(buf)
            n_awal = status["n"]
        p.stdin.write((baris + "\n").encode())
        p.stdin.flush()
        tunggu_diam(n_awal)
    p.stdin.close()
    p.wait(timeout=10)
    th.join(timeout=5)
    segmen.append(bytes(buf[posisi:]).decode("utf-8", "replace").replace("\r\n", "\n"))
    return segmen


def transkrip_penuh(segmen, inputs):
    """Gabungkan seluruh segmen + input yang 'diketik' menjadi satu transkrip."""
    teks = ""
    for i, inp in enumerate(inputs):
        teks += segmen[i] + IN_START + inp + IN_END + "\n"
    return teks + segmen[-1]


def ringkas_menu(baris):
    """Blok menu yang muncul ulang di tengah aksi diringkas menjadi satu baris berlabel."""
    hasil, i = [], 0
    while i < len(baris):
        polos = baris[i].replace(IN_START, "").replace(IN_END, "")
        if polos == MENU_RULE and i + 1 < len(baris) and baris[i + 1].startswith("  MENU"):
            judul = baris[i + 1].strip()
            j = i + 2
            while j < len(baris) and not baris[j].startswith("  Pilihan:"):
                j += 1
            if hasil and hasil[-1].strip() == "":
                hasil.pop()
            hasil.append(f"  ~~ {judul} ditampilkan kembali ~~")
            i = j
        else:
            hasil.append(baris[i])
            i += 1
    return hasil


def potong(segmen, inputs, a, b, awal_penuh=False):
    """Teks terminal dari prompt tempat input ke-a diketik hingga output setelah input ke-(b-1).
    Menu yang dicetak ulang setelah aksi terakhir dibuang; menu di tengah diringkas."""
    if awal_penuh:
        teks = segmen[a]
    else:
        teks = segmen[a].rstrip("\n").split("\n")[-1]
    for i in range(a, b):
        teks += IN_START + inputs[i] + IN_END + "\n" + (segmen[i + 1] if i + 1 < b else "")
    akhir = segmen[b]
    k = akhir.find("\n" + MENU_RULE + "\n")
    if k >= 0:
        akhir = akhir[:k]
    teks += akhir
    baris = ringkas_menu(teks.split("\n"))
    while baris and baris[0].strip() == "":
        baris.pop(0)
    while baris and baris[-1].strip() == "":
        baris.pop()
    return "\n".join(baris)


# ----------------------------------------------------------------------------- render PNG
def _font(nama, ukuran):
    kandidat = [os.path.join(os.environ.get("WINDIR", "C:\\Windows"), "Fonts", nama),
                f"/usr/share/fonts/truetype/dejavu/{'DejaVuSansMono.ttf' if 'consola' in nama else 'DejaVuSans.ttf'}"]
    for k in kandidat:
        if os.path.exists(k):
            return ImageFont.truetype(k, ukuran)
    return ImageFont.load_default()


WARNA = {
    "bg": (24, 24, 32), "bar": (44, 44, 56), "teks": (225, 225, 230), "redup": (150, 150, 165),
    "ok": (120, 214, 150), "x": (242, 128, 120), "warn": (245, 205, 110), "input": (120, 205, 245),
    "judul": (215, 175, 95),
}


def warna_baris(polos):
    s = polos.strip()
    if s.startswith("[OK]") or "[PASS]" in s or s.startswith("HASIL:") and " 0 gagal" in s:
        return WARNA["ok"]
    if s.startswith("[X]") or "[FAIL]" in s:
        return WARNA["x"]
    if s.startswith("[!]") or s.startswith(">>") or "BENTROK" in s:
        return WARNA["warn"]
    if s.startswith("MENU") or s.startswith("== ") or "STRUK CHECK-OUT" in s or "LAPORAN STATISTIK" in s:
        return WARNA["judul"]
    return WARNA["teks"]


def bungkus(baris, kolom):
    """Soft-wrap baris yang lebih panjang dari lebar terminal (seperti terminal sungguhan)."""
    hasil = []
    for b in baris:
        if IN_START in b or len(b) <= kolom:
            hasil.append(b)
        else:
            while len(b) > kolom:
                hasil.append(b[:kolom])
                b = b[kolom:]
            hasil.append(b)
    return hasil


def render(teks, judul, path, kolom=92):
    """Semua gambar memakai lebar terminal tetap agar ukuran huruf seragam di laporan/slide."""
    skala = 2
    f = _font("consola.ttf", 13 * skala)
    fb = _font("consolab.ttf", 13 * skala)
    ft = _font("segoeui.ttf", 11 * skala)
    lebar_char = f.getbbox("M")[2]
    tinggi_baris = int(17 * skala)
    baris = bungkus(teks.split("\n"), kolom)
    pad = 14 * skala
    bar = 26 * skala
    W = pad * 2 + kolom * lebar_char
    H = bar + pad * 2 + tinggi_baris * len(baris)
    img = Image.new("RGB", (W, H), WARNA["bg"])
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, W, bar], fill=WARNA["bar"])
    for i, c in enumerate([(237, 106, 94), (245, 191, 79), (98, 197, 84)]):
        cx = pad + i * 18 * skala
        d.ellipse([cx, bar / 2 - 5 * skala, cx + 10 * skala, bar / 2 + 5 * skala], fill=c)
    d.text((pad + 64 * skala, bar / 2), judul, font=ft, fill=WARNA["redup"], anchor="lm")
    y = bar + pad
    for b in baris:
        polos = b.replace(IN_START, "").replace(IN_END, "")
        x = pad
        warna = warna_baris(polos)
        # pecah menjadi segmen: teks biasa & teks input
        sisa = b
        while sisa:
            i0 = sisa.find(IN_START)
            if i0 < 0:
                d.text((x, y), sisa, font=f, fill=warna)
                break
            if i0 > 0:
                d.text((x, y), sisa[:i0], font=f, fill=warna)
                x += lebar_char * i0
            i1 = sisa.find(IN_END, i0)
            isi = sisa[i0 + 1:i1]
            d.text((x, y), isi, font=fb, fill=WARNA["input"])
            x += lebar_char * len(isi)
            sisa = sisa[i1 + 1:]
        y += tinggi_baris
    img.save(path, optimize=True)
    return img.size


# ----------------------------------------------------------------------------- daftar sesi
SESI = {
    "startup":   ["0"],
    "mll_tampil": ["1", "4", "0", "2", "4", "0", "0"],
    "mll_tambah": ["1", "1", "T006", "Lina Wijaya", "Indonesia", "n", "1", "T001", "6", "0",
                   "2", "1", "303", "2", "700000", "3", "7", "0", "0"],
    "mll_cari":   ["1", "3", "T003", "5", "T001", "0", "2", "3", "202", "5", "101", "6", "T001", "202",
                   "6", "T001", "301", "0", "0"],
    "mll_ubah":   ["1", "7", "T004", "Kenji Tanaka Jr", "", "y", "0", "2", "8", "302", "", "1500000", "", "0", "0"],
    "mll_hapus":  ["1", "2", "T003", "4", "0", "2", "2", "101", "7", "0", "0"],
    "bst_trav":   ["4", "1", "2", "3", "0", "0"],
    "bst_stat":   ["4", "5", "6", "20261201", "6", "20261225", "0", "0"],
    "fk2_rentang": ["4", "4", "20261201", "20261205", "4", "20270101", "20270131", "0", "0"],
    "fk1_upgrade": ["3", "1", "T002", "101", "20261202", "20261205", "y",
                    "1", "T004", "301", "20261130", "20261201", "n", "5", "0", "0"],
    "fk1_validasi": ["3", "1", "T999", "101", "20261220", "20261222",
                     "1", "T001", "101", "20261332", "20261210", "20261205", "0", "0"],
    "fk3_checkout": ["3", "2", "RSV004", "3", "RSV001", "3", "RSV002", "3", "RSV001", "0", "0"],
    "fk3_kabisat": ["3", "1", "T005", "302", "20280228", "20280301", "3", "RSV007", "0", "0"],
    "eks_reschedule": ["3", "6", "RSV004", "20261215", "20261218", "6", "RSV002", "20261204", "20261208",
                       "0", "4", "1", "0", "0"],
    "bst_hapus":  ["3", "4", "RSV001", "4", "RSV003", "4", "RSV006", "0", "4", "5", "0", "0"],
    "fk4_laporan": ["5", "4", "0", "0"],
    "validasi":   ["abc", "9", "1", "abc", "0", "0"],
}

# (id, sesi, a, b, awal_penuh, judul jendela)
#   gambar = prompt saat input ke-a diketik s.d. output setelah input ke-(b-1)  (indeks dari 0)
SHOTS = [
    ("01_startup", "startup", 0, 1, True, "Tampilan awal & keluar program"),
    ("02_tamu_kamar", "mll_tampil", 1, 2, False, "Menu 1.4 - Tamu beserta kamarnya"),
    ("03_kamar_tamu", "mll_tampil", 4, 5, False, "Menu 2.4 - Kamar beserta tamunya"),
    ("04_insert_first", "mll_tambah", 1, 9, False, "Menu 1.1 & 1.6 - Tambah tamu (insertFirst)"),
    ("05_insert_last", "mll_tambah", 11, 17, False, "Menu 2.1 & 2.7 - Tambah kamar (insertLast)"),
    ("06_cari_hitung", "mll_cari", 1, 5, False, "Menu 1.3 & 1.5 - Cari tamu & hitung kamar"),
    ("07_relasi", "mll_cari", 7, 17, False, "Menu 2.3, 2.5, 2.6 - Cari kamar, hitung tamu, cek relasi"),
    ("08_ubah", "mll_ubah", 1, 13, False, "Menu 1.7 & 2.8 - Ubah data tamu & kamar"),
    ("09_hapus_parent", "mll_hapus", 1, 4, False, "Menu 1.2 - Hapus tamu beserta relasi"),
    ("10_hapus_child", "mll_hapus", 6, 9, False, "Menu 2.2 - Hapus kamar beserta relasi"),
    ("11_traversal", "bst_trav", 1, 4, False, "Menu 4.1-4.3 - Traversal BST"),
    ("12_statistik", "bst_stat", 1, 2, False, "Menu 4.5 - Statistik & bentuk BST"),
    ("13_cari_key", "bst_stat", 2, 6, False, "Menu 4.6 - Cari berdasarkan key (kembar)"),
    ("14_rentang", "fk2_rentang", 1, 7, False, "Menu 4.4 - Check-in pada rentang tanggal"),
    ("15_bentrok_upgrade", "fk1_upgrade", 1, 7, False, "Menu 3.1 - Bentrok + saran upgrade"),
    ("16_bentrok_tipe_sama", "fk1_upgrade", 7, 13, False, "Menu 3.1 - Bentrok + saran tipe sama"),
    ("17_validasi_reservasi", "fk1_validasi", 1, 12, False, "Menu 3.1 - Validasi reservasi"),
    ("18_checkin", "fk3_checkout", 1, 3, False, "Menu 3.2 - Check-in"),
    ("19_checkout_member", "fk3_checkout", 3, 5, False, "Menu 3.3 - Check-out member (diskon 15%)"),
    ("20_checkout_nonmember", "fk3_checkout", 5, 7, False, "Menu 3.3 - Check-out non-member"),
    ("21_checkout_ganda", "fk3_checkout", 7, 9, False, "Menu 3.3 - Check-out ganda ditolak"),
    ("22_kabisat", "fk3_kabisat", 1, 8, False, "Menu 3.1 & 3.3 - Reservasi melewati 29 Februari 2028"),
    ("23_reschedule", "eks_reschedule", 1, 5, False, "Menu 3.6 - Ubah jadwal (reschedule)"),
    ("24_reschedule_tolak", "eks_reschedule", 5, 9, False, "Menu 3.6 - Reschedule tamu Checked-In"),
    ("25_inorder_setelah", "eks_reschedule", 11, 12, False, "Menu 4.1 - In-order setelah reschedule"),
    ("26_hapus_bst", "bst_hapus", 1, 7, False, "Menu 3.4 - Hapus node BST (3 kasus)"),
    ("27_bst_setelah_hapus", "bst_hapus", 9, 10, False, "Menu 4.5 - BST setelah penghapusan"),
    ("28_laporan", "fk4_laporan", 1, 2, False, "Menu 5.4 - Laporan statistik hotel"),
    ("29_validasi_input", "validasi", 0, 4, False, "Validasi input menu"),
]


def jalankan_runner():
    if os.name == "nt":
        cmd = ["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File",
               os.path.join(ROOT, "tests", "run_e2e.ps1")]
    else:
        cmd = ["bash", os.path.join(ROOT, "tests", "run_e2e.sh")]
    hasil = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    teks = hasil.stdout.replace("\r\n", "\n")
    for kode in ["\x1b[32m", "\x1b[31m", "\x1b[36m", "\x1b[0m"]:
        teks = teks.replace(kode, "")
    return teks.strip()


def main():
    if not os.path.exists(EXE):
        sys.exit("hotel_app belum dikompilasi. Jalankan: g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app")
    os.makedirs(ASSETS, exist_ok=True)
    os.makedirs(CAPTURES, exist_ok=True)
    rekaman = {}
    for nama, inputs in SESI.items():
        seg = rekam_sesi(inputs)
        if len(seg) != len(inputs) + 1:
            sys.exit(f"sesi {nama}: jumlah segmen tidak sesuai")
        rekaman[nama] = seg
        t = transkrip_penuh(seg, inputs)
        with open(os.path.join(CAPTURES, nama + ".txt"), "w", encoding="utf-8") as fh:
            fh.write(t.replace(IN_START, "").replace(IN_END, ""))
        print(f"  sesi {nama:16s}: {len(t.splitlines())} baris")

    manifest = []
    for sid, sesi, a, b, awal_penuh, judul in SHOTS:
        teks = potong(rekaman[sesi], SESI[sesi], a, b, awal_penuh)
        path = os.path.join(ASSETS, f"shot_{sid}.png")
        w, h = render(teks, "hotel_app  -  " + judul, path)
        manifest.append({"id": sid, "file": os.path.relpath(path, ROOT).replace("\\", "/"),
                         "judul": judul, "w": w, "h": h, "baris": len(teks.split("\n")),
                         "teks": teks.replace(IN_START, "").replace(IN_END, "")})
        print(f"  gambar {sid:24s}: {w}x{h}")

    runner = jalankan_runner()
    path = os.path.join(ASSETS, "shot_00_e2e_runner.png")
    w, h = render(runner, "PowerShell  -  tests\\run_e2e.ps1", path)
    manifest.insert(0, {"id": "00_e2e_runner", "file": os.path.relpath(path, ROOT).replace("\\", "/"),
                        "judul": "Runner test end-to-end", "w": w, "h": h,
                        "baris": len(runner.split("\n")), "teks": runner})
    print(f"  gambar 00_e2e_runner          : {w}x{h}")
    with open(os.path.join(ASSETS, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, ensure_ascii=False, indent=1)
    print("selesai:", len(manifest), "gambar")


if __name__ == "__main__":
    main()
