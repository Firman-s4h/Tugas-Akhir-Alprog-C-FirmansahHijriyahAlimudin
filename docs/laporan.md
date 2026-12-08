# Laporan Akhir Proyek
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal

- Nama Lengkap: Firmansah Hijriyah Alimudin
- Kelas: MKB-1B
---

## 1. Analisis Masalah

### 1.1 Konteks dan Calon Pengguna
Dalam aktivitas sehari-hari, mahasiswa maupun masyarakat umum kerap bersinggungan dengan transaksi lintas mata uang, seperti pembelian perangkat lunak, pembayaran layanan berlangganan digital internasional, berbelanja barang hobi impor berdenominasi Dolar Amerika atau Yen Jepang, hingga menyiapkan dana perjalanan ke luar negeri. Calon pengguna program ini adalah mahasiswa dan pelaku transaksi digital mandiri yang membutuhkan aplikasi terminal ringan untuk mencatat dan mengevaluasi pergerakan nilai tukar Rupiah terhadap mata uang asing.

### 1.2 Kesulitan dan Penanganan Saat Ini
Nilai tukar mata uang asing berubah-ubah setiap harinya. Ketika pengguna hanya melihat angka kurs hari ini tanpa membandingkannya dengan hari sebelumnya, pengguna sulit menilai apakah posisi Rupiah sedang menguat atau melemah. Selama ini, pengecekan dilakukan secara terpisah melalui mesin pencari lalu dihitung satu per satu memakai kalkulator biasa, sehingga kurang efisien ketika pengguna ingin membandingkan daya beli Rupiah terhadap beberapa mata uang asing sekaligus.

### 1.3 Bukti Tahap Empathize
Berdasarkan pengamatan dan percakapan singkat dengan seorang mahasiswa luar negeri dan juga pelaku transaksi digital contohnya seperti wisatawan yang ingin bermain ke Indonesia dan memerlukan gambaran nilai mata uang mereka terhadap kurs rupiah, membantu mereka merencanakan perjalanan. selain itu juga berguna buat masyarakat Indonesia yang ingin berpergian ke luar negeri dan mengecek nilai-nilai kurs asing dengan menggunakan program SIPEKA BETE.

---

## 2. Solusi dan Batasan Sistem

### 2.1 Solusi yang Dikembangkan
SIPEKA BETE (Sistem Pemantau Kurs Asing Berbasis Terminal) dikembangkan menggunakan bahasa C (murni memakai pustaka standar stdio.h) untuk mengelola dan menganalisis data kurs harian beberapa mata uang asing terhadap Rupiah. Setiap data kurs yang dimasukkan akan diproses otomatis untuk menghasilkan selisih nominal Rupiah, persentase perubahan harian, serta status kondisi Rupiah (MENGUAT, MELEMAH, atau STABIL). Pengguna juga mendapatkan rangkuman pergerakan pasar harian dan fitur simulasi konversi multi-valas.

### 2.2 Batasan Sistem
1. Program beroperasi secara luring (offline) di terminal tanpa akses internet, API perbankan, maupun basis data, sehingga data nilai tukar diinput manual menggunakan data simulasi.
2. Penyimpanan data bersifat sementara pada memori utama (RAM) dengan batas maksimum 30 entri (MAX_KURS = 30) dan tidak menyimpan data ke berkas eksternal saat program ditutup.
3. Perhitungan konversi menggunakan satu acuan kurs harian tanpa membedakan kurs jual dan kurs beli.

---

## 3. Rancangan Data dan Pembagian Fungsi

### 3.1 Rancangan Struktur Data
Program merepresentasikan setiap entitas mata uang asing menggunakan tipe data bentukan struct KursValas yang dihimpun dalam array of struct berkapasitas 30 elemen (KursValas daftar[30]). Saat program dijalankan, fungsi muatDataContoh() otomatis mengisi 5 data awal (USD, JPY, EUR, SGD, MYR) dalam urutan acak agar seluruh fitur analisis, pengurutan, dan pencarian dapat langsung didemonstrasikan.

```c
typedef struct {
    char kode[10], nama_valas[35], status_rupiah[15];
    double kurs_kemarin, kurs_sekarang, selisih_rp, persen_ubah;
} KursValas;
```

