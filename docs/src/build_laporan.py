"""
Generator Laporan Tugas Besar (PDF) - Topik 13 Reservasi Kamar Hotel.

Urutan pemakaian (dari root proyek):
    g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app
    python docs/src/capture_demo.py      # rekam sesi terminal asli + jalankan test E2E
    python docs/src/build_laporan.py     # susun PDF ke docs/
Data kelompok (nama, NIM, dosen, repo) diambil dari docs/src/kelompok.json.
Kebutuhan: reportlab, Pillow   (pip install --user reportlab pillow)
"""
import json
import os
import re

from reportlab.graphics.shapes import Drawing, Line, Polygon, Rect, String
from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER, TA_JUSTIFY, TA_LEFT
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.units import cm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import (BaseDocTemplate, CondPageBreak, Frame, Image, KeepTogether,
                                NextPageTemplate, PageBreak, PageTemplate, Paragraph,
                                Preformatted, Spacer, Table, TableStyle)
from reportlab.platypus.tableofcontents import TableOfContents

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DOCS = os.path.join(ROOT, "docs")
OUT = os.path.join(DOCS, "Laporan_Tubes_Topik13_Reservasi_Hotel.pdf")

# ------------------------------------------------------------------ data
with open(os.path.join(DOCS, "src", "kelompok.json"), encoding="utf-8") as fh:
    KEL = json.load(fh)
with open(os.path.join(DOCS, "assets", "manifest.json"), encoding="utf-8") as fh:
    SHOTS = {m["id"]: m for m in json.load(fh)}

RUNNER = SHOTS["00_e2e_runner"]["teks"]
STATUS_E2E = {nomor: status for status, nomor in re.findall(r"\[(PASS|FAIL)\] (\d\d)_", RUNNER)}
STATUS_LAIN = {
    "build": "PASS" if "[PASS] g++" in RUNNER else "FAIL",
    "statis": "PASS" if "[PASS] include" in RUNNER else "FAIL",
    "audit": "PASS" if "[PASS] audit_kode" in RUNNER else "FAIL",
}
m_hasil = re.search(r"HASIL: (\d+) lulus, (\d+) gagal", RUNNER)
JUMLAH_LULUS, JUMLAH_GAGAL = (int(m_hasil.group(1)), int(m_hasil.group(2))) if m_hasil else (0, 0)

# ------------------------------------------------------------------ font & warna
FONTDIR = os.path.join(os.environ.get("WINDIR", "C:\\Windows"), "Fonts")


def daftar_font():
    pasangan = {"Body": "calibri.ttf", "Body-B": "calibrib.ttf", "Body-I": "calibrii.ttf",
                "Body-BI": "calibriz.ttf", "Head": "cambriab.ttf", "Mono": "consola.ttf",
                "Mono-B": "consolab.ttf"}
    ok = all(os.path.exists(os.path.join(FONTDIR, f)) for f in pasangan.values())
    if not ok:
        return ("Helvetica", "Helvetica-Bold", "Helvetica-Oblique", "Times-Bold", "Courier")
    for nama, f in pasangan.items():
        pdfmetrics.registerFont(TTFont(nama, os.path.join(FONTDIR, f)))
    pdfmetrics.registerFontFamily("Body", normal="Body", bold="Body-B", italic="Body-I", boldItalic="Body-BI")
    pdfmetrics.registerFontFamily("Mono", normal="Mono", bold="Mono-B", italic="Mono", boldItalic="Mono-B")
    return ("Body", "Body-B", "Body-I", "Head", "Mono")


F_BODY, F_BOLD, F_ITAL, F_HEAD, F_MONO = daftar_font()
WINE = colors.HexColor("#5B2333")
GOLD = colors.HexColor("#B8892F")
TINT = colors.HexColor("#F7EFF2")
GOLD_TINT = colors.HexColor("#FBF3E1")
GRAY = colors.HexColor("#5F5F6B")
LINE = colors.HexColor("#D9CED3")
OKC = colors.HexColor("#1E7B45")
BADC = colors.HexColor("#B3261E")

PAGE_W, PAGE_H = A4
ML, MR, MT, MB = 3.0 * cm, 2.5 * cm, 2.6 * cm, 2.4 * cm
TW = PAGE_W - ML - MR                      # lebar teks

# ------------------------------------------------------------------ gaya
S = {}
S["body"] = ParagraphStyle("body", fontName=F_BODY, fontSize=11, leading=15.5, alignment=TA_JUSTIFY,
                           spaceAfter=6)
S["bodyL"] = ParagraphStyle("bodyL", parent=S["body"], alignment=TA_LEFT)
S["bullet"] = ParagraphStyle("bullet", parent=S["body"], leftIndent=16, bulletIndent=4, spaceAfter=3)
S["H1"] = ParagraphStyle("H1", fontName=F_HEAD, fontSize=17, leading=22, textColor=WINE,
                         spaceBefore=4, spaceAfter=12, alignment=TA_LEFT)
S["H1n"] = ParagraphStyle("H1n", parent=S["H1"])      # judul tanpa entri daftar isi
S["H2"] = ParagraphStyle("H2", fontName=F_HEAD, fontSize=13, leading=17, textColor=WINE,
                         spaceBefore=12, spaceAfter=6)
S["H3"] = ParagraphStyle("H3", fontName=F_BOLD, fontSize=11.5, leading=15, textColor=colors.black,
                         spaceBefore=8, spaceAfter=4)
S["cap"] = ParagraphStyle("cap", fontName=F_ITAL, fontSize=9.5, leading=12, textColor=GRAY,
                          alignment=TA_CENTER, spaceBefore=3, spaceAfter=10)
S["cell"] = ParagraphStyle("cell", fontName=F_BODY, fontSize=9, leading=11.5)
S["cellB"] = ParagraphStyle("cellB", parent=S["cell"], fontName=F_BOLD)
S["cellH"] = ParagraphStyle("cellH", parent=S["cell"], fontName=F_BOLD, textColor=colors.white)
S["cellM"] = ParagraphStyle("cellM", parent=S["cell"], fontName=F_MONO, fontSize=8.2, leading=10.5)
S["code"] = ParagraphStyle("code", fontName=F_MONO, fontSize=8.3, leading=10.6)
S["toc0"] = ParagraphStyle("toc0", fontName=F_BOLD, fontSize=11, leading=16, leftIndent=0)
S["toc1"] = ParagraphStyle("toc1", fontName=F_BODY, fontSize=10.5, leading=14, leftIndent=18)
S["coverT"] = ParagraphStyle("coverT", fontName=F_HEAD, fontSize=24, leading=30, textColor=WINE,
                             alignment=TA_CENTER)
S["coverS"] = ParagraphStyle("coverS", fontName=F_BODY, fontSize=13, leading=18, alignment=TA_CENTER)
S["coverK"] = ParagraphStyle("coverK", fontName=F_BOLD, fontSize=12, leading=16, alignment=TA_CENTER)
S["note"] = ParagraphStyle("note", parent=S["body"], fontSize=10, leading=13.5, textColor=colors.HexColor("#3A3A44"))


def esc(t):
    return t.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def P(t, st="body"):
    return Paragraph(t, S[st])


def bullets(items, st="bullet"):
    return [Paragraph(t, S[st], bulletText="\u2022") for t in items]


def code(teks, judul=None):
    pre = Preformatted(teks, S["code"])
    data = [[pre]]
    t = Table(data, colWidths=[TW])
    t.setStyle(TableStyle([("BACKGROUND", (0, 0), (-1, -1), colors.HexColor("#F6F4F7")),
                           ("BOX", (0, 0), (-1, -1), 0.5, LINE),
                           ("LEFTPADDING", (0, 0), (-1, -1), 8), ("RIGHTPADDING", (0, 0), (-1, -1), 8),
                           ("TOPPADDING", (0, 0), (-1, -1), 6), ("BOTTOMPADDING", (0, 0), (-1, -1), 6)]))
    return t


def tabel(header, rows, lebar, st_kolom=None, zebra=True, status_col=None):
    st_kolom = st_kolom or ["cell"] * len(header)
    data = [[Paragraph(h, S["cellH"]) for h in header]]
    for r in rows:
        baris = []
        for i, c in enumerate(r):
            gaya = S[st_kolom[i]]
            if status_col is not None and i == status_col:
                warna = "#1E7B45" if c == "PASS" else "#B3261E"
                baris.append(Paragraph(f'<font color="{warna}"><b>{c}</b></font>', gaya))
            else:
                baris.append(Paragraph(c, gaya))
        data.append(baris)
    t = Table(data, colWidths=[w * TW for w in lebar], repeatRows=1)
    gaya = [("BACKGROUND", (0, 0), (-1, 0), WINE),
            ("VALIGN", (0, 0), (-1, -1), "TOP"),
            ("GRID", (0, 0), (-1, -1), 0.4, LINE),
            ("LEFTPADDING", (0, 0), (-1, -1), 4), ("RIGHTPADDING", (0, 0), (-1, -1), 4),
            ("TOPPADDING", (0, 0), (-1, -1), 3), ("BOTTOMPADDING", (0, 0), (-1, -1), 3)]
    if zebra:
        for i in range(1, len(data)):
            if i % 2 == 0:
                gaya.append(("BACKGROUND", (0, i), (-1, i), TINT))
    t.setStyle(TableStyle(gaya))
    return t


NOMOR = {"gambar": 0, "tabel": 0}


def caption(jenis, teks):
    NOMOR[jenis] += 1
    label = "Gambar" if jenis == "gambar" else "Tabel"
    return P(f"{label} {NOMOR[jenis]}. {teks}", "cap")


def shot(sid, teks_caption, maks_h=560):
    m = SHOTS[sid]
    w_px, h_px = m["w"], m["h"]
    skala = min(TW / w_px, maks_h / h_px)
    img = Image(os.path.join(ROOT, m["file"]), width=w_px * skala, height=h_px * skala)
    return KeepTogether([img, caption("gambar", teks_caption)])


