# Program Evaluasi Lari
**Nama lengkap:** Muhammad Abdullah Assajid
**Kelas:** 1B

## Ringkasan
- **Masalah:** Banyak pelari kesulitan meningkatkan progres latihan mereka karena tidak melakukan evaluasi terhadap data lari mereka.
- **Calon pengguna:** Para pelari, khususnya pelari pemula.
- **Solusi:** Program mencatat data sesi lari (durasi, jarak, detak jantung; pace dihitung otomatis), lalu menampilkan data asli dan data terurut berdasarkan kriteria pilihan, memberi saran dari rata-rata (zona intensitas untuk detak jantung berdasarkan umur, panduan Kemenkes RI untuk durasi), dan mencari sesi yang memenuhi target.
- **Batasan:** Program hanya membantu mengevaluasi data sesi lari yang diinput pengguna dan tidak dapat digunakan sebagai pengganti saran dokter atau pelatih. Program tidak menyesuaikan kondisi kesehatan ataupun tingkat kebugaran pengguna.

## Daftar Fitur dan Pemetaan Konsep
* **Lokasi Berkas Utama:** `src/main.c` (berada di dalam subfolder `src` pada folder utama proyek).
* **Fungsi (`src/main.c`):** Seluruh fungsi didefinisikan di luar fungsi `main()` dan dipanggil di dalam `main()` (langsung maupun lewat fungsi lain), yaitu:
  * `int bacaInt()`
  * `float bacaFloat()`
  * `void perSesi(Sesi tampil)`
  * `void tampilData(Sesi data[], int jumlah)`
  * `void urutkan(Sesi data[], float nilai[], int jumlah)`
  * `void saran(int menu, float rata, int jumlah)`
  * `void Target(int menu, Sesi data[], float nilai[], int jumlah)`
  * `void evaluasi(int menu, Sesi data[], int jumlah)`
  * `void menuEvaluasi(Sesi data[], int jumlah)`
  * `int tambahSesi(Sesi data[], int jumlah)`
* **Array of Struct (`src/main.c` - di dalam `typedef struct Sesi` & `main()`):** `Sesi data[maks]` (dengan `maks` = 30) digunakan untuk menyimpan kumpulan data sesi lari, yang terdiri dari `sesi`, `jam`, dan `menit` (tipe `int`), serta `jarak`, `pace`, dan `detak` (tipe `float`).
* **Sorting (`src/main.c` - fungsi `urutkan`):** Mengurutkan data sesi dari nilai terkecil ke terbesar berdasarkan kriteria pilihan (durasi, jarak, detak jantung, atau pace) menggunakan Bubble Sort dengan perulangan bersarang. Fungsi ini dipanggil dari `evaluasi`.
* **Searching (`src/main.c` - fungsi `Target`):** Mencari sesi yang memenuhi target pengguna menggunakan Linear Search. Setiap sesi diperiksa satu per satu dari indeks pertama sampai terakhir. Untuk durasi, jarak, dan detak jantung, sesi ditampilkan jika nilainya minimal sama dengan target. Untuk pace, sesi ditampilkan jika nilainya maksimal sama dengan target. Fungsi ini dipanggil dari `evaluasi`.
* **Pengolahan Data (`src/main.c` - fungsi `tambahSesi`, `evaluasi`, dan `saran`):** Pace dihitung otomatis dari durasi dan jarak pada `tambahSesi`. Nilai tiap sesi, total, dan rata-rata dihitung pada `evaluasi`. Pada `saran`, rata-rata detak jantung dibandingkan dengan zona intensitas yang dihitung dari umur pengguna (detak maksimal = 220 - umur; ringan < 64%, sedang 64-76%, berat > 76%). Untuk durasi, ditampilkan panduan Kemenkes RI. Untuk jarak dan pace, ditampilkan rata-rata sebagai pembanding karena tidak ada standar umum.
* **Validasi (`src/main.c`):**
  * `bacaInt` / `bacaFloat`: menolak input yang bukan angka.
  * `tambahSesi`: kapasitas penuh, jumlah sesi di luar rentang, durasi tidak valid (menit 0-59 dan durasi tidak boleh 0), jarak harus lebih dari 0, dan detak jantung harus 80-220 BPM.
  * `saran`: umur harus 8-100 tahun (hanya ditanyakan pada evaluasi detak jantung).
  * `menuEvaluasi` dan `main`: pilihan menu salah.
  * `main`: data kosong (menu 2 dan 3).

## Compiler / Lingkungan Pengujian
* **Sistem Operasi:** Windows 11 (64-bit)
* **Compiler:** GCC (MinGW-org) 6.3.0
* **Code Editor / IDE:** Visual Studio Code

## Perintah Kompilasi
Buka terminal pada folder utama proyek, lalu jalankan perintah berikut:
```bash
cd src
gcc main.c -o evaluasi-lari
```

## Cara Menjalankan
Setelah proses kompilasi berhasil, jalankan program melalui terminal dengan perintah:
```bash
./main.exe
```

