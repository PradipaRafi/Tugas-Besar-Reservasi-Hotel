#!/usr/bin/env bash
# Runner test end-to-end - Tubes Struktur Data Topik 13 (Reservasi Kamar Hotel)
# Pemakaian (dari folder root proyek):  bash tests/run_e2e.sh
#
#  1. Kompilasi -Wall -Wextra -std=c++17 (gagal jika ada error/warning)
#  2. Cek statis: include terlarang, switch, break, goto
#  3. Audit I.S./F.S. + return di dalam loop (tests/audit_kode.py, jika Python tersedia)
#  4. Setiap tests/e2e/*.in dijalankan lewat stdin; baris .expect harus muncul BERURUTAN di
#     output. Baris '!teks' = teks tidak boleh muncul setelah posisi terakhir. '#' = komentar.

cd "$(dirname "$0")/.." || exit 1
lulus=0; gagal=0
hijau=$'\e[32m'; merah=$'\e[31m'; biru=$'\e[36m'; normal=$'\e[0m'

hasil() {  # $1=ok(0/1) $2=nama $3=pesan
    if [ "$1" -eq 1 ]; then echo "  ${hijau}[PASS]${normal} $2"; lulus=$((lulus+1))
    else echo "  ${merah}[FAIL]${normal} $2 -> $3"; gagal=$((gagal+1)); fi
}

echo "${biru}== 1. Kompilasi ==${normal}"
diag=$(g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app 2>&1); kode=$?
if [ $kode -eq 0 ] && [ -z "$diag" ]; then hasil 1 "g++ -Wall -Wextra -std=c++17 (0 error, 0 warning)"
else hasil 0 "kompilasi" "$diag"; exit 1; fi
exe=./hotel_app; [ -f ./hotel_app.exe ] && exe=./hotel_app.exe

echo "${biru}== 2. Cek statis aturan ==${normal}"
langgar=$(grep -nE '#include\s*<' ./*.h ./*.cpp | grep -vE '<(iostream|string|iomanip|cstdlib|ctime)>'; \
          grep -nwE 'switch|break|goto' ./*.h ./*.cpp)
if [ -z "$langgar" ]; then hasil 1 "include hanya library yang diizinkan; tanpa switch/break/goto"
else hasil 0 "cek statis" "$langgar"; fi

echo "${biru}== 3. Audit I.S./F.S. dan return di dalam loop ==${normal}"
py=""
for c in python3 python; do command -v "$c" >/dev/null 2>&1 && "$c" -c "1" >/dev/null 2>&1 && { py=$c; break; }; done
if [ -z "$py" ]; then echo "  (dilewati: Python tidak ditemukan)"
else
    audit=$("$py" tests/audit_kode.py .)
    if echo "$audit" | grep -q "TOTAL MASALAH: 0"; then hasil 1 "audit_kode.py (I.S./F.S., break/return di loop, global, include)"
    else hasil 0 "audit_kode.py" "$audit"; fi
fi

echo "${biru}== 4. Skenario end-to-end ==${normal}"
mkdir -p tests/output
for inp in tests/e2e/*.in; do
    nama=$(basename "$inp" .in)
    exp="tests/e2e/$nama.expect"
    if command -v timeout >/dev/null 2>&1; then out=$(timeout 15 "$exe" < "$inp" 2>&1); kode=$?
    else out=$("$exe" < "$inp" 2>&1); kode=$?; fi
    printf '%s' "$out" > "tests/output/$nama.out"
    ok=1; pesan=""
    [ $kode -ne 0 ] && { ok=0; pesan="exit code $kode"; }
    sisa="$out"; nomor=0
    while IFS= read -r baris || [ -n "$baris" ]; do
        nomor=$((nomor+1)); baris="${baris%$'\r'}"
        [ $ok -eq 0 ] && continue
        [ -z "${baris// /}" ] && continue
        [ "${baris:0:1}" = "#" ] && continue
        if [ "${baris:0:1}" = "!" ]; then
            teks="${baris:1}"
            case "$sisa" in *"$teks"*) ok=0; pesan="baris $nomor : teks terlarang muncul -> '$teks'";; esac
        else
            baris="${baris%"${baris##*[! ]}"}"   # trim spasi kanan
            case "$sisa" in
                *"$baris"*) sisa="${sisa#*"$baris"}";;
                *) ok=0; pesan="baris $nomor : tidak ditemukan (berurutan) -> '$baris'";;
            esac
        fi
    done < "$exp"
    hasil $ok "$nama" "$pesan"
done

echo
echo "HASIL: $lulus lulus, $gagal gagal  (output tersimpan di tests/output/)"
[ $gagal -eq 0 ]