# ------------------------------------------------------------------ diagram
def panah(d, x1, y1, x2, y2, warna, lebar=0.9):
    d.add(Line(x1, y1, x2, y2, strokeColor=warna, strokeWidth=lebar))
    import math
    a = math.atan2(y2 - y1, x2 - x1)
    p = 5
    d.add(Polygon([x2, y2, x2 - p * math.cos(a - 0.4), y2 - p * math.sin(a - 0.4),
                   x2 - p * math.cos(a + 0.4), y2 - p * math.sin(a + 0.4)],
                  fillColor=warna, strokeColor=warna, strokeWidth=0.3))


def kotak(d, x, y, w, h, teks, isi, garis, warna_teks=colors.black, ukuran=8, sub=None):
    d.add(Rect(x, y, w, h, rx=3, ry=3, fillColor=isi, strokeColor=garis, strokeWidth=0.8))
    if sub:
        d.add(String(x + w / 2, y + h / 2 + 1.5, teks, fontName=F_BOLD, fontSize=ukuran,
                     fillColor=warna_teks, textAnchor="middle"))
        d.add(String(x + w / 2, y + h / 2 - 8, sub, fontName=F_BODY, fontSize=ukuran - 1,
                     fillColor=warna_teks, textAnchor="middle"))
    else:
        d.add(String(x + w / 2, y + h / 2 - 3, teks, fontName=F_BOLD, fontSize=ukuran,
                     fillColor=warna_teks, textAnchor="middle"))


def gambar_mll():
    H = 250
    d = Drawing(TW, H)
    bw, bh = 46, 22
    x0 = 92
    step = (TW - x0 - bw) / 5
    parent = ["T005", "T004", "T003", "T002", "T001"]
    relasi = [("RSV006", "T003", "101"), ("RSV005", "T004", "102"), ("RSV004", "T001", "202"),
              ("RSV003", "T003", "301"), ("RSV002", "T002", "201"), ("RSV001", "T001", "101")]
    child = ["101", "102", "201", "202", "301", "302"]
    y_p, y_r, y_c = 205, 112, 20
    pos_p = {n: (x0 + i * step, y_p) for i, n in enumerate(parent)}
    pos_c = {n: (x0 + i * step, y_c) for i, n in enumerate(child)}
    pos_r = {r[0]: (x0 + i * step, y_r) for i, r in enumerate(relasi)}
    # garis relasi dulu (di bawah kotak)
    for kode, t, k in relasi:
        xr, yr = pos_r[kode]
        xp, yp = pos_p[t]
        xc, yc = pos_c[k]
        panah(d, xr + bw / 2 - 6, yr + bh, xp + bw / 2 - 4, yp, WINE, 0.7)
        panah(d, xr + bw / 2 + 6, yr, xc + bw / 2 + 4, yc + bh, GOLD, 0.7)
    for lbl, y, sub in [("ListTamu", y_p, "Parent - insertFirst"), ("ListReservasi", y_r, "Relasi - insertFirst"),
                        ("ListKamar", y_c, "Child - insertLast")]:
        d.add(String(0, y + 12, lbl, fontName=F_BOLD, fontSize=9, fillColor=WINE))
        d.add(String(0, y + 1, sub, fontName=F_BODY, fontSize=7.5, fillColor=GRAY))
    for baris, pos, isi in [(parent, pos_p, TINT), ([r[0] for r in relasi], pos_r, colors.white),
                            (child, pos_c, GOLD_TINT)]:
        for i, n in enumerate(baris):
            x, y = pos[n]
            kotak(d, x, y, bw, bh, n, isi, WINE if isi is TINT else (GOLD if isi is GOLD_TINT else GRAY))
            if i < len(baris) - 1:
                panah(d, x + bw, y + bh / 2, pos[baris[i + 1]][0], y + bh / 2, GRAY, 0.6)
    d.add(String(x0, H - 12, "pTamu (relasi \u2192 parent)", fontName=F_BODY, fontSize=8, fillColor=WINE))
    d.add(String(x0 + 150, H - 12, "pKamar (relasi \u2192 child)", fontName=F_BODY, fontSize=8, fillColor=GOLD))
    d.add(String(x0 + 300, H - 12, "next", fontName=F_BODY, fontSize=8, fillColor=GRAY))
    return d


def gambar_bst(pohon, judul, sorot=(), lebar=TW, tinggi=165):
    """pohon = (key, kode, kiri, kanan); posisi x berdasarkan urutan in-order."""
    urut = []

    def inorder(n, depth):
        if n:
            inorder(n[2], depth + 1)
            urut.append((n, depth))
            inorder(n[3], depth + 1)
    inorder(pohon, 0)
    bw, bh = 56, 28
    m = 6
    step = (lebar - 2 * m - bw) / max(1, len(urut) - 1)
    pos = {}
    for i, (n, depth) in enumerate(urut):
        pos[id(n)] = (m + i * step, tinggi - 40 - depth * 46)
    d = Drawing(lebar, tinggi)
    d.add(String(lebar / 2, tinggi - 12, judul, fontName=F_BOLD, fontSize=9, fillColor=WINE, textAnchor="middle"))

    def sisi(n):
        if n:
            x, y = pos[id(n)]
            for anak in (n[2], n[3]):
                if anak:
                    xa, ya = pos[id(anak)]
                    d.add(Line(x + bw / 2, y, xa + bw / 2, ya + bh, strokeColor=GRAY, strokeWidth=0.8))
                    sisi(anak)
    sisi(pohon)
    for n, _ in urut:
        x, y = pos[id(n)]
        disorot = n[1] in sorot
        kotak(d, x, y, bw, bh, n[0], GOLD_TINT if disorot else TINT, GOLD if disorot else WINE, sub=n[1],
              ukuran=8)
    return d


POHON_AWAL = ("20261201", "RSV001",
              ("20261128", "RSV003", ("20261120", "RSV006", None, None), None),
              ("20261203", "RSV002", ("20261201", "RSV005", None, None), ("20261210", "RSV004", None, None)))
POHON_HAPUS = ("20261201", "RSV005",
               ("20261128", "RSV003", ("20261120", "RSV006", None, None), None),
               ("20261203", "RSV002", None, ("20261210", "RSV004", None, None)))


# ------------------------------------------------------------------ dokumen
class Dok(BaseDocTemplate):
    def __init__(self, path, **kw):
        super().__init__(path, pagesize=A4, leftMargin=ML, rightMargin=MR, topMargin=MT, bottomMargin=MB,
                         title="Laporan Tugas Besar Struktur Data - Topik 13 Reservasi Kamar Hotel",
                         author=KEL.get("nama_kelompok", ""), subject="MLL-02 dan BST", **kw)
        frame = Frame(ML, MB, TW, PAGE_H - MT - MB, id="f", leftPadding=0, rightPadding=0,
                      topPadding=0, bottomPadding=0)
        self.addPageTemplates([PageTemplate(id="cover", frames=[frame], onPage=self._cover),
                               PageTemplate(id="isi", frames=[frame], onPage=self._isi)])
        self._bm = 0

    def beforeDocument(self):
        # multiBuild membangun dokumen beberapa kali; kunci bookmark harus sama setiap pass
        self._bm = 0

    def _cover(self, c, d):
        c.saveState()
        c.setStrokeColor(WINE)
        c.setLineWidth(1.2)
        c.rect(1.6 * cm, 1.6 * cm, PAGE_W - 3.2 * cm, PAGE_H - 3.2 * cm)
        c.setLineWidth(0.4)
        c.rect(1.75 * cm, 1.75 * cm, PAGE_W - 3.5 * cm, PAGE_H - 3.5 * cm)
        c.restoreState()

    def _isi(self, c, d):
        c.saveState()
        c.setFont(F_ITAL, 8.5)
        c.setFillColor(GRAY)
        c.drawString(ML, PAGE_H - 1.6 * cm, "Laporan Tugas Besar Struktur Data \u2014 Topik 13 Reservasi Kamar Hotel")
        c.drawRightString(PAGE_W - MR, PAGE_H - 1.6 * cm, f"{KEL['kelas']} \u00b7 {KEL['nama_kelompok']}")
        c.setStrokeColor(LINE)
        c.setLineWidth(0.5)
        c.line(ML, PAGE_H - 1.75 * cm, PAGE_W - MR, PAGE_H - 1.75 * cm)
        c.setFont(F_BODY, 9.5)
        c.setFillColor(colors.black)
        c.drawCentredString(PAGE_W / 2, 1.3 * cm, str(d.page - 1))
        c.restoreState()

    def afterFlowable(self, f):
        if isinstance(f, Paragraph) and f.style.name in ("H1", "H2"):
            teks = f.getPlainText()
            lvl = 0 if f.style.name == "H1" else 1
            key = f"bm{self._bm}"
            self._bm += 1
            self.canv.bookmarkPage(key)
            self.canv.addOutlineEntry(teks, key, level=lvl, closed=lvl > 0)
            self.notify("TOCEntry", (lvl, teks, self.page - 1, key))


def H1(t):
    return [PageBreak(), P(t, "H1")]


def H2(t):
    return [CondPageBreak(4 * cm), P(t, "H2")]


def H3(t):
    return [CondPageBreak(3 * cm), P(t, "H3")]


