# SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal

- Nama Lengkap: Firmansah Hijriyah Alimudin
- Kelas: MKB-1B

---

### Ringkasan Masalah
Mahasiswa maupun masyarakat umum yang sesekali bertransaksi lintas mata uang—seperti membeli perangkat lunak, berlangganan layanan digital berdenominasi Dolar atau Yen, membeli barang impor, maupun menyiapkan dana perjalanan ke luar negeri—sering kali kesulitan menilai pergerakan nilai tukar Rupiah secara praktis. Jika hanya melihat satu angka kurs hari ini tanpa membandingkannya dengan hari sebelumnya, pengguna sulit mengetahui apakah posisi Rupiah sedang menguat atau melemah. Selain itu, menghitung perkiraan hasil penukaran Rupiah ke beberapa mata uang asing secara manual memakan waktu dan rawan salah hitung.

### Calon Pengguna
- Mahasiswa
- Calon Wisatawan
- Pelaku Transaksi Digital

### Solusi yang Ditawarkan
SIPEKA BETE adalah program berbasis terminal (Command Line Interface) berbahasa C yang membantu pengguna mencatat dan mengevaluasi perubahan kurs harian berbagai mata uang asing terhadap Rupiah. Program secara otomatis menghitung selisih nominal, persentase perubahan, serta menentukan posisi Rupiah (MENGUAT, MELEMAH, atau STABIL). Pengguna juga dapat melihat rekapitulasi pergerakan pasar harian, menjalankan simulasi konversi satu nominal Rupiah ke seluruh mata uang yang tersimpan sekaligus, serta mengurutkan dan mencari data kurs dengan cepat.

### Batasan Program
1. Program berjalan secara luring (offline) di terminal tanpa koneksi internet atau basis data, sehingga nilai kurs diinput secara manual menggunakan data simulasi.
2. Penyimpanan data bersifat sementara di dalam memori utama (RAM) selama program dijalankan dan akan kembali ke 5 data awal saat program ditutup.
3. Kapasitas maksimal penyimpanan dibatasi sebanyak 30 mata uang asing (MAX_KURS = 30).
4. Acuan nilai tukar menggunakan satu nilai kurs harian untuk setiap valas (tidak memisahkan selisih kurs jual dan kurs beli).

---

### Fitur Utama Program
1. Tambah Data Kurs: Menambahkan data mata uang asing baru lengkap dengan validasi kode valas (tidak boleh kosong atau duplikat) serta validasi nilai kurs (harus bernilai positif).
2. Tampilkan Daftar Kurs: Menampilkan seluruh data kurs yang tersimpan dalam format tabel rapi beserta selisih Rupiah, persentase perubahan, dan status posisi Rupiah.
3. Analisis dan Simulasi Konversi:
   - Rekap Pergerakan Pasar: Menghitung jumlah valas dengan posisi Rupiah menguat, melemah, atau stabil, rata-rata persentase perubahan, serta mengidentifikasi valas dengan penguatan dan pelemahan Rupiah terbesar.
   - Simulasi Konversi Rupiah: Menghitung perkiraan nilai yang diperoleh dari satu nominal Rupiah ke seluruh mata uang asing yang terdaftar sekaligus membandingkannya dengan nilai kemarin.
4. Urutkan Kurs (Bubble Sort): Mengurutkan daftar kurs secara manual berdasarkan kurs hari ini tertinggi atau berdasarkan penguatan Rupiah terbesar.
5. Cari Kurs (Linear Search): Mencari data mata uang secara manual berdasarkan kode ISO (misal USD, JPY) maupun potongan nama mata uang tanpa membedakan huruf besar dan kecil.
6. Reset Data: Mengosongkan seluruh data di memori untuk memulai pencatatan baru atau menguji kondisi data kosong.
7. Keluar: Mengakhiri perulangan menu dan menutup program.

### Pemetaan Konsep ke Kode Program

| Konsep Pemrograman | Implementasi dan Nama Elemen | Lokasi Berkas |
| :--- | :--- | :--- |
| struct dan array of struct | typedef struct { ... } KursValas; dan KursValas daftar[MAX_KURS]; (kapasitas 30, dilengkapi 5 data contoh awal pada muatDataContoh()) | [src/main.c](src/main.c) |
| Fungsi Modular (minimal 4 fungsi) | 14 fungsi buatan sendiri di luar main(): clearBuffer(), salinTeks(), teksSama(), inputTeks(), periksaInput(), inputAngkaPositif(), samakanTeks(), evaluasiKurs(), contohData(), tampilkanKurs(), tambahKurs(), analisisSimulasi(), urutkanKurs(), dan mencariKurs() | [src/main.c](src/main.c) |
| Pengolahan Data Bermakna | evaluasiKurs() untuk menghitung selisih Rupiah, persentase perubahan, dan status (MENGUAT/MELEMAH/STABIL), serta analisisSimulasi() untuk rekap tren pasar dan simulasi konversi | [src/main.c](src/main.c) |
| Algoritma Sorting Manual | urutkanKurs() menggunakan algoritma Bubble Sort manual dengan optimasi penghentian dini (tukar) tanpa fungsi pustaka bawaan | [src/main.c](src/main.c) |
| Algoritma Searching Manual | mencariKurs() menggunakan algoritma Linear Search manual dengan pencocokan substring case-insensitive (samakanTeks()) | [src/main.c](src/main.c) |
| Validasi dan Menu Berulang | Perulangan menu utama do-while di dalam main(), pembersihan buffer (clearBuffer()), serta validasi input wajib, angka positif, dan batas array | [src/main.c](src/main.c) |