### 3.2 Pembagian Fungsi Modular
Selain fungsi main() yang mengendalikan alur menu berulang (do-while), program dipecah menjadi 14 fungsi buatan sendiri dengan pembagian tanggung jawab yang jelas:
- Modul Pengolahan Teks Manual dan Buffer: clearBuffer(), salinTeks(), teksSama(), dan samakanTeks() untuk menggantikan fungsi manipulasi string dan konversi huruf ASCII tanpa bergantung pada pustaka tambahan.
- Modul Validasi Input: inputTeks(), periksaInput(), dan inputAngkaPositif() untuk mencegah input kosong maupun nilai di luar rentang.
- Modul Inisialisasi dan Input/Output: contohData(), tambahKurs(), dan tampilkanKurs().
- Modul Pengolahan Data Bermakna: evaluasiKurs() untuk menghitung selisih, persentase perubahan, dan klasifikasi status Rupiah; serta analisisSimulasi() untuk rekapitulasi tren pasar dan simulasi konversi nominal Rupiah ke seluruh valas.
- Modul Pengurutan dan Pencarian: urutkanKurs() dan mencariKurs().

---

## 4. Algoritma dan Alasan Pemilihan Metode

### 4.1 Algoritma Pengolahan Data
Dalam nilai tukar terhadap Rupiah, penurunan angka kurs valas (kurs_sekarang < kurs_kemarin) berarti posisi Rupiah menguat karena dibutuhkan lebih sedikit Rupiah untuk memperoleh 1 unit mata uang asing. Sebaliknya, kenaikan kurs valas berarti Rupiah melemah. Program menghitung selisih nominal (kurs_sekarang - kurs_kemarin) dan persentase perubahan harian ((selisih_rp / kurs_kemarin) * 100.0). Pada fitur simulasi konversi, nominal Rupiah yang diinput pengguna dibagi dengan kurs_hari_ini dan dibandingkan terhadap kurs_kemarin untuk menunjukkan selisih nilai valas yang didapat.

### 4.2 Alasan Pemilihan Bubble Sort
Pengurutan data pada fungsi urutkanKurs() diimplementasikan secara manual menggunakan Bubble Sort dengan dua pilihan kriteria: berdasarkan nilai kurs hari ini tertinggi ke terendah (descending) dan berdasarkan penguatan Rupiah terbesar (ascending pada persen_ubah). Algoritma ini dipilih karena:
1. Kapasitas data program berskala kecil (maksimal 30 data), sehingga kompleksitas O(n^2) tetap dieksekusi secara instan di terminal.
2. Bekerja secara in-place tanpa membutuhkan alokasi memori tambahan.
3. Dilengkapi variabel penanda tukar (early exit) sehingga perulangan langsung berhenti apabila daftar kurs sudah berada dalam urutan yang tepat.

### 4.3 Alasan Pemilihan Linear Search
Pencarian data pada fungsi cariKurs() diimplementasikan secara manual menggunakan Linear Search yang dipadukan dengan fungsi cocokTeks(). Algoritma ini dipilih karena:
1. Pengguna dapat melakukan pencarian kapan saja tanpa wajib mengurutkan data terlebih dahulu (berbeda dengan binary search yang mengharuskan array terurut berdasarkan kunci pencarian).
2. Mendukung pencarian pada dua atribut sekaligus (kode maupun nama_valas) serta pencocokan potongan kata (partial match) tanpa membedakan huruf kapital dan huruf kecil.

---

## 5. Keterbatasan Sistem dan Pengembangan Selanjutnya

Seluruh spesifikasi fungsional minimum program telah terpenuhi, namun sistem masih memiliki keterbatasan berupa belum tersedianya penyimpanan data permanen ke file eksternal (.txt atau .csv), belum tersedianya fitur ubah (edit) dan hapus satuan data, serta penggunaan batas toleransi selisih 0.001 Rupiah untuk menetapkan status STABIL. Pada pengembangan berikutnya, program dapat dilengkapi operasi berkas standar C (fopen, fprintf, fscanf) agar riwayat kurs tersimpan secara permanen antar-sesi.