# ================================================================== ISI LAPORAN
def sampul():
    st = [Spacer(1, 2.2 * cm),
          P("LAPORAN TUGAS BESAR", "coverS"),
          P("STRUKTUR DATA", "coverS"), Spacer(1, 0.9 * cm),
          P("Implementasi Multi Linked List (MLL-02) dan Binary Search Tree pada Studi Kasus "
            "Reservasi Kamar Hotel", "coverT"), Spacer(1, 0.5 * cm),
          P("Topik 13", "coverK"), Spacer(1, 1.6 * cm),
          P(f"Disusun oleh: <b>{esc(KEL['nama_kelompok'])}</b>", "coverS"), Spacer(1, 0.4 * cm)]
    rows = [[Paragraph("<b>No</b>", S["cell"]), Paragraph("<b>NIM</b>", S["cell"]),
             Paragraph("<b>Nama</b>", S["cell"])]]
    for i, a in enumerate(KEL["anggota"], 1):
        rows.append([Paragraph(str(i), S["cell"]), Paragraph(esc(a["nim"]), S["cell"]),
                     Paragraph(esc(a["nama"]), S["cell"])])
    t = Table(rows, colWidths=[1.2 * cm, 4.2 * cm, 7.2 * cm])
    t.setStyle(TableStyle([("GRID", (0, 0), (-1, -1), 0.5, LINE), ("BACKGROUND", (0, 0), (-1, 0), TINT),
                           ("TOPPADDING", (0, 0), (-1, -1), 4), ("BOTTOMPADDING", (0, 0), (-1, -1), 4)]))
    st += [t, Spacer(1, 1.0 * cm),
           P(f"Dosen Pengampu: {esc(KEL['dosen'])}<br/>Asisten Praktikum: {esc(KEL['asisten'])}", "coverS"),
           Spacer(1, 2.2 * cm),
           P(f"Kelas {esc(KEL['kelas'])}", "coverK"),
           P("Program Studi S1 Informatika<br/>Fakultas Informatika<br/>Telkom University", "coverS"),
           P(f"Semester Ganjil 2026/2027 \u00b7 {esc(KEL['tanggal'])}", "coverS"),
           NextPageTemplate("isi"), PageBreak()]
    return st


def daftar_isi():
    toc = TableOfContents()
    toc.levelStyles = [S["toc0"], S["toc1"]]
    toc.dotsMinLevel = 0
    return [P("DAFTAR ISI", "H1n"), toc]


def bab1():
    st = H1("BAB I  PENDAHULUAN")
    st += [P("1.1 Latar Belakang", "H2"),
           P("Mata kuliah Struktur Data menuntut mahasiswa tidak hanya memahami teori struktur data linier "
             "dan nonlinier, tetapi juga mampu memilih, merancang, dan mengimplementasikannya untuk "
             "menyelesaikan masalah nyata (CLO 03-4, Sub-CLO 03-4-1). Tugas besar ini menerapkan dua struktur "
             "data nonlinier, yaitu <b>Multi Linked List (MLL)</b> dan <b>Binary Search Tree (BST)</b>, "
             "pada studi kasus Topik 13 \u2014 Reservasi Kamar Hotel, dalam bentuk program console C++ "
             "dengan ADT yang dipisah antara <i>header</i> dan implementasi."),
           P("Pengelolaan reservasi hotel adalah contoh alami relasi <i>many-to-many</i>: satu tamu dapat "
             "memesan banyak kamar atau menginap berkali-kali, dan satu kamar dipesan banyak tamu pada waktu "
             "yang berbeda. Setiap pemesanan juga membawa data transaksinya sendiri (tanggal check-in, "
             "check-out, dan status). Di sisi lain, resepsionis perlu cepat menjawab pertanyaan berbasis "
             "tanggal, misalnya siapa saja yang check-in minggu ini. Karena itu kombinasi MLL-02 (untuk relasi "
             "tamu\u2013kamar beserta datanya) dan BST dengan key tanggal check-in (untuk jadwal terurut) "
             "sangat sesuai dengan kebutuhan kasus ini."),
           P("1.2 Deskripsi Studi Kasus", "H2"),
           P("Hotel mencatat data tamu, data kamar, dan reservasi. Tamu memiliki ID, nama, kewarganegaraan, "
             "dan status member. Kamar memiliki nomor, tipe (Standard, Deluxe, Suite), harga per malam, dan "
             "lantai. Reservasi menghubungkan satu tamu dengan satu kamar pada rentang tanggal tertentu dan "
             "memiliki status <i>Booked</i>, <i>Checked-In</i>, atau <i>Checked-Out</i>. Jadwal reservasi "
             "disimpan dalam BST dengan key tanggal check-in berformat <font face='Mono'>YYYYMMDD</font>."),
           P("1.3 Tujuan", "H2")]
    st += bullets([
        "Merancang dan mengimplementasikan MLL model MLL-02 (list parent, child, dan relasi terpisah) beserta "
        "seluruh fungsionalitas umumnya.",
        "Merancang dan mengimplementasikan BST dengan key tanggal check-in, termasuk aturan key kembar, "
        "penghapusan tiga kasus, traversal, dan statistik pohon.",
        "Mengimplementasikan empat fungsionalitas khusus Topik 13 dan ketiga fungsionalitas saran.",
        "Membuktikan kebenaran program melalui pengujian end-to-end otomatis dan audit aturan teknis."])
    st += [P("1.4 Batasan Masalah", "H2")]
    st += bullets([
        "Program berbasis console dalam C++17; data disimpan selama program berjalan (tanpa basis data/file).",
        "Library yang dipakai hanya <font face='Mono'>&lt;iostream&gt;</font>, "
        "<font face='Mono'>&lt;string&gt;</font>, dan <font face='Mono'>&lt;iomanip&gt;</font> "
        "(dari daftar yang diizinkan: iostream, string, iomanip, cstdlib, ctime); tanpa container/algoritma STL.",
        "Tidak ada <font face='Mono'>break</font>/<font face='Mono'>return</font> di dalam perulangan, tidak ada "
        "variabel global, dan setiap subprogram dilengkapi spesifikasi I.S./F.S.",
        "Tanggal dimasukkan dalam format <font face='Mono'>YYYYMMDD</font> dan divalidasi menurut kalender "
        "Gregorian (termasuk tahun kabisat)."])
    return st


def bab2():
    st = H1("BAB II  ANALISIS KEBUTUHAN")
    st += [P("2.1 Data yang Dikelola", "H2"),
           P("Tabel berikut merangkum entitas, atribut, dan tipe data yang disimpan program."),
           tabel(["Entitas", "Atribut", "Tipe", "Keterangan"], [
               ["Tamu (parent)", "idTamu", "string", "Kunci unik, contoh T001"],
               ["", "nama, kewarganegaraan", "string", "Identitas tamu"],
               ["", "statusMember", "bool", "Menentukan diskon 15% saat check-out"],
               ["Kamar (child)", "nomorKamar", "string", "Kunci unik, contoh 101"],
               ["", "tipe", "string", "Standard / Deluxe / Suite (tingkat 1/2/3)"],
               ["", "hargaPerMalam, lantai", "int", "Dasar biaya & laporan okupansi"],
               ["Reservasi (relasi)", "kodeReservasi", "string", "Kunci unik, otomatis RSVnnn"],
               ["", "tglCheckIn, tglCheckOut", "int", "Format YYYYMMDD, interval [in, out)"],
               ["", "status", "string", "Booked / Checked-In / Checked-Out"],
               ["", "pTamu, pKamar", "pointer", "Menunjuk tepat satu tamu dan satu kamar"],
               ["Node BST", "tglCheckIn (key)", "int", "Key pengurutan jadwal"],
               ["", "kodeReservasi, idTamu, nomorKamar, tglCheckOut", "string/int",
                "Salinan ringkas untuk tampilan jadwal"],
           ], [0.18, 0.3, 0.12, 0.4], ["cellB", "cellM", "cell", "cell"]),
           caption("tabel", "Data yang dikelola program"),
           P("2.2 Hubungan Antardata", "H2"),
           P("Hubungan Tamu\u2013Kamar adalah <b>M-N</b>. Data transaksi (tanggal & status) tidak dapat "
             "diletakkan di tamu maupun di kamar karena satu tamu dapat memiliki banyak reservasi dan satu kamar "
             "juga dapat memiliki banyak reservasi. Data tersebut adalah milik <i>pasangan</i> tamu\u2013kamar "
             "pada waktu tertentu. Oleh karena itu dipakai entitas penghubung <b>Reservasi</b> yang menyimpan "
             "data transaksi serta pointer ke satu tamu dan satu kamar; inilah karakteristik model "
             "<b>MLL-02</b>. Setiap reservasi juga memiliki satu node BST (relasi 1-1) yang menempatkannya pada "
             "jadwal berdasarkan tanggal check-in."),
           P("2.3 Proses pada Studi Kasus", "H2")]
    st += bullets([
        "<b>Pendataan</b> tamu dan kamar: tambah, cari, ubah, hapus (beserta seluruh reservasinya).",
        "<b>Reservasi</b>: validasi tamu, kamar, dan tanggal; cek bentrok dengan reservasi aktif kamar yang sama; "
        "bila bentrok, sarankan kamar lain bertipe sama atau satu tingkat di atasnya.",
        "<b>Check-in</b> (Booked \u2192 Checked-In) dan <b>check-out</b> (hitung malam \u00d7 harga, diskon member "
        "15%, status \u2192 Checked-Out, cetak struk).",
        "<b>Ubah jadwal</b> (reschedule) dan <b>pembatalan</b> reservasi, dengan BST dan MLL selalu sinkron.",
        "<b>Penelusuran jadwal</b>: daftar check-in pada rentang tanggal, traversal, statistik jadwal.",
        "<b>Laporan</b>: tipe kamar terlaris, tamu dengan total malam terbanyak, okupansi kamar per lantai."])
    return st


