<#
  Runner test end-to-end - Tubes Struktur Data Topik 13 (Reservasi Kamar Hotel)

  Langkah:
    1. Kompilasi: g++ -Wall -Wextra -std=c++17 *.cpp -o hotel_app  (gagal jika ada error/warning)
    2. Cek statis: include terlarang, switch, break, goto
    3. Audit I.S./F.S. + break/return di dalam loop (tests/audit_kode.py, jika Python tersedia)
    4. Menjalankan setiap tests/e2e/*.in lewat stdin, lalu mencocokkan output dengan *.expect
       - setiap baris .expect harus muncul BERURUTAN di output
       - baris berawalan '!' = teks tersebut TIDAK boleh muncul setelah posisi pencocokan terakhir
       - baris kosong / berawalan '#' diabaikan

  Pemakaian (dari folder root proyek):
    powershell -ExecutionPolicy Bypass -File tests\run_e2e.ps1
#>
param([switch]$NoBuild)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root

$gagal = 0
$lulus = 0
function Tulis-Hasil([bool]$ok, [string]$nama, [string]$pesan) {
    if ($ok) { Write-Host ("  [PASS] " + $nama) -ForegroundColor Green }
    else { Write-Host ("  [FAIL] " + $nama + " -> " + $pesan) -ForegroundColor Red }
}

# ---------- 1. Kompilasi ----------
Write-Host "== 1. Kompilasi ==" -ForegroundColor Cyan
if (-not $NoBuild) {
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if ($null -eq $gpp) {
        $kandidat = Join-Path $env:USERPROFILE 'scoop\apps\gcc\current\bin'
        if (Test-Path $kandidat) { $env:PATH = "$kandidat;$env:PATH" }
    }
    $sumber = (Get-ChildItem -Filter *.cpp | ForEach-Object { $_.Name })
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = 'g++'
    $psi.Arguments = '-Wall -Wextra -std=c++17 ' + ($sumber -join ' ') + ' -o hotel_app'
    $psi.UseShellExecute = $false
    $psi.RedirectStandardError = $true
    $psi.RedirectStandardOutput = $true
    $p = [System.Diagnostics.Process]::Start($psi)
    $diag = $p.StandardError.ReadToEnd() + $p.StandardOutput.ReadToEnd()
    $p.WaitForExit()
    $okBuild = ($p.ExitCode -eq 0) -and ($diag.Trim() -eq '')
    Tulis-Hasil $okBuild "g++ -Wall -Wextra -std=c++17 (0 error, 0 warning)" $diag
    if (-not $okBuild) { Write-Host $diag; exit 1 }
    $lulus++
} else {
    Write-Host "  (dilewati: -NoBuild)"
}

$exe = Join-Path $root 'hotel_app.exe'
if (-not (Test-Path $exe)) { $exe = Join-Path $root 'hotel_app' }

# ---------- 2. Cek statis ----------
Write-Host "== 2. Cek statis aturan ==" -ForegroundColor Cyan
$izin = @('iostream', 'string', 'iomanip', 'cstdlib', 'ctime')
$berkas = Get-ChildItem -Include *.h, *.cpp -Path (Join-Path $root '*')
$pelanggaran = @()
foreach ($f in $berkas) {
    $n = 0
    foreach ($baris in (Get-Content $f.FullName)) {
        $n++
        if ($baris -match '#include\s*<([^>]+)>' -and ($izin -notcontains $Matches[1])) {
            $pelanggaran += "$($f.Name):$n include <$($Matches[1])>"
        }
        if ($baris -match '\b(switch|break|goto)\b') {
            $pelanggaran += "$($f.Name):$n kata kunci '$($Matches[1])'"
        }
    }
}
$okStatis = $pelanggaran.Count -eq 0
Tulis-Hasil $okStatis "include hanya <iostream>/<string>/<iomanip>/<cstdlib>/<ctime>; tanpa switch/break/goto" ($pelanggaran -join '; ')
if ($okStatis) { $lulus++ } else { $gagal++ }

# ---------- 3. Audit I.S./F.S. & return di dalam loop ----------
Write-Host "== 3. Audit I.S./F.S. dan return di dalam loop ==" -ForegroundColor Cyan
$py = $null
foreach ($c in @('python', 'py', 'python3')) {
    $cmd = Get-Command $c -ErrorAction SilentlyContinue
    if ($null -ne $cmd -and $cmd.Source -notlike '*WindowsApps*') { $py = $cmd.Source; break }
}
if ($null -eq $py) {
    Write-Host "  (dilewati: Python tidak ditemukan)" -ForegroundColor Yellow
} else {
    $auditOut = & $py (Join-Path $root 'tests\audit_kode.py') $root 2>&1 | Out-String
    $okAudit = $auditOut -match 'TOTAL MASALAH: 0'
    Tulis-Hasil $okAudit "audit_kode.py (I.S./F.S., break/return di loop, global, include)" $auditOut
    if ($okAudit) { $lulus++ } else { $gagal++; Write-Host $auditOut }
}

# ---------- 4. End-to-end ----------
Write-Host "== 4. Skenario end-to-end ==" -ForegroundColor Cyan
$outDir = Join-Path $root 'tests\output'
New-Item -ItemType Directory -Force $outDir | Out-Null

foreach ($inp in (Get-ChildItem (Join-Path $root 'tests\e2e\*.in') | Sort-Object Name)) {
    $nama = [System.IO.Path]::GetFileNameWithoutExtension($inp.Name)
    $expFile = [System.IO.Path]::ChangeExtension($inp.FullName, '.expect')

    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $exe
    $psi.UseShellExecute = $false
    $psi.RedirectStandardInput = $true
    $psi.RedirectStandardOutput = $true
    $psi.RedirectStandardError = $true
    $p = [System.Diagnostics.Process]::Start($psi)
    $taskOut = $p.StandardOutput.ReadToEndAsync()
    $taskErr = $p.StandardError.ReadToEndAsync()
    # tulis byte mentah agar .NET tidak menyisipkan BOM UTF-8 di awal stdin
    $bytes = [System.IO.File]::ReadAllBytes($inp.FullName)
    $p.StandardInput.BaseStream.Write($bytes, 0, $bytes.Length)
    $p.StandardInput.BaseStream.Flush()
    $p.StandardInput.Close()
    $selesai = $p.WaitForExit(15000)
    if (-not $selesai) { $p.Kill() }
    $output = $taskOut.Result + $taskErr.Result
    [System.IO.File]::WriteAllText((Join-Path $outDir ($nama + '.out')), $output)

    $pesan = ''
    $ok = $selesai -and ($p.ExitCode -eq 0)
    if (-not $selesai) { $pesan = 'timeout (program tidak berhenti)' }
    elseif ($p.ExitCode -ne 0) { $pesan = "exit code $($p.ExitCode)" }

    $pos = 0
    $nomor = 0
    foreach ($baris in (Get-Content $expFile)) {
        $nomor++
        if (-not $ok) { continue }
        $t = $baris.TrimEnd()
        if ($t -eq '' -or $t.StartsWith('#')) { continue }
        if ($t.StartsWith('!')) {
            $teks = $t.Substring(1)
            if ($output.IndexOf($teks, $pos, [System.StringComparison]::Ordinal) -ge 0) {
                $ok = $false; $pesan = "baris $nomor : teks terlarang muncul -> '$teks'"
            }
        } else {
            $idx = $output.IndexOf($t, $pos, [System.StringComparison]::Ordinal)
            if ($idx -lt 0) {
                $ok = $false; $pesan = "baris $nomor : tidak ditemukan (berurutan) -> '$t'"
            } else {
                $pos = $idx + $t.Length
            }
        }
    }
    Tulis-Hasil $ok $nama $pesan
    if ($ok) { $lulus++ } else { $gagal++ }
}

Write-Host ""
Write-Host ("HASIL: {0} lulus, {1} gagal  (output tersimpan di tests\output\)" -f $lulus, $gagal) -ForegroundColor $(if ($gagal -eq 0) { 'Green' } else { 'Red' })
if ($gagal -gt 0) { exit 1 } else { exit 0 }
