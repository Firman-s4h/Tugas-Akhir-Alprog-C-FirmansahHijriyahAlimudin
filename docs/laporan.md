# Laporan Akhir Proyek
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal

- **Nama Lengkap:** Firmansah Hijriyah Alimudin
- **Kelas:** [Isi Kelas Anda]
- **Mata Kuliah:** Algoritma dan Pemrograman C

---

## 1. Analisis Masalah

### 1.1 Konteks dan Calon Pengguna
Dalam aktivitas sehari-hari, mahasiswa maupun masyarakat umum kerap melakukan transaksi lintas mata uang, seperti membeli perangkat lunak, membayar layanan berlangganan digital internasional, berbelanja barang hobi impor berdenominasi Dolar Amerika (USD) atau Yen Jepang (JPY), hingga menyiapkan dana perjalanan ke luar negeri. Calon pengguna program ini adalah mahasiswa dan pelaku transaksi digital mandiri yang membutuhkan aplikasi terminal ringan untuk mencatat dan mengevaluasi pergerakan nilai tukar Rupiah (IDR) terhadap mata uang asing.

### 1.2 Kesulitan dan Penanganan Saat Ini
Nilai tukar mata uang asing bersifat fluktuatif setiap harinya. Ketika pengguna hanya melihat angka kurs hari ini tanpa membandingkannya dengan hari sebelumnya, pengguna sulit menilai apakah posisi Rupiah sedang menguat atau melemah. Selama ini, pengecekan dilakukan secara terpisah melalui mesin pencari lalu dihitung satu per satu memakai kalkulator biasa, sehingga kurang efisien ketika pengguna ingin membandingkan daya beli Rupiah terhadap beberapa mata uang asing sekaligus.

### 1.3 Bukti Tahap *Empathize*
Berdasarkan pengamatan dan percakapan singkat dengan dua rekan mahasiswa yang rutin bertransaksi digital dalam mata uang USD dan JPY, diketahui bahwa mereka sering kali menunda atau justru terburu-buru melakukan pembayaran karena tidak memiliki catatan perbandingan kurs harian. Mereka membutuhkan program sederhana yang dapat langsung menghitung persentase perubahan kurs serta mensimulasikan perkiraan mata uang asing yang diperoleh dari satu nominal Rupiah tertentu.

---

## 2. Solusi dan Batasan Sistem

### 2.1 Solusi yang Dikembangkan
**SIPEKA BETE** (*Sistem Pemantau Kurs Asing Berbasis Terminal*) dikembangkan menggunakan bahasa C untuk mengelola dan menganalisis data kurs harian beberapa mata uang asing terhadap Rupiah. Setiap data kurs yang dimasukkan akan diproses otomatis untuk menghasilkan selisih nominal Rupiah, persentase perubahan harian, serta status kondisi Rupiah (`MENGUAT`, `MELEMAH`, atau `STABIL`). Pengguna juga mendapatkan rangkuman pergerakan pasar harian dan fitur simulasi konversi multi-valas.

### 2.2 Batasan Sistem
1. Program berjalan secara luring (*offline*) di terminal tanpa akses internet maupun API perbankan, sehingga data kurs dimasukkan secara manual menggunakan data simulasi.
2. Penyimpanan data bersifat sementara pada memori utama (RAM) dengan kapasitas maksimal 30 entri (`MAX_KURS = 30`) dan tidak menyimpan data ke berkas eksternal saat program ditutup.
3. Perhitungan konversi menggunakan satu acuan kurs harian tanpa memisahkan kurs jual dan kurs beli.

---

## 3. Rancangan Data dan Pembagian Fungsi

### 3.1 Rancangan Struktur Data
Program merepresentasikan setiap entitas mata uang asing menggunakan tipe data bentukan `struct KursValas` yang dihimpun dalam `array of struct` berkapasitas 30 elemen (`KursValas daftar_kurs[30]`). Saat program dijalankan, fungsi `muatDataContoh()` otomatis mengisi 5 data awal (`USD`, `JPY`, `EUR`, `SGD`, `MYR`) dalam urutan acak agar seluruh fitur analisis, pengurutan, dan pencarian dapat langsung didemonstrasikan.