def bab3():
    st = H1("BAB III  PERANCANGAN STRUKTUR DATA")
    st += [P("3.1 Rancangan Multi Linked List MLL-02", "H2"),
           P("MLL-02 terdiri atas tiga singly linked list yang berdiri sendiri. List relasi tidak menjadi bagian "
             "dari list parent maupun list child; setiap elemennya menunjuk satu parent dan satu child. Ketentuan "
             "\u201ccara insert berbeda antar-list\u201d dipenuhi dengan <b>insertFirst</b> pada list tamu dan list "
             "reservasi, serta <b>insertLast</b> pada list kamar. Gambar 1 memperlihatkan keadaan MLL dari data "
             "simulasi awal program."),
           KeepTogether([gambar_mll(), caption("gambar", "Ilustrasi MLL-02 dari data awal: list tamu, list relasi "
                                                         "reservasi, dan list kamar")]),
           P("Dari gambar terlihat sifat M-N: tamu T003 berelasi dengan kamar 101 dan 301, sedangkan kamar 101 "
             "berelasi dengan tamu T001 dan T003. Penelusuran parent\u2192child dilakukan dengan menyusuri list "
             "relasi dan memilih elemen yang <font face='Mono'>pTamu</font>-nya sama; arah sebaliknya memakai "
             "<font face='Mono'>pKamar</font>."),
           P("3.2 Tipe Data Bentukan", "H2"),
           code(
               "struct InfotypeTamu      { string idTamu, nama, kewarganegaraan; bool statusMember; };\n"
               "typedef struct ElmTamu *adrTamu;\n"
               "struct ElmTamu           { InfotypeTamu info; adrTamu next; };\n"
               "struct ListTamu          { adrTamu first; };\n\n"
               "struct InfotypeKamar     { string nomorKamar, tipe; int hargaPerMalam, lantai; };\n"
               "typedef struct ElmKamar *adrKamar;\n"
               "struct ElmKamar          { InfotypeKamar info; adrKamar next; };\n"
               "struct ListKamar         { adrKamar first; };\n\n"
               "struct InfotypeReservasi { string kodeReservasi; int tglCheckIn, tglCheckOut; string status; };\n"
               "typedef struct ElmReservasi *adrReservasi;\n"
               "struct ElmReservasi      { InfotypeReservasi info; adrTamu pTamu; adrKamar pKamar;\n"
               "                           adrReservasi next; };\n"
               "struct ListReservasi     { adrReservasi first; };\n\n"
               "struct InfotypeBST { int tglCheckIn; string kodeReservasi, idTamu, nomorKamar; int tglCheckOut; };\n"
               "typedef struct NodeBST *adrNode;\n"
               "struct NodeBST     { InfotypeBST info; adrNode left, right; };\n"
               "typedef adrNode BinTree;"),
           caption("gambar", "Tipe bentukan pada mll_hotel.h dan bst_reservasi.h (ditulis ringkas)"),
           P("3.3 Rancangan Binary Search Tree", "H2"),
           P("BST <i>JadwalReservasi</i> memakai key <b>tglCheckIn</b> bertipe <font face='Mono'>int</font> "
             "berformat <font face='Mono'>YYYYMMDD</font>. Format ini menjaga urutan kronologis, sehingga "
             "perbandingan tanggal cukup dilakukan dengan operator perbandingan bilangan bulat dan traversal "
             "in-order langsung menghasilkan jadwal terurut. Node menyimpan kode reservasi, ID tamu, nomor "
             "kamar, dan tanggal check-out agar jadwal dapat ditampilkan tanpa harus menelusuri MLL."),
           KeepTogether([gambar_bst(POHON_AWAL, "BST dari data awal (posisi horizontal = urutan in-order)",
                                    sorot=("RSV001", "RSV005")),
                         caption("gambar", "BST jadwal reservasi dari data awal. Node berwarna emas adalah pasangan "
                                           "key kembar 20261201")]),
           P("3.4 Aturan Penanganan Key Kembar", "H2"),
           P("Beberapa tamu dapat check-in pada tanggal yang sama, sehingga key kembar pasti terjadi. Aturan yang "
             "ditetapkan kelompok:"),
           *bullets([
               "<b>Penyisipan</b>: jika key baru <b>\u2265</b> key node, node baru masuk ke <b>subtree kanan</b>; "
               "jika lebih kecil, ke subtree kiri. Invarian pohon: <i>key kiri &lt; key node \u2264 key kanan</i>.",
               "<b>Identitas unik</b>: sebuah node dikenali dari pasangan (tglCheckIn, kodeReservasi). Fungsi "
               "<font face='Mono'>searchBSTKode</font> dan <font face='Mono'>deleteNodeBST</font> memakai pasangan "
               "ini. Jika key sama tetapi kode berbeda, pencarian dilanjutkan ke kanan karena kembarannya pasti "
               "berada di sana.",
               "<b>Penghapusan dua anak</b> memakai <i>inorder successor</i> (minimum subtree kanan). Successor "
               "\u2265 node lama &gt; seluruh subtree kiri, sehingga invarian tetap terjaga, termasuk bila "
               "successor adalah kembarannya sendiri (contoh: RSV005 menggantikan RSV001, Gambar 4)."]),
           KeepTogether([gambar_bst(POHON_HAPUS, "Setelah RSV001 (root, dua anak) dihapus", sorot=("RSV005",)),
                         caption("gambar", "Successor kembar RSV005 naik menjadi root; BST tetap valid")]),
           P("3.5 Justifikasi Rancangan", "H2"),
           tabel(["Keputusan", "Alasan"], [
               ["MLL-02 (relasi terpisah)", "Reservasi memiliki data transaksi sendiri dan harus dapat ditelusuri "
                "dari dua arah (tamu\u2192kamar dan kamar\u2192tamu). Relasi terpisah menyimpan data itu sekali "
                "saja tanpa duplikasi di parent atau child."],
               ["Singly linked list untuk ketiga list", "Operasi dominan adalah penelusuran maju dan insert di "
                "ujung. Penghapusan memakai primitif standar deleteFirst/deleteAfter dengan mencari predecessor, "
                "sehingga ADT dasar tidak perlu dimodifikasi."],
               ["insertFirst (tamu, relasi), insertLast (kamar)", "Memenuhi ketentuan cara insert berbeda. "
                "Kamar ditambahkan di akhir agar daftar kamar tetap berurutan sesuai nomor saat diinput; "
                "reservasi terbaru tampil paling atas."],
               ["BST dengan key tanggal check-in", "Mendukung kebutuhan berbasis tanggal: rentang check-in dengan "
                "pemangkasan subtree (O(h + k)), check-in paling awal/akhir (O(h)), jadwal terurut (in-order)."],
               ["Node BST menyimpan salinan ringkas", "Traversal jadwal dapat dicetak langsung dari BST. Detail "
                "lengkap (nama, tipe, status) diambil dari MLL melalui kode reservasi."],
               ["Sinkronisasi MLL \u2194 BST", "Setiap operasi yang menambah, menghapus, atau mengubah tanggal "
                "reservasi selalu memperbarui kedua struktur dalam satu subprogram layanan."],
           ], [0.3, 0.7], ["cellB", "cell"]),
           caption("tabel", "Justifikasi rancangan struktur data")]
    return st