## Contoh Penggunaan
```text
========== MENU UTAMA ==========
1. Tambah sesi lari
2. Tampilkan semua data
3. Evaluasi (urutkan, saran, cari)
4. Keluar
Pilih menu: 1
Jumlah Sesi Lari (1-30): 3

===== INPUT SESI 1 =====
Durasi (jam): 0
Durasi (menit): 24
Jarak (km): 2.8
Detak jantung (BPM): 153

===== INPUT SESI 2 =====
Durasi (jam): 1
Durasi (menit): 0
Jarak (km): 11
Detak jantung (BPM): 176

===== INPUT SESI 3 =====
Durasi (jam): 0
Durasi (menit): 42
Jarak (km): 8.4
Detak jantung (BPM): 166

3 sesi berhasil ditambahkan! Total sesi: 3
========== MENU UTAMA ==========
1. Tambah sesi lari
2. Tampilkan semua data
3. Evaluasi (urutkan, saran, cari)
4. Keluar
Pilih menu: 2

===== SEMUA DATA (3 sesi) =====
Sesi 1: 0 jam 24 menit, jarak 2.80 km, pace 8.57, detak jantung 153.00 BPM
Sesi 2: 1 jam 0 menit, jarak 11.00 km, pace 5.45, detak jantung 176.00 BPM
Sesi 3: 0 jam 42 menit, jarak 8.40 km, pace 5.00, detak jantung 166.00 BPM
========== MENU UTAMA ==========
1. Tambah sesi lari
2. Tampilkan semua data
3. Evaluasi (urutkan, saran, cari)
4. Keluar
Pilih menu: 3

===== EVALUASI BERDASARKAN =====
1. Durasi
2. Jarak
3. Detak Jantung (BPM)
4. Pace
5. Kembali
Pilih menu: 4

===== DATA ASLI =====
Sesi 1: 0 jam 24 menit, jarak 2.80 km, pace 8.57, detak jantung 153.00 BPM
Sesi 2: 1 jam 0 menit, jarak 11.00 km, pace 5.45, detak jantung 176.00 BPM
Sesi 3: 0 jam 42 menit, jarak 8.40 km, pace 5.00, detak jantung 166.00 BPM

===== DATA TERURUT (TERKECIL KE TERBESAR) =====
Sesi 3: 0 jam 42 menit, jarak 8.40 km, pace 5.00, detak jantung 166.00 BPM
Sesi 2: 1 jam 0 menit, jarak 11.00 km, pace 5.45, detak jantung 176.00 BPM
Sesi 1: 0 jam 24 menit, jarak 2.80 km, pace 8.57, detak jantung 153.00 BPM

===== SARAN =====
Rata-rata dari 3 sesi: 6.34
- Tidak ada standar pace yang berlaku umum. Pakai rata-rata ini sebagai pembanding latihan berikutnya.
- Ingat: semakin kecil pace, semakin cepat larimu.
- Informasi ini bersifat umum dan bukan pengganti saran dokter.

Mau cari sesi berdasarkan target? (1 = ya, 0 = tidak): 1
Masukkan target (durasi/jarak/BPM = minimal, pace = maksimal): 6

Hasil pencarian:
Sesi 2: 1 jam 0 menit, jarak 11.00 km, pace 5.45, detak jantung 176.00 BPM
Sesi 3: 0 jam 42 menit, jarak 8.40 km, pace 5.00, detak jantung 166.00 BPM
========== MENU UTAMA ==========
1. Tambah sesi lari
2. Tampilkan semua data
3. Evaluasi (urutkan, saran, cari)
4. Keluar
Pilih menu: 4
Program selesai. Tetap semangat lari!
```

## Dokumen Proyek
* [Usulan Masalah](docs/usulan-masalah.md)
* [Rancangan Program](docs/rancangan.md)
* [Laporan Tugas Akhir](docs/laporan.md)
* [Hasil Pengujian](docs/pengujian.md)
* [Catatan Proses](docs/catatan-proses.md)
* [Pernyataan Penggunaan AI](docs/penggunaan-ai.md)

## Link Video Presentasi
* [Tonton Video Presentasi di Instagram] (https://www.instagram.com/reel/DgvCs7bzISX/?avpt=MWNqeXR5N2ZkZ2QweQ==)

## Keterbatasan Program
* Data hanya tersimpan sementara di memori (RAM) menggunakan array of struct selama program berjalan dan akan hilang setelah program ditutup (tidak disimpan ke file).
* Kapasitas maksimal 30 sesi, dan tidak ada fitur edit atau hapus data.
* Saran detak jantung memakai perkiraan detak maksimal (220 dikurangi umur) yang bisa meleset dari kondisi sebenarnya, dan rata-rata detak sesi tidak sama dengan zona selama sesi.
* Saran durasi hanya menampilkan panduan Kemenkes RI (per minggu), karena program tidak mencatat tanggal. Umur yang diterima 8-100 tahun, tetapi panduan durasi yang ditampilkan adalah untuk dewasa
* Jarak dan pace tidak punya standar umum sehingga tidak diberi kategori.
* Program tidak menyesuaikan kondisi kesehatan dan bukan pengganti saran dokter.
* Pace ditampilkan dalam menit desimal per kilometer (6.50 berarti 6 menit 30 detik).

## Sumber Pustaka / Kode yang Digunakan
* `<stdio.h>` (Pustaka standar bahasa C untuk operasi input dan output).
* Kementerian Kesehatan Republik Indonesia (2026). *Panduan Edukasi Aktivitas Fisik bagi Tenaga Medis dan Tenaga Kesehatan*. (https://kesprimkom.kemkes.go.id/assets/uploads/contents/others/Panduan_Edukasi_Aktivitas_Fisik.pdf): rumus denyut nadi maksimal 220 dikurangi usia, tingkat aktivitas ringan (<64%), sedang (64-76%), berat (>76%), dan rekomendasi dewasa 150-300 menit/minggu aktivitas aerobik intensitas sedang.
* Bantuan AI: lihat [docs/penggunaan-ai.md](docs/penggunaan-ai.md).