```c
typedef struct {
    char kode[10];          /* Kode ISO valas, misal: USD, JPY */
    char nama_valas[35];    /* Nama mata uang asing */
    double kurs_kemarin;    /* Nilai 1 unit valas dalam Rupiah kemarin */
    double kurs_hari_ini;   /* Nilai 1 unit valas dalam Rupiah hari ini */
    double selisih_rp;      /* Selisih nominal Rupiah */
    double persen_ubah;     /* Persentase perubahan kurs (%) */
    char status_rupiah[15]; /* MENGUAT, MELEMAH, atau STABIL */
} KursValas;
```

### 3.2 Pembagian Fungsi Modular
Selain fungsi `main()` yang mengendalikan alur menu berulang (`do-while`), program dipecah menjadi **12 fungsi terpisah** dengan pembagian tugas yang jelas:
- **Modul Validasi & Utilitas:** `bersihkanBuffer()`, `bacaStringAman()`, `ubahKeKapital()`, `mengandungIgnoreCase()`, dan `cekDuplikatKode()`.
- **Modul Inisialisasi & Input/Output:** `muatDataContoh()`, `tambahKurs()`, dan `tampilkanKurs()`.
- **Modul Pengolahan Data Bermakna:** `evaluasiKurs()` untuk menghitung selisih, persentase perubahan, dan klasifikasi status Rupiah; serta `analisisDanSimulasiKurs()` untuk rekapitulasi tren pasar dan simulasi konversi nominal Rupiah ke seluruh valas.
- **Modul Pengurutan & Pencarian:** `urutkanKurs()` dan `cariKurs()`.

---

## 4. Algoritma dan Alasan Pemilihan Metode

### 4.1 Algoritma Pengolahan Data (`evaluasiKurs` & `analisisDanSimulasiKurs`)
Dalam nilai tukar terhadap Rupiah, penurunan angka kurs valas (`kurs_hari_ini < kurs_kemarin`) berarti posisi Rupiah **menguat** karena dibutuhkan lebih sedikit Rupiah untuk memperoleh 1 unit mata uang asing. Sebaliknya, kenaikan kurs valas berarti Rupiah **melemah**. Program menghitung persentase perubahan harian menggunakan rumus:

$$\text{Persentase Perubahan} = \left(\frac{\text{Kurs Hari Ini} - \text{Kurs Kemarin}}{\text{Kurs Kemarin}}\right) \times 100\%$$

Pada fitur simulasi konversi, nominal Rupiah yang diinput pengguna dibagi dengan `kurs_hari_ini` dan dibandingkan terhadap `kurs_kemarin` untuk menunjukkan selisih nilai valas yang didapat.

### 4.2 Alasan Pemilihan *Bubble Sort*
Pengurutan data pada fungsi `urutkanKurs()` diimplementasikan secara manual menggunakan **Bubble Sort** dengan dua pilihan kriteria: berdasarkan nilai kurs hari ini tertinggi ke terendah (*descending*) dan berdasarkan penguatan Rupiah terbesar (*ascending* pada `persen_ubah`). Algoritma ini dipilih karena:
1. Kapasitas data program berskala kecil (maksimal 30 data), sehingga kompleksitas $O(n^2)$ tetap dieksekusi secara instan di terminal.
2. Bekerja secara *in-place* tanpa membutuhkan alokasi memori tambahan.
3. Dilengkapi variabel penanda `ada_pertukaran` (*early exit*) sehingga perulangan langsung berhenti apabila data sudah berada dalam urutan yang tepat.

### 4.3 Alasan Pemilihan *Linear Search*
Pencarian data pada fungsi `cariKurs()` diimplementasikan secara manual menggunakan **Linear Search** yang dipadukan dengan fungsi `mengandungIgnoreCase()`. Algoritma ini dipilih karena:
1. Pengguna dapat melakukan pencarian kapan saja tanpa wajib mengurutkan data terlebih dahulu (berbeda dengan *binary search* yang mengharuskan array terurut berdasarkan kunci pencarian).
2. Mendukung pencarian pada dua atribut sekaligus (`kode` maupun `nama_valas`) serta pencocokan potongan kata (*partial match*) tanpa membedakan huruf kapital dan huruf kecil.

---

## 5. Keterbatasan Sistem dan Pengembangan Selanjutnya

Seluruh spesifikasi fungsional minimum program telah terpenuhi, namun sistem masih memiliki keterbatasan berupa belum tersedianya penyimpanan data permanen ke file eksternal (`.txt` atau `.csv`) serta fitur ubah (*edit*) dan hapus satuan data. Pada pengembangan berikutnya, program dapat dilengkapi operasi berkas standar C (`fopen`, `fprintf`, `fscanf`) agar riwayat kurs tersimpan secara permanen antar-sesi.