def bab4():
    st = H1("BAB IV  IMPLEMENTASI PROGRAM")
    st += [P("4.1 Struktur Modul", "H2"),
           tabel(["Berkas", "Isi"], [
               ["mll_hotel.h / .cpp", "ADT MLL-02: tipe bentukan, create, alokasi/dealokasi, insert, delete "
                "primitif, find, isBerelasi, delete lengkap, display, count."],
               ["bst_reservasi.h / .cpp", "ADT BST: create, alokasi, insert, search, delete tiga kasus, traversal, "
                "min/max/tinggi/jumlah node, cetak bentuk pohon."],
               ["hotel_service.h / .cpp", "Logika bisnis yang memakai kedua ADT: helper tanggal, fungsionalitas "
                "khusus 1\u20134, fungsionalitas saran, reschedule, penghapusan tersinkronisasi."],
               ["main.cpp", "Input tervalidasi, initDummyData, menu console 5 kelompok fitur."],
               ["tests/", "Runner end-to-end (PowerShell & Bash), audit aturan, 8 skenario uji."],
           ], [0.28, 0.72], ["cellM", "cell"]),
           caption("tabel", "Pembagian modul program"),
           P("4.2 ADT MLL-02: Primitif, Prosedur, dan Fungsi", "H2"),
           tabel(["Subprogram", "Jenis", "Keterangan"], [
               ["createListTamu / Kamar / Reservasi", "Prosedur", "Membuat list kosong"],
               ["alokasiTamu / Kamar / Reservasi", "Fungsi", "Membuat elemen baru (relasi sekaligus diisi pTamu & pKamar)"],
               ["dealokasiTamu / Kamar / Reservasi", "Prosedur", "Membebaskan memori elemen"],
               ["insertFirstTamu", "Prosedur", "Insert parent di awal list"],
               ["insertLastKamar", "Prosedur", "Insert child di akhir list"],
               ["insertFirstReservasi", "Prosedur", "Insert relasi di awal list"],
               ["deleteFirst* / deleteAfter*", "Prosedur", "Primitif hapus standar untuk ketiga list"],
               ["findTamu / findKamar / findReservasi", "Fungsi", "Pencarian sekuensial dengan flag found"],
               ["isBerelasi", "Fungsi", "Cek apakah tamu T dan kamar K saling berelasi"],
               ["hapusElmReservasi, hapusRelasiByTamu, hapusRelasiByKamar", "Prosedur/Fungsi",
                "Melepas relasi tertentu / seluruh relasi milik parent atau child"],
               ["deleteTamu / deleteKamar / deleteReservasi", "Fungsi",
                "Hapus parent/child beserta relasinya; hapus satu relasi"],
               ["deleteAllTamu / Kamar / Reservasi", "Prosedur", "Mengosongkan list (dipakai saat program keluar)"],
               ["showAllTamu / Kamar / Reservasi", "Prosedur", "Tabel data"],
               ["showAllTamuWithKamar / showAllKamarWithTamu", "Prosedur", "Parent beserta child-nya dan sebaliknya"],
               ["countKamarByTamu / countTamuByKamar", "Fungsi", "Jumlah child unik per parent dan parent unik per child"],
               ["countReservasiByTamu / ByKamar", "Fungsi", "Jumlah relasi per parent / child"],
               ["formatTanggal, formatRupiah, duaDigit, cetakGaris", "Fungsi/Prosedur", "Utilitas tampilan"],
           ], [0.42, 0.16, 0.42], ["cellM", "cell", "cell"]),
           caption("tabel", "Daftar subprogram ADT MLL-02"),
           P("4.3 ADT BST", "H2"),
           tabel(["Subprogram", "Jenis", "Keterangan"], [
               ["createTree, isEmptyTree, alokasiNodeBST", "Prosedur/Fungsi", "Inisialisasi pohon & node"],
               ["insertBST", "Prosedur", "Rekursif; key \u2265 node \u2192 kanan (aturan key kembar)"],
               ["searchBST", "Fungsi", "Node pertama dengan key tertentu"],
               ["searchBSTKode", "Fungsi", "Node dengan pasangan (key, kode) \u2014 identitas unik"],
               ["tampilkanByKeyBST", "Prosedur", "Semua node dengan key tertentu (termasuk kembaran)"],
               ["kasusHapusBST", "Fungsi", "Mengembalikan \u201cDaun\u201d, \u201cSatu Anak\u201d, atau \u201cDua Anak\u201d"],
               ["deleteNodeBST", "Fungsi", "Hapus tiga kasus; dua anak memakai inorder successor"],
               ["deleteAllBST", "Prosedur", "Dealokasi seluruh node secara post-order"],
               ["inOrder / preOrder / postOrder", "Prosedur", "Traversal yang mencetak baris tabel jadwal"],
               ["findMinBST / findMaxBST", "Fungsi", "Check-in paling awal / paling akhir"],
               ["heightBST / countNodesBST", "Fungsi", "Tinggi (jumlah level) dan jumlah node"],
               ["tampilkanStrukturBST", "Prosedur", "Bentuk pohon diputar 90\u00b0 (kanan di atas)"],
           ], [0.36, 0.18, 0.46], ["cellM", "cell", "cell"]),
           caption("tabel", "Daftar subprogram ADT BST"),
           P("4.4 Fungsionalitas Khusus", "H2"),
           P("FK-1 \u2014 buatReservasi (cek bentrok tanggal)", "H3"),
           P("Subprogram memvalidasi keberadaan tamu dan kamar, validitas tanggal (check-out &gt; check-in), dan "
             "keunikan kode. Bentrok diperiksa terhadap seluruh relasi milik kamar tersebut yang statusnya bukan "
             "<i>Checked-Out</i>, memakai uji irisan interval setengah terbuka:"),
           code("bool isRentangBentrok(int in1, int out1, int in2, int out2) {\n"
                "    return in1 < out2 && in2 < out1;      // [in1,out1) beririsan dengan [in2,out2)\n}"),
           P("Interval setengah terbuka membuat tamu baru boleh check-in pada hari tamu sebelumnya check-out. "
             "Jika valid, relasi disisipkan ke MLL (insertFirst) <b>dan</b> node disisipkan ke BST."),
           P("FK-2 \u2014 tampilkanCheckInRentang (penelusuran BST)", "H3"),
           P("Penelusuran <i>pruned in-order</i>: subtree kiri hanya dikunjungi bila <font face='Mono'>tglAwal "
             "&lt; key</font>, subtree kanan hanya bila <font face='Mono'>key \u2264 tglAkhir</font> (memakai "
             "\u2264 karena kembaran berada di kanan). Hasilnya otomatis terurut, dan data tamu, kamar, serta status "
             "diambil dari MLL melalui kode reservasi. Jika input tanggal terbalik, keduanya ditukar."),
           P("FK-3 \u2014 prosesCheckOut", "H3"),
           P("Lama menginap dihitung oleh <font face='Mono'>hitungSelisihHari</font>. Fungsi ini mengonversi "
             "tanggal ke nomor hari absolut kalender Gregorian, yaitu <font face='Mono'>365(y-1) + (y-1)/4 - "
             "(y-1)/100 + (y-1)/400 + hari pada bulan-bulan sebelumnya + tanggal</font> (pembagian bilangan bulat), "
             "lalu mengambil selisihnya dengan minimal 1 malam. Total = malam "
             "\u00d7 harga per malam, dikurangi diskon 15% bila tamu member. Status diubah menjadi "
             "<i>Checked-Out</i> dan struk dicetak."),
           P("FK-4 \u2014 laporanStatistikHotel", "H3"),
           P("Tanpa container STL, pengelompokan per tipe dilakukan dengan teknik <i>kemunculan pertama</i>: "
             "sebuah tipe hanya dihitung ketika kamar yang sedang dikunjungi adalah kamar pertama bertipe itu. "
             "Tamu dengan total malam terbanyak dihitung dengan menjumlah <font face='Mono'>hitungSelisihHari"
             "</font> seluruh relasi setiap tamu."),
           P("4.5 Fungsionalitas Saran", "H2"),
           tabel(["Saran", "Implementasi"], [
               ["Upgrade kamar bila tipe penuh", "<font face='Mono'>sarankanKamarAlternatif</font> mendaftar kamar "
                "kosong bertipe sama atau satu tingkat di atasnya (Standard \u2192 Deluxe \u2192 Suite) pada rentang "
                "yang diminta. Saran terbaik (prioritas tipe sama) ditawarkan dan dapat langsung dipesan."],
               ["Diskon otomatis member", "Di <font face='Mono'>prosesCheckOut</font>: diskon = 15% \u00d7 subtotal "
                "bila <font face='Mono'>statusMember == true</font>, tercetak pada struk."],
               ["Laporan okupansi per lantai", "<font face='Mono'>laporanOkupansiPerLantai</font>: lantai diproses "
                "terurut naik memakai <font face='Mono'>cariLantaiBerikutnya</font>. Kamar dihitung terisi bila "
                "memiliki reservasi aktif; ditampilkan persentase, grafik batang ASCII, dan total hotel."],
           ], [0.3, 0.7], ["cellB", "cell"]),
           caption("tabel", "Implementasi fungsionalitas saran"),
           P("4.6 Fitur Eksplorasi", "H2")]
    st += bullets([
        "<b>Ubah jadwal (reschedule)</b>: cek bentrok dengan mengecualikan reservasi itu sendiri. Karena key BST "
        "berubah, node lama dihapus lalu disisipkan ulang dengan key baru. Tamu yang sudah Checked-In hanya boleh "
        "mengubah tanggal check-out.",
        "<b>Check-in</b> (Booked \u2192 Checked-In) dan <b>pembatalan</b> reservasi yang menampilkan kasus hapus BST.",
        "<b>Ubah data tamu</b> (nama, kewarganegaraan, status member) dan <b>ubah data kamar</b> (tipe, harga, lantai).",
        "<b>Kode reservasi otomatis</b> RSVnnn (angka terbesar + 1, kode yang dibatalkan tidak dipakai ulang).",
        "<b>Input tahan salah</b>: input dibaca per baris dan diparse manual; huruf, tanggal mustahil "
        "(30 Februari, bulan 13), BOM UTF-8, dan EOF ditangani tanpa membuat program macet.",
        "<b>Pembebasan memori</b> seluruh MLL dan BST saat program keluar."])
    st += [P("4.7 Menu dan Alur Program", "H2"),
           tabel(["Menu", "Sub-menu"], [
               ["1. Kelola Data Tamu", "Tambah (insertFirst), Hapus + relasi, Cari, Tampilkan tamu & kamarnya, "
                "Hitung kamar per tamu, Tabel tamu, Ubah data tamu"],
               ["2. Kelola Data Kamar", "Tambah (insertLast), Hapus + relasi, Cari, Tampilkan kamar & tamunya, "
                "Hitung tamu per kamar, Cek relasi tamu\u2013kamar, Tabel kamar, Ubah data kamar"],
               ["3. Transaksi Reservasi", "Buat reservasi (bentrok + upgrade), Check-in, Check-out (+ diskon), "
                "Batalkan/hapus, Tampilkan semua, Ubah jadwal"],
               ["4. Jadwal & Penelusuran BST", "In-order, Pre-order, Post-order, Rentang check-in, Statistik BST, "
                "Cari berdasarkan tanggal"],
               ["5. Laporan & Statistik", "Tipe terlaris, Tamu malam terbanyak, Okupansi per lantai, Laporan lengkap"],
               ["0. Keluar", "Membebaskan seluruh memori lalu keluar"],
           ], [0.3, 0.7], ["cellB", "cell"]),
           caption("tabel", "Struktur menu console"),
           P("Alur program: <font face='Mono'>main</font> membuat ketiga list dan BST, memanggil "
             "<font face='Mono'>initDummyData</font>, lalu masuk ke perulangan menu utama hingga pengguna memilih 0. "
             "Setiap sub-menu juga berupa perulangan dengan percabangan <font face='Mono'>if / else if</font>."),
           P("4.8 Kepatuhan Batasan Teknis", "H2"),
           P("Perulangan pencarian dihentikan dengan flag boolean pada kondisi loop, bukan dengan "
             "<font face='Mono'>break</font>/<font face='Mono'>return</font>:"),
           code("adrTamu findTamu(ListTamu L, string idTamu) {\n"
                "    adrTamu P = L.first;\n"
                "    bool found = false;\n"
                "    while (P != nullptr && !found) {\n"
                "        if (P->info.idTamu == idTamu) {\n"
                "            found = true;\n"
                "        } else {\n"
                "            P = P->next;\n"
                "        }\n"
                "    }\n"
                "    return P;          // return hanya di akhir fungsi, di luar loop\n"
                "}"),
           tabel(["Aturan", "Bukti", "Status"], [
               ["Kompilasi -Wall -Wextra -std=c++17 tanpa warning", "Runner tahap 1", STATUS_LAIN["build"]],
               ["Hanya library I/O, string (iomanip); tanpa STL", "Runner tahap 2 (cek include)", STATUS_LAIN["statis"]],
               ["Tanpa switch, break, goto", "Runner tahap 2 (cek kata kunci)", STATUS_LAIN["statis"]],
               ["Tanpa return di dalam loop", "audit_kode.py (parser blok loop)", STATUS_LAIN["audit"]],
               ["Tanpa variabel global", "audit_kode.py (pernyataan top-level)", STATUS_LAIN["audit"]],
               ["Seluruh 223 deklarasi/definisi ber-I.S./F.S.", "audit_kode.py", STATUS_LAIN["audit"]],
               ["ADT dasar list tidak dimodifikasi", "Primitif standar create/alokasi/insert/deleteFirst/deleteAfter", "PASS"],
               ["Fungsionalitas khusus di subprogram terpisah", "hotel_service.h: FK-1..FK-4 + saran", "PASS"],
           ], [0.45, 0.4, 0.15], ["cell", "cell", "cell"], status_col=2),
           caption("tabel", "Kepatuhan terhadap batasan teknis Buku Panduan")]
    return st


