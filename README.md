
# SIPEKA BETE - Sistem Pemantau Kurs Asing Berbasis Terminal

Nama: Firmansah Hijriyah Alimudin 

Kelas: MKB-1B

----------------------------------------------------
## 1. Deskripsi Masalah, Pengguna, Solusi, dan Batasan

### Ringkasan Masalah
Mahasiswa maupun masyarakat umum yang sesekali melakukan transaksi lintas mata uang—seperti membeli barang impor, berlangganan layanan digital berdenominasi Dolar atau Yen, maupun menyiapkan uang saku perjalanan ke luar negeri—sering kali kesulitan membaca pergerakan nilai tukar Rupiah secara praktis. Jika hanya melihat angka kurs hari ini tanpa membandingkannya dengan hari sebelumnya, pengguna sulit menilai apakah posisi Rupiah sedang menguat atau melemah. Selain itu, menghitung perkiraan hasil penukaran Rupiah ke beberapa mata uang asing secara manual memakan waktu dan rawan salah hitung.

### Calon Pengguna
Mahasiswa, pelaku transaksi digital internasional, serta calon wisatawan yang membutuhkan pencatatan sederhana untuk memantau perubahan kurs valuta asing terhadap Rupiah (IDR) sebelum melakukan penukaran atau pembayaran.

### Solusi yang Ditawarkan
**SIPEKA BETE** adalah program berbasis terminal (*Command Line Interface*) berbahasa C yang membantu pengguna mencatat dan mengevaluasi perubahan kurs harian berbagai mata uang asing terhadap Rupiah. Program ini secara otomatis menghitung selisih nominal, persentase perubahan, serta menentukan posisi Rupiah (`MENGUAT`, `MELEMAH`, atau `STABIL`). Pengguna juga dapat melihat rangkuman pergerakan pasar harian, melakukan simulasi konversi satu nominal Rupiah ke seluruh mata uang yang tersimpan sekaligus, serta mengurutkan dan mencari data kurs dengan cepat.

### Batasan Program
1. Program berjalan secara luring (*offline*) di terminal tanpa koneksi internet, sehingga data kurs tidak diambil secara *real-time* dari server perbankan dan dimasukkan secara manual menggunakan data simulasi.
2. Penyimpanan data bersifat sementara di dalam memori (RAM) selama program dijalankan dan akan kembali ke data awal saat program ditutup.
3. Kapasitas maksimal data yang dapat ditampung adalah 30 mata uang asing (`MAX_KURS = 30`).
4. Acuan nilai tukar menggunakan satu nilai kurs harian (tidak memisahkan selisih kurs jual dan kurs beli *money changer*).

-------------------------------------------------
## 2. Daftar Fitur & Pemetaan Konsep Pemrograman

### Fitur Utama Program
1. **Tambah Data Kurs Mata Uang:** Menambahkan data valas baru lengkap dengan validasi kode mata uang (tidak boleh kosong atau duplikat) serta validasi nilai kurs (harus bernilai positif).
2. **Tampilkan Semua Daftar Kurs:** Menampilkan seluruh data kurs yang tersimpan dalam bentuk tabel rapi beserta selisih Rupiah, persentase perubahan, dan status posisi Rupiah.
3. **Analisis Pergerakan & Simulasi Konversi Rupiah:**
   - *Rekapitulasi Pasar Valas:* Menghitung jumlah mata uang di mana Rupiah sedang menguat, melemah, atau stabil, rata-rata persentase perubahan, serta mengidentifikasi valas dengan penguatan dan pelemahan Rupiah paling tajam.
   - *Simulasi Konversi Multi-Valas:* Menghitung perkiraan nilai yang diperoleh dari satu nominal Rupiah ke seluruh mata uang asing yang terdaftar sekaligus membandingkannya dengan nilai kemarin.
4. **Urutkan Daftar Kurs (*Bubble Sort*):** Mengurutkan daftar kurs berdasarkan nilai kurs hari ini tertinggi ke terendah, atau berdasarkan penguatan Rupiah terbesar.
5. **Cari Kurs Mata Uang (*Linear Search*):** Mencari data mata uang berdasarkan kode ISO (misal `USD`, `JPY`) maupun potongan nama mata uang tanpa membedakan huruf besar/kecil.
6. **Kosongkan Semua Data (*Reset*):** Menghapus seluruh data di memori untuk memulai pencatatan baru dari awal atau menguji perilaku program saat data kosong.

### Pemetaan Konsep ke Kode Program

| Konsep Pemrograman | Implementasi & Nama Elemen | Lokasi Berkas |
| :--- | :--- | :--- |
| **`struct` & `array of struct`** | `typedef struct { ... } KursValas;` dan `KursValas daftar_kurs[MAX_KURS];` (kapasitas 30, dilengkapi 5 data contoh awal pada `muatDataContoh()`) | `src/main.c` |
| **Fungsi Modular ($\ge 4$ fungsi)** | 12 fungsi terpisah di luar `main()`: `evaluasiKurs()`, `muatDataContoh()`, `tambahKurs()`, `tampilkanKurs()`, `analisisDanSimulasiKurs()`, `urutkanKurs()`, `cariKurs()`, serta 5 fungsi bantu validasi dan pengolahan teks (`bersihkanBuffer()`, `bacaStringAman()`, `ubahKeKapital()`, `mengandungIgnoreCase()`, `cekDuplikatKode()`) | `src/main.c` |
| **Pengolahan Data Bermakna** | `evaluasiKurs()` untuk menghitung selisih, persentase perubahan, dan label status (`MENGUAT`/`MELEMAH`/`STABIL`), serta `analisisDanSimulasiKurs()` untuk rekap tren dan simulasi konversi | `src/main.c` |
| **Algoritma *Sorting* Manual** | `urutkanKurs()` menggunakan algoritma **Bubble Sort** manual dengan optimasi penghentian dini (`ada_pertukaran`) tanpa fungsi pustaka `qsort()` | `src/main.c` |
| **Algoritma *Searching* Manual** | `cariKurs()` menggunakan algoritma **Linear Search** manual berbasis pencocokan *substring* *case-insensitive* (`mengandungIgnoreCase()`) tanpa `bsearch()` | `src/main.c` |
| **Validasi & Menu Berulang** | Perulangan menu utama `do-while` di dalam `main()`, pembersihan *input buffer* (`bersihkanBuffer()`), dan pengecekan batas *array* maupun rentang input | `src/main.c` |

------------------------------------------------------
## 3. Lingkungan Pengujian & Cara Menjalankan Program

### Spesifikasi Lingkungan
- **Sistem Operasi:** Ubuntu Linux (dapat juga dikompilasi di distribusi Linux lain, macOS, maupun Windows dengan MinGW/GCC)
- **Compiler:** GCC (*GNU Compiler Collection*)

### Perintah Kompilasi dan Eksekusi
Buka terminal pada direktori utama repositori ini, lalu jalankan perintah berikut:

```bash
gcc -Wall -Wextra src/main.c -o program
./program