---

### Spesifikasi Lingkungan
- Sistem Operasi: Ubuntu Linux (kompatibel juga dengan distribusi Linux lain, macOS, maupun Windows dengan GCC/MinGW)
- Compiler: GCC (GNU Compiler Collection)

### Perintah Kompilasi dan Eksekusi
Buka terminal pada direktori utama repositori ini, lalu jalankan perintah berikut:

```bash
gcc -Wall -Wextra src/main.c -o program
./program
```

### Contoh Penggunaan di Terminal

```text
PROGRAM SIPEKA BETE: PEMANTAU KURS ASING
1. Tambah Data Kurs
2. Tampilkan Daftar Kurs
3. Analisis & Simulasi Konversi
4. Urutkan Kurs (Bubble Sort)
5. Cari Kurs (Linear Search)
6. Reset Data
0. Keluar
Pilih menu (0-6): 2 //sebagai input

//output:

No  | Kode  | Nama Mata Uang          | Kurs Kemarin  | Kurs Hari Ini | Selisih     | Ubah (%) | Status
--------------------------------------------------------------------------------------------------------
1   | USD   | Dolar Amerika Serikat   | Rp   18386.20 | Rp   18374.85 |      -11.35 |   -0.06% | MENGUAT
2   | JPY   | Yen Jepang              | Rp     114.40 | Rp     114.55 |       +0.15 |   +0.13% | MELEMAH
3   | EUR   | Euro Uni Eropa          | Rp   19943.00 | Rp   19962.00 |      +19.00 |   +0.10% | MELEMAH 
4   | SGD   | Dolar Singapura         | Rp   14192.95 | Rp   14208.40 |      +15.45 |   +0.11% | MELEMAH 
5   | MYR   | Ringgit Malaysia        | Rp    4390.05 | Rp    4412.33 |      +22.28 |   +0.51% | MELEMAH 
```
contoh di atas adalah untuk menampilkan daftar kurs dari data yang sudah diinput, dengan catatan 5 data di atas otomatis langsung ada ya karena memang disengaja.
selain itu ada contoh lain seperti menambahkan data pada pilihan menu 1, menganalisis dan melakukan simulasi konversi pada menu 3, mengurutkan kurs pada pilihan menu 4, mencari kurs pada pilihan menu 5, reset atau menghapus semua data pada pilihan menu 6, dan keluar dari program pada pilihan menu 0.

---

Seluruh dokumen pendukung pengembangan proyek tersimpan di dalam folder docs/:

- [Usulan Masalah](docs/usulan-masalah.md)
- [Rancangan Program](docs/rancangan.md)
- [Laporan Akhir](docs/laporan.md)
- [Dokumentasi Pengujian](docs/pengujian.md)
- [Catatan Proses](docs/catatan-proses.md)
- [Pernyataan Penggunaan AI](docs/penggunaan-ai.md)

---

Demonstrasi alur utama program, penjelasan potongan kode inti, serta kendala selama pengembangan dapat ditonton melalui tautan berikut:

- Link Video Presentasi: [Tonton Video Presentasi SIPEKA BETE (Maksimal 3 Menit)](https://isi-link-video-youtube-atau-gdrive-di-sini)

---

- Keterbatasan Program: Program belum memiliki fitur penyimpanan data permanen ke berkas eksternal (.txt atau .csv), belum mendukung fitur ubah (edit) dan hapus satuan buah data, serta menggunakan batas toleransi 0.001 Rupiah untuk status STABIL.

- Sumber Pustaka dan Referensi Belajar: Program ini murni ditulis menggunakan satu pustaka standar bahasa C yaitu stdio.h tanpa pustaka tambahan. Referensi yang digunakan untuk memahami konsep dan menyusun implementasi manual meliputi:

1. Pointer dan Struct dalam Bahasa C untuk _pass-by-reference_ pada evaluasiKurs, contohData, dan tambahKurs):
   - Dokumentasi Pointer Bahasa C (cppreference): https://en.cppreference.com/w/c/language/pointer
   - Dokumentasi Struct Bahasa C (cppreference): https://en.cppreference.com/w/c/language/struct
2. Tabel Karakter ASCII untuk mengonversi huruf kapital dan huruf kecil manual melalui selisih nilai desimal 32 pada tambahKurs dan samakanTeks:
   - Referensi Tabel Karakter ASCII: https://www.asciitable.com/
3. Penanganan Input Buffer, fgets(), getchar(), dan stdin untuk mencegah input terlewati setelah scanf pada clearBuffer dan inputTeks:
   - Dokumentasi fgets() dan stdin (cppreference): https://en.cppreference.com/w/c/io/fgets
   - Dokumentasi getchar() (cppreference): https://en.cppreference.com/w/c/io/getchar
   - Panduan Membersihkan Input Buffer di C (GeeksforGeeks): https://www.geeksforgeeks.org/clearing-the-input-buffer-in-cc/
4. Algoritma Pengurutan dan Pencarian Manual untuk mengimplementasikan urutkanKurs dan mencariKurs:
   - Konsep Algoritma Bubble Sort (GeeksforGeeks): https://www.geeksforgeeks.org/bubble-sort-algorithm/
   - Konsep Algoritma Linear Search (GeeksforGeeks): https://www.geeksforgeeks.org/linear-search/