# ---- kasus uji per fitur: (ID, kasus, input, hasil diharapkan, skenario)
TC = {
    "MLL-02 (parent, child, relasi)": [
        ("TC-01", "insertFirstTamu", "Tambah T006 \u201cLina Wijaya\u201d", "T006 berada di urutan ke-1 tabel tamu", "05"),
        ("TC-02", "Tolak ID tamu duplikat", "ID T001", "[X] ID T001 sudah terdaftar.", "05"),
        ("TC-03", "insertLastKamar", "Tambah 303, Deluxe, 700000, lantai 3", "Kamar 303 berada di urutan ke-7", "05"),
        ("TC-04", "Tolak nomor kamar duplikat", "Nomor 101", "[X] Kamar 101 sudah terdaftar.", "05"),
        ("TC-05", "countTamuByKamar", "Kamar 101", "2 tamu berbeda dalam 2 reservasi", "05"),
        ("TC-06", "isBerelasi (ya)", "T001 \u2013 202", "YA - Andi Pratama BERELASI dengan kamar 202", "05"),
        ("TC-07", "isBerelasi (tidak)", "T001 \u2013 301", "TIDAK - ... tidak memiliki reservasi di kamar 301", "05"),
        ("TC-08", "Ubah data kamar", "302: harga 1500000, lain dikosongkan", "Suite | Rp1.500.000 | Lantai 3", "05"),
        ("TC-09", "findKamar", "202", "Status: Ada reservasi aktif; 1 tamu unik", "05"),
        ("TC-10", "deleteKamar + relasi", "Hapus 101", "2 relasi & 2 node BST ikut terhapus; 101 tidak ditemukan", "05"),
        ("TC-11", "Ubah data tamu", "T004: nama baru, member = y", "Kenji Tanaka Jr | Jepang | Member", "05"),
        ("TC-12", "countKamarByTamu", "T001 (setelah 101 dihapus)", "1 kamar berbeda dalam 1 reservasi", "05"),
        ("TC-13", "deleteTamu + relasi", "Hapus T003", "1 relasi & 1 node BST terhapus; T003 tidak ditemukan", "05"),
        ("TC-14", "showAllTamuWithKamar", "\u2014", "T006 tampil dengan \u201c(belum memesan kamar)\u201d", "05"),
        ("TC-15", "Sinkronisasi BST", "Statistik BST", "Jumlah node = 6 \u2212 2 \u2212 1 = 3", "05"),
        ("TC-16", "Efek ubah member", "Check-out RSV005 (T004)", "Diskon Rp105.000, total Rp595.000", "05"),
    ],
    "Binary Search Tree": [
        ("TC-17", "inOrder", "Menu 4.1", "RSV006, RSV003, RSV001, RSV005, RSV002, RSV004", "01"),
        ("TC-18", "preOrder", "Menu 4.2", "RSV001, RSV003, RSV006, RSV002, RSV005, RSV004", "01"),
        ("TC-19", "postOrder", "Menu 4.3", "RSV006, RSV003, RSV005, RSV004, RSV002, RSV001", "01"),
        ("TC-20", "Min, max, tinggi, jumlah", "Menu 4.5", "20-11-2026 (RSV006), 10-12-2026 (RSV004), 3, 6", "01"),
        ("TC-21", "searchBST key kembar", "20261201", "2 reservasi check-in pada 01-12-2026", "01"),
        ("TC-22", "searchBST tidak ada", "20261225", "[X] Tidak ada reservasi dengan check-in 25-12-2026", "01"),
        ("TC-23", "Hapus dua anak", "Batalkan RSV001 (root)", "Kasus Dua Anak; root baru RSV005 (successor kembar)", "04"),
        ("TC-24", "Hapus satu anak", "Batalkan RSV003", "Kasus Satu Anak", "04"),
        ("TC-25", "Hapus daun", "Batalkan RSV006", "Kasus Daun", "04"),
        ("TC-26", "Sinkron MLL", "Tampilkan semua reservasi", "RSV001/003/006 tidak ada lagi di list relasi", "04"),
        ("TC-27", "BST valid setelah hapus", "In-order + statistik", "RSV005, RSV002, RSV004; tinggi 3; 3 node", "04"),
    ],
    "FK-1 Reservasi, cek bentrok & upgrade": [
        ("TC-28", "Bentrok + upgrade diterima", "T002, 101, 02\u201305 Des, y", "Saran 202 UPGRADE; RSV007 dibuat, 3 malam", "02"),
        ("TC-29", "Bentrok + tipe sama ditolak", "T004, 301, 30 Nov\u201301 Des, n", "Saran 302 Tipe sama; dibatalkan pengguna", "02"),
        ("TC-30", "Tamu tidak ada", "T999", "[X] Tamu dengan ID 'T999' tidak ditemukan.", "02"),
        ("TC-31", "Kamar tidak ada", "999", "[X] Kamar nomor '999' tidak ditemukan.", "02"),
        ("TC-32", "Check-out \u2264 check-in", "22 Des \u2192 20 Des", "[X] Tanggal tidak valid ...", "02"),
        ("TC-33", "Batas interval [in, out)", "T005, 301, 02\u201304 Des", "Berhasil (RSV003 check-out 02 Des)", "02"),
        ("TC-34", "Tanpa alternatif", "T004, 301, 02\u201304 Des", "Tidak ada kamar alternatif", "02"),
    ],
    "FK-2 Check-in pada rentang tanggal (BST)": [
        ("TC-35", "Rentang normal", "01\u201305 Des 2026", "RSV001, RSV005, RSV002; total 3", "01"),
        ("TC-36", "Rentang terbalik", "05 Des \u2192 28 Nov", "Ditukar otomatis; RSV003, RSV001, RSV005, RSV002", "01"),
        ("TC-37", "Rentang kosong", "Januari 2027", "Total 0 reservasi", "01"),
    ],
    "FK-3 Check-in & check-out + diskon member": [
        ("TC-38", "Check-out member", "RSV001", "Subtotal Rp1.050.000, diskon Rp157.500, total Rp892.500", "03"),
        ("TC-39", "Check-out non-member", "RSV002", "Total Rp1.800.000 tanpa diskon", "03"),
        ("TC-40", "Check-out ganda", "RSV001 lagi", "[X] ... sudah Checked-Out sebelumnya.", "03"),
        ("TC-41", "Kode tidak ada", "RSV999", "[X] Reservasi 'RSV999' tidak ditemukan.", "03"),
        ("TC-42", "Check-in", "RSV004", "Booked \u2192 Checked-In; ulangi ditolak", "03"),
        ("TC-43", "Check-in Checked-Out", "RSV006", "Ditolak", "03"),
        ("TC-44", "Tahun kabisat", "28-02-2028 \u2192 01-03-2028", "2 malam; total Rp2.295.000", "03"),
    ],
    "FK-4 Laporan statistik + okupansi": [
        ("TC-45", "Tipe terlaris", "Menu 5.1", "Standard 3, Deluxe 2, Suite 1 \u2192 Standard", "07"),
        ("TC-46", "Tamu malam terbanyak", "Menu 5.2", "Budi Santoso 7 malam (4 lintas bulan + 3)", "07"),
        ("TC-47", "Okupansi per lantai", "Menu 5.3", "100% / 100% / 50%; total 5/6 (83,3%)", "07"),
        ("TC-48", "Okupansi berubah", "Check-out RSV005 lalu 5.3", "Lantai 1 = 50%; total 4/6 (66,7%)", "07"),
    ],
    "Eksplorasi: ubah jadwal (reschedule)": [
        ("TC-49", "Reschedule Booked", "RSV004 \u2192 15\u201318 Des", "Node lama dihapus, node 20261215 disisipkan", "06"),
        ("TC-50", "Reschedule bentrok", "RSV007 \u2192 03\u201306 Des", "BENTROK dengan RSV001", "06"),
        ("TC-51", "Reschedule root", "RSV001 \u2192 28\u201330 Nov", "Kasus Dua Anak; jadi kembaran RSV003", "06"),
        ("TC-52", "Checked-In ubah check-in", "RSV002 \u2192 04 Des", "Ditolak, hanya check-out yang boleh", "06"),
        ("TC-53", "Checked-In perpanjang", "RSV002 \u2192 03\u201308 Des", "Berhasil, 5 malam", "06"),
        ("TC-54", "Checked-Out", "RSV006", "Ditolak", "06"),
        ("TC-55", "BST tetap terurut", "In-order + cari 20261128", "7 node terurut; 2 reservasi tgl 28-11", "06"),
    ],
    "Validasi input & ketahanan": [
        ("TC-56", "Input bukan angka", "abc", "Diminta ulang", "08"),
        ("TC-57", "Pilihan tidak tersedia", "9, -1", "[!] Pilihan tidak tersedia.", "08"),
        ("TC-58", "Tanggal mustahil", "20261332, 20260230, 19000229", "Ketiganya ditolak", "08"),
        ("TC-59", "Lintas tahun", "30-12-2026 \u2192 02-01-2027", "3 malam", "08"),
        ("TC-60", "EOF di tengah menu", "Input habis", "Keluar rapi, memori dibebaskan", "08"),
    ],
}

