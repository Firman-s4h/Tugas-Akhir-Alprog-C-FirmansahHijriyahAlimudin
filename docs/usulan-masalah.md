# Usulan Masalah
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal
- Nama Lengkap: Firmansah Hijriyah Alimudin
- Kelas: MKB-1B

---

## 1. Konteks dan Calon Pengguna
Masalah ini terjadi dalam aktivitas transaksi digital lintas negara maupun persiapan perjalanan ke luar negeri yang dilakukan secara mandiri dari rumah atau lingkungan kampus. Calon pengguna utama program ini adalah mahasiswa dan masyarakat umum yang sesekali bertransaksi menggunakan mata uang asing—seperti membeli perangkat lunak, membayar langganan layanan digital, berbelanja barang impor berdenominasi Dolar Amerika (USD) atau Yen Jepang (JPY), maupun menyiapkan uang saku sebelum bepergian ke negara tetangga (seperti Singapura atau Malaysia).

## 2. Masalah dan Cara Penanganan Saat Ini
Pengguna yang ingin bertransaksi dengan mata uang asing sering kali kesulitan menilai apakah momen saat ini tepat untuk menukarkan Rupiah (IDR). Jika hanya melihat satu angka kurs hari ini tanpa membandingkannya dengan hari sebelumnya, pengguna sulit mengetahui seberapa besar persentase penguatan atau pelemahan Rupiah. Selama ini, pengguna mengecek kurs secara terpisah melalui mesin pencari lalu menghitung perkiraan konversi satu per satu memakai kalkulator biasa, sehingga kurang praktis ketika ingin membandingkan beberapa mata uang sekaligus dan rawan salah hitung.

## 3. Bukti Tahap Empathize
Berdasarkan pengamatan dan percakapan singkat dengan dua rekan mahasiswa yang sering *top-up* untuk video game dan barang hobi dari luar negeri, mereka mengeluhkan bahwa nominal tagihan dalam Rupiah sering kali terasa lebih mahal dari perkiraan karena tidak memantau tren kenaikan kurs valas dalam dua hari terakhir. Mereka membutuhkan alat pencatat sederhana yang dapat langsung menghitung persentase perubahan kurs serta mensimulasikan berapa mata uang asing yang didapat dari sejumlah uang Rupiah yang mereka miliki.

## 4. Solusi dan Manfaat Program
Program SIPEKA BETE hadir sebagai aplikasi terminal berbasis bahasa C untuk mencatat data kurs harian beberapa mata uang asing terhadap Rupiah. Program ini secara otomatis menghitung selisih nominal Rupiah, persentase perubahan kurs, serta menentukan status posisi Rupiah (MENGUAT, MELEMAH, atau STABIL). Selain itu, program menyediakan rekapitulasi mata uang dengan pergerakan paling tajam dan fitur simulasi konversi satu nominal Rupiah ke seluruh mata uang yang tersimpan sekaligus.

## 5. Batasan Proyek
program memliki batasan pada hal-hal berikut:
1. Berjalan secara luring (offline) tanpa koneksi internet, API perbankan, atau basis data eksternal, sehingga data kurs diinput manual menggunakan data simulasi.
2. Penyimpanan data bersifat sementara di memori (RAM) dengan kapasitas maksimal 30 mata uang asing (MAX_KURS = 30).
3. Menggunakan satu nilai kurs harian untuk setiap valas (tidak memisahkan kurs jual dan kurs beli).

## 6. Rencana Struktur Data, Sorting, dan Searching
- Rencana Struktur Data: Menggunakan array of struct KursValas yang menyimpan atribut kode, nama_valas, status_rupiah, kurs_kemarin, kurs_sekarang, selisih_rp, dan persen_ubah dengan kapasitas 30 elemen serta 5 data contoh awal.
- Rencana Sorting: Menggunakan algoritma Bubble Sort buatan sendiri untuk mengurutkan daftar mata uang berdasarkan kurs hari ini tertinggi ke terendah atau berdasarkan persentase penguatan Rupiah terbesar.
- Rencana Searching: Menggunakan algoritma Linear Search buatan sendiri untuk mencari informasi kurs berdasarkan kode mata uang (misalnya USD, JPY) maupun potongan nama mata uang tanpa membedakan huruf besar dan kecil.