SHOT_PER_FITUR = {
    "MLL-02 (parent, child, relasi)": [
        ("02_tamu_kamar", "showAllTamuWithKamar: setiap tamu beserta kamar yang dipesannya (data awal)"),
        ("03_kamar_tamu", "showAllKamarWithTamu: setiap kamar beserta tamu yang memesannya"),
        ("04_insert_first", "Tambah tamu dengan insertFirst: T006 langsung berada di urutan pertama; ID duplikat ditolak"),
        ("05_insert_last", "Tambah kamar dengan insertLast: kamar 303 berada di urutan terakhir"),
        ("06_cari_hitung", "findTamu dan countKamarByTamu"),
        ("07_relasi", "findKamar, countTamuByKamar, dan isBerelasi (ya & tidak)"),
        ("08_ubah", "Ubah data tamu dan kamar (input kosong = data lama dipertahankan)"),
        ("09_hapus_parent", "deleteTamu: T003 dihapus beserta 2 relasi dan 2 node BST"),
        ("10_hapus_child", "deleteKamar: kamar 101 dihapus beserta seluruh relasinya"),
    ],
    "Binary Search Tree": [
        ("11_traversal", "Traversal in-order (terurut tanggal), pre-order, dan post-order"),
        ("12_statistik", "Statistik BST dan bentuk pohon; RSV005 (kembar) berada di subtree kanan root"),
        ("13_cari_key", "searchBST: key kembar 20261201 menghasilkan dua reservasi; key tidak ada ditolak"),
        ("26_hapus_bst", "Pembatalan reservasi: kasus hapus Dua Anak, Satu Anak, dan Daun"),
        ("27_bst_setelah_hapus", "BST setelah tiga penghapusan: root baru RSV005, tetap terurut"),
    ],
    "FK-1 Reservasi, cek bentrok & upgrade": [
        ("15_bentrok_upgrade", "Bentrok pada kamar 101 \u2192 saran upgrade Deluxe 202 diterima"),
        ("16_bentrok_tipe_sama", "Bentrok pada Suite 301 \u2192 saran Suite 302 (tipe sama), ditolak pengguna"),
        ("17_validasi_reservasi", "Validasi tamu tidak ada, tanggal mustahil, dan check-out sebelum check-in"),
    ],
    "FK-2 Check-in pada rentang tanggal (BST)": [
        ("14_rentang", "Penelusuran rentang check-in pada BST (berisi dan kosong)"),
    ],
    "FK-3 Check-in & check-out + diskon member": [
        ("18_checkin", "Check-in: Booked \u2192 Checked-In"),
        ("19_checkout_member", "Struk check-out tamu member dengan diskon 15%"),
        ("20_checkout_nonmember", "Struk check-out tamu non-member"),
        ("21_checkout_ganda", "Check-out ganda ditolak"),
        ("22_kabisat", "Reservasi dan check-out melewati 29 Februari 2028 (2 malam)"),
    ],
    "FK-4 Laporan statistik + okupansi": [
        ("28_laporan", "Laporan lengkap: tipe terlaris, tamu malam terbanyak, okupansi per lantai"),
    ],
    "Eksplorasi: ubah jadwal (reschedule)": [
        ("23_reschedule", "Reschedule RSV004: node BST lama dihapus dan disisipkan ulang dengan key baru"),
        ("24_reschedule_tolak", "Tamu Checked-In hanya boleh mengubah tanggal check-out"),
        ("25_inorder_setelah", "In-order setelah reschedule tetap terurut"),
    ],
    "Validasi input & ketahanan": [
        ("29_validasi_input", "Input bukan angka dan pilihan menu tidak tersedia"),
        ("01_startup", "Tampilan awal program dan keluar (memori dibebaskan)"),
    ],
}

NAMA_SKENARIO = {
    "01": "01_bst_traversal_statistik", "02": "02_reservasi_bentrok_upgrade", "03": "03_checkin_checkout_diskon",
    "04": "04_hapus_bst_tiga_kasus", "05": "05_mll_crud_parent_child", "06": "06_ubah_jadwal_reschedule",
    "07": "07_laporan_statistik", "08": "08_validasi_input_eof",
}


def bab5():
    st = H1("BAB V  PENGUJIAN")
    total_tc = sum(len(v) for v in TC.values())
    st += [P("5.1 Metode Pengujian", "H2"),
           P("Pengujian dilakukan secara <b>end-to-end</b> terhadap program yang sudah dikompilasi. Runner "
             "<font face='Mono'>tests/run_e2e.ps1</font> (Windows) dan <font face='Mono'>tests/run_e2e.sh</font> "
             "(Linux/WSL/Git Bash) menjalankan empat tahap:"),
           *bullets([
               "<b>Kompilasi</b> dengan <font face='Mono'>-Wall -Wextra -std=c++17</font>; gagal bila ada satu "
               "warning saja.",
               "<b>Cek statis</b>: hanya include yang diizinkan; tidak ada <font face='Mono'>switch</font>, "
               "<font face='Mono'>break</font>, <font face='Mono'>goto</font>.",
               "<b>Audit</b> <font face='Mono'>audit_kode.py</font>: setiap deklarasi/definisi fungsi ber-I.S./F.S., "
               "tidak ada <font face='Mono'>return</font>/<font face='Mono'>break</font> di dalam blok loop "
               "(komentar & string diabaikan), dan tidak ada variabel global.",
               "<b>8 skenario E2E</b>: berkas <font face='Mono'>tests/e2e/NN_*.in</font> dikirim ke stdin program; "
               "setiap baris <font face='Mono'>NN_*.expect</font> harus muncul <i>berurutan</i> di output. Baris "
               "berawalan <font face='Mono'>!</font> berarti teks tersebut tidak boleh muncul lagi. Nilai yang "
               "diharapkan dihitung manual sebelum program dijalankan."]),
           P("Keandalan runner juga diuji dengan <i>mutation test</i>: satu angka pada berkas expect sengaja "
             "diubah (Rp892.500 menjadi Rp892.501) dan satu larangan palsu ditambahkan; kedua runner melaporkan "
             "FAIL pada baris yang tepat, lalu kembali PASS setelah berkas dipulihkan."),
           P("5.2 Hasil Runner", "H2"),
           shot("00_e2e_runner", f"Hasil runner end-to-end: {JUMLAH_LULUS} lulus, {JUMLAH_GAGAL} gagal"),
           tabel(["Skenario E2E", "Fokus", "Status"], [
               ["01_bst_traversal_statistik", "Traversal, statistik, cari key kembar, rentang", STATUS_E2E.get("01", "-")],
               ["02_reservasi_bentrok_upgrade", "Bentrok, upgrade, validasi, batas interval", STATUS_E2E.get("02", "-")],
               ["03_checkin_checkout_diskon", "Check-in/out, diskon, kabisat", STATUS_E2E.get("03", "-")],
               ["04_hapus_bst_tiga_kasus", "Hapus daun / satu anak / dua anak", STATUS_E2E.get("04", "-")],
               ["05_mll_crud_parent_child", "CRUD MLL, relasi, sinkronisasi BST", STATUS_E2E.get("05", "-")],
               ["06_ubah_jadwal_reschedule", "Reschedule dan perpindahan node BST", STATUS_E2E.get("06", "-")],
               ["07_laporan_statistik", "Tipe terlaris, malam terbanyak, okupansi", STATUS_E2E.get("07", "-")],
               ["08_validasi_input_eof", "Input salah, tanggal mustahil, EOF", STATUS_E2E.get("08", "-")],
           ], [0.42, 0.45, 0.13], ["cellM", "cell", "cell"], status_col=2),
           caption("tabel", "Status skenario end-to-end"),
           P(f"5.3 Kasus Uji per Fitur ({total_tc} kasus)", "H2"),
           P("Setiap fitur diuji oleh kasus-kasus berikut. Kolom <i>Skenario</i> menunjuk berkas E2E yang "
             "memverifikasi hasil tersebut secara otomatis, dan status diambil langsung dari hasil runner. "
             "Tangkapan terminal di bawah setiap tabel adalah rekaman sesi asli program; teks biru adalah input "
             "yang diketik, dan baris \u201c~~ MENU ... ditampilkan kembali ~~\u201d menandai menu yang dicetak "
             "ulang dan diringkas agar gambar tetap ringkas. Tangkapan dijalankan dari data awal, sehingga "
             "angkanya dapat berbeda dari kasus uji yang berjalan setelah operasi lain.")]
    no = 3
    for fitur, kasus in TC.items():
        no += 1
        rows = [[k[0], esc(k[1]), esc(k[2]), esc(k[3]), k[4], STATUS_E2E.get(k[4], "-")] for k in kasus]
        st += [CondPageBreak(6 * cm), P(f"5.{no} {fitur}", "H2"),
               tabel(["ID", "Kasus uji", "Input", "Hasil yang diharapkan", "Skenario", "Status"], rows,
                     [0.075, 0.19, 0.2, 0.305, 0.12, 0.11], ["cellB", "cell", "cell", "cell", "cellM", "cell"],
                     status_col=5),
               caption("tabel", f"Kasus uji \u2014 {fitur}")]
        for sid, cap in SHOT_PER_FITUR.get(fitur, []):
            st.append(shot(sid, cap))
    no += 1
    st += [P(f"5.{no} Analisis Kompleksitas", "H2"),
           tabel(["Operasi", "Kompleksitas", "Keterangan"], [
               ["insertFirstTamu / insertFirstReservasi", "O(1)", "Langsung di first"],
               ["insertLastKamar", "O(K)", "Menyusuri hingga elemen terakhir"],
               ["findTamu / findKamar / findReservasi", "O(n)", "Pencarian sekuensial"],
               ["Cek bentrok (isKamarTersedia)", "O(R)", "R = jumlah relasi"],
               ["deleteTamu / deleteKamar", "O(R + n)", "Hapus semua relasi terkait + cari predecessor"],
               ["insertBST / searchBST / deleteNodeBST", "O(h)", "h = tinggi pohon (rata-rata log N)"],
               ["Rentang check-in (pruned in-order)", "O(h + k)", "k = jumlah hasil"],
               ["Traversal / countNodesBST / heightBST", "O(N)", "Mengunjungi setiap node"],
               ["Laporan tipe terlaris", "O(K\u00b2 + T\u00b7R)", "T = jumlah tipe unik"],
           ], [0.42, 0.18, 0.4], ["cellM", "cellB", "cell"]),
           caption("tabel", "Kompleksitas waktu operasi utama")]
    return st


def bab6():
    st = H1("BAB VI  TANTANGAN DAN SOLUSI")
    st += [tabel(["Tantangan", "Solusi"], [
        ["Larangan <i>break</i>/<i>return</i> di dalam perulangan", "Seluruh loop pencarian memakai flag boolean pada "
         "kondisinya; nilai hasil disimpan di variabel dan dikembalikan di akhir fungsi. Menu memakai if/else if."],
        ["Key BST kembar (tanggal sama)", "Aturan key \u2265 ke kanan ditambah identitas unik (tanggal, kode); "
         "pencarian dan penghapusan berlanjut ke kanan bila kode berbeda."],
        ["MLL dan BST harus selalu sinkron", "Operasi gabungan ditempatkan di hotel_service: node BST dihapus lebih "
         "dulu (memakai data relasi), baru relasi dihapus dari MLL."],
        ["Mengubah tanggal = mengubah key BST", "Node tidak diedit di tempat; node dihapus lalu disisipkan ulang "
         "agar invarian BST tetap terjaga."],
        ["Perhitungan malam yang akurat", "Konversi tanggal ke nomor hari absolut Gregorian; diuji untuk lintas "
         "bulan, lintas tahun, dan 29 Februari."],
        ["Statistik per tipe/lantai tanpa STL", "Teknik kemunculan pertama untuk tipe; cariLantaiBerikutnya untuk "
         "memproses lantai terurut naik tanpa array atau sort."],
        ["Input tidak valid dan pengujian otomatis lewat pipe", "Input dibaca per baris dan diparse manual. EOF "
         "mengembalikan 0 agar semua menu keluar. BOM UTF-8 yang disisipkan .NET saat piping dibuang."],
        ["Compiler belum tersedia, tanpa hak admin", "GCC 15.2 dipasang di level user melalui Scoop "
         "(%USERPROFILE%\\scoop) tanpa UAC."],
    ], [0.34, 0.66], ["cellB", "cell"]), caption("tabel", "Tantangan dan solusi selama pengembangan")]
    return st


def bab7():
    st = H1("BAB VII  KESIMPULAN DAN REKOMENDASI")
    st += [P("7.1 Kesimpulan", "H2")]
    st += bullets([
        "MLL-02 tepat untuk relasi tamu\u2013kamar yang M-N dan membawa data transaksi. List relasi yang terpisah "
        "memungkinkan penelusuran dua arah tanpa duplikasi data.",
        "BST dengan key tanggal check-in mendukung jadwal terurut, check-in paling awal/akhir, dan pencarian "
        "rentang yang efisien. Aturan key kembar ke kanan beserta identitas (tanggal, kode) membuat insert, search, "
        "dan delete tetap benar walaupun banyak tamu check-in di hari yang sama.",
        "Seluruh fungsionalitas umum MLL dan BST, empat fungsionalitas khusus, dan tiga fungsionalitas saran telah "
        "diimplementasikan dan ditambah fitur eksplorasi (reschedule, check-in, ubah data).",
        f"Program lulus {JUMLAH_LULUS} dari {JUMLAH_LULUS + JUMLAH_GAGAL} pemeriksaan otomatis (kompilasi tanpa warning, "
        f"cek aturan, audit, dan 8 skenario end-to-end yang mencakup {sum(len(v) for v in TC.values())} kasus uji)."])
    st += [P("7.2 Rekomendasi Pengembangan", "H2")]
    st += bullets([
        "Memakai BST seimbang (AVL atau Red-Black) agar tinggi pohon tetap O(log N) ketika reservasi "
        "dimasukkan dalam urutan tanggal yang sudah terurut.",
        "Menambahkan indeks BST kedua (misalnya key ID tamu atau kode reservasi) untuk mempercepat findReservasi.",
        "Penyimpanan permanen ke file agar data tidak hilang saat program ditutup.",
        "Harga dinamis (akhir pekan/musim liburan) dan antrean tunggu (queue) untuk kamar yang penuh.",
        "Okupansi berdasarkan tanggal tertentu (bukan hanya status aktif) memakai penelusuran rentang BST."])
    return st


def penutup():
    st = H1("TAUTAN REPOSITORY DAN REFERENSI")
    st += [P("Repository GitHub", "H2"),
           P(f"<font face='Mono'>{esc(KEL['repo'])}</font>"),
           P("Repository berisi kode sumber, README (deskripsi, fitur, struktur data, cara menjalankan, anggota), "
             "test end-to-end, panduan demo, laporan, dan presentasi. Commit log memperlihatkan perkembangan "
             "program secara bertahap."),
           P("Referensi", "H2")]
    refs = [
        "Program Studi S1 Informatika. (2026). <i>Buku Panduan Tugas Besar Struktur Data IF-49-REG10</i>. "
        "Fakultas Informatika, Telkom University.",
        "Fakultas Informatika. <i>Modul Praktikum Struktur Data: Multi Linked List</i> (model MLL tanpa relasi, "
        "relasi versi 1, dan relasi versi 2). Telkom University.",
        "Cormen, T. H., Leiserson, C. E., Rivest, R. L., &amp; Stein, C. (2022). <i>Introduction to Algorithms</i> "
        "(4th ed.), Bab 12: Binary Search Trees. MIT Press.",
        "Weiss, M. A. (2014). <i>Data Structures and Algorithm Analysis in C++</i> (4th ed.). Pearson.",
        "Malik, D. S. (2010). <i>Data Structures Using C++</i> (2nd ed.). Cengage Learning.",
        "Reingold, E. M., &amp; Dershowitz, N. (2018). <i>Calendrical Calculations</i> (Ultimate ed.). "
        "Cambridge University Press. (rumus hari absolut kalender Gregorian)",
        "cppreference.com. <i>Input/output library</i> dan <i>std::basic_string</i>. https://en.cppreference.com",
    ]
    gaya_ref = ParagraphStyle("ref", parent=S["body"], leftIndent=22, firstLineIndent=-22, alignment=TA_LEFT)
    st += [Paragraph(f"[{i}]&nbsp;&nbsp;{r}", gaya_ref) for i, r in enumerate(refs, 1)]
    return st


def lampiran():
    st = H1("LAMPIRAN")
    st += [P("A. Cara Kompilasi dan Menjalankan", "H2"),
           code("g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app\n"
                ".\\hotel_app.exe                                   # Windows\n"
                "./hotel_app                                        # Linux / WSL\n\n"
                "powershell -ExecutionPolicy Bypass -File tests\\run_e2e.ps1   # test E2E (Windows)\n"
                "bash tests/run_e2e.sh                                        # test E2E (Linux/WSL)"),
           P("Instalasi compiler tanpa hak admin (Windows) memakai Scoop di folder pengguna:"),
           code("Set-ExecutionPolicy -Scope CurrentUser RemoteSigned\n"
                "Invoke-RestMethod -Uri https://get.scoop.sh -OutFile \"$env:TEMP\\install-scoop.ps1\"\n"
                "& \"$env:TEMP\\install-scoop.ps1\" -ScoopDir \"$env:USERPROFILE\\scoop\"\n"
                "scoop install gcc"),
           P("B. Data Simulasi Awal", "H2"),
           tabel(["Kode", "Tamu", "Kamar", "Check-in", "Check-out", "Status"], [
               ["RSV001", "T001 Andi Pratama (member)", "101 Standard", "01-12-2026", "04-12-2026", "Booked"],
               ["RSV002", "T002 Sarah Johnson", "201 Deluxe", "03-12-2026", "06-12-2026", "Checked-In"],
               ["RSV003", "T003 Budi Santoso (member)", "301 Suite", "28-11-2026", "02-12-2026", "Checked-In"],
               ["RSV004", "T001 Andi Pratama (member)", "202 Deluxe", "10-12-2026", "12-12-2026", "Booked"],
               ["RSV005", "T004 Kenji Tanaka", "102 Standard", "01-12-2026", "03-12-2026", "Booked"],
               ["RSV006", "T003 Budi Santoso (member)", "101 Standard", "20-11-2026", "23-11-2026", "Checked-Out"],
           ], [0.12, 0.3, 0.17, 0.14, 0.14, 0.13], ["cellM", "cell", "cell", "cell", "cell", "cell"]),
           caption("tabel", "Reservasi awal dari initDummyData (tamu T005 Maria Garcia belum memiliki reservasi; "
                            "kamar 302 Suite belum pernah dipesan)"),
           P("C. Pembagian Tugas Anggota", "H2"),
           tabel(["NIM", "Nama", "Kontribusi"],
                 [[esc(a["nim"]), esc(a["nama"]), esc(a["peran"])] for a in KEL["anggota"]],
                 [0.22, 0.33, 0.45]),
           caption("tabel", "Pembagian tugas anggota kelompok"),
           ]
    return st


def rekatkan(story):
    """Tabel + caption-nya, dan judul + konten pertamanya, dijaga tetap satu halaman."""
    def adalah(f, nama):
        return isinstance(f, Paragraph) and f.style.name == nama

    hasil = []
    for f in story:
        if adalah(f, "cap") and hasil and isinstance(hasil[-1], Table):
            hasil[-1] = KeepTogether([hasil[-1], f])
        else:
            hasil.append(f)
    akhir = []
    i = 0
    while i < len(hasil):
        f = hasil[i]
        if (adalah(f, "H2") or adalah(f, "H3")) and i + 1 < len(hasil):
            berikut = hasil[i + 1]
            # KeepTogether tidak boleh bersarang: wrap()-nya melaporkan tinggi 0xffffff
            isi = list(berikut._content) if isinstance(berikut, KeepTogether) else [berikut]
            akhir.append(KeepTogether([f] + isi))
            i += 2
        else:
            akhir.append(f)
            i += 1
    return akhir


def main():
    for f in [os.path.join(ROOT, m["file"]) for m in SHOTS.values()]:
        if not os.path.exists(f):
            raise SystemExit(f"Gambar {f} belum ada. Jalankan dulu: python docs/src/capture_demo.py")
    story = rekatkan(sampul() + daftar_isi() + bab1() + bab2() + bab3() + bab4() + bab5() + bab6() + bab7()
                     + penutup() + lampiran())
    doc = Dok(OUT)
    doc.multiBuild(story)
    print("PDF:", OUT)


if __name__ == "__main__":
    main()
