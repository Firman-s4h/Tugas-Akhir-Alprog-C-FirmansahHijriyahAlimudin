# Usulan Masalah — Tahap 1

- **Judul Proyek:** SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal
- **Nama Lengkap:** Firmansah Hijriyah Alimudin
- **Kelas:** [Isi Kelas Anda]

---

## 1. Konteks dan Calon Pengguna
Masalah ini terjadi dalam aktivitas transaksi digital lintas negara maupun persiapan perjalanan ke luar negeri yang dilakukan secara mandiri dari rumah atau lingkungan kampus. Calon pengguna utama program ini adalah **mahasiswa dan masyarakat umum** yang sesekali bertransaksi menggunakan mata uang asing—seperti membeli perangkat lunak, membayar langganan layanan digital, berbelanja barang impor berdenominasi Dolar (USD) atau Yen (JPY), maupun menyiapkan uang saku sebelum bepergian ke negara tetangga (seperti Singapura atau Malaysia).

## 2. Masalah dan Cara Penanganan Saat Ini
Pengguna yang ingin bertransaksi dengan mata uang asing sering kali kesulitan menilai apakah momen saat ini tepat untuk menukarkan Rupiah (IDR). Jika hanya melihat satu angka kurs hari ini tanpa membandingkannya dengan hari sebelumnya, pengguna sulit mengetahui seberapa besar persentase penguatan atau pelemahan Rupiah. Selama ini, pengguna hanya mengecek kurs melalui mesin pencari lalu menghitung perkiraan konversi satu per satu menggunakan kalkulator biasa, sehingga kurang praktis ketika ingin membandingkan beberapa mata uang sekaligus dan rawan salah hitung.

## 3. Bukti Tahap *Empathize*
Berdasarkan pengamatan dan percakapan singkat dengan dua rekan mahasiswa yang sering membeli gim dan barang hobi dari luar negeri, mereka mengeluhkan bahwa nominal tagihan dalam Rupiah sering kali terasa lebih mahal dari perkiraan karena tidak memantau tren kenaikan kurs valas dalam dua hari terakhir. Mereka membutuhkan alat pencatat sederhana yang bisa langsung menghitung persentase perubahan kurs serta mensimulasikan berapa mata uang asing yang didapat dari sejumlah uang Rupiah yang mereka miliki.

## 4. Solusi dan Manfaat Program
Program **SIPEKA BETE** hadir sebagai aplikasi terminal berbasis bahasa C untuk mencatat data kurs harian beberapa mata uang asing terhadap Rupiah. Program ini secara otomatis menghitung selisih nominal Rupiah, persentase perubahan kurs, serta menentukan status posisi Rupiah (`MENGUAT`, `MELEMAH`, atau `STABIL`). Selain itu, program menyediakan rekapitulasi mata uang dengan pergerakan paling tajam dan fitur simulasi konversi satu nominal Rupiah ke seluruh mata uang yang tersimpan sekaligus.

## 5. Batasan Proyek
Agar ruang lingkup proyek tetap realistis dan sesuai ketentuan tugas, program dibatasi pada hal-hal berikut:
1. Berjalan secara luring (*offline*) tanpa koneksi internet atau API perbankan, sehingga data kurs diinput manual menggunakan data simulasi.
2. Penyimpanan data bersifat sementara di memori (RAM) dengan kapasitas maksimal 30 mata uang asing (`MAX_KURS = 30`).
3. Menggunakan satu nilai kurs harian untuk setiap valas (tidak memisahkan kurs jual dan kurs beli).

## 6. Rencana Struktur Data, *Sorting*, dan *Searching*
- **Struktur Data:** Menggunakan `array of struct KursValas` yang menyimpan atribut `kode`, `nama_valas`, `kurs_kemarin`, `kurs_hari_ini`, serta atribut hasil pengolahan otomatis yaitu `selisih_rp`, `persen_ubah`, dan `status_rupiah`.
- **Rencana *Sorting*:** Menggunakan algoritma **Bubble Sort** untuk mengurutkan daftar mata uang berdasarkan nilai kurs hari ini tertinggi ke terendah atau berdasarkan persentase penguatan Rupiah terbesar.
- **Rencana *Searching*:** Menggunakan algoritma **Linear Search** untuk mencari informasi kurs berdasarkan kode mata uang (misalnya `USD`, `JPY`) maupun potongan nama mata uang tanpa membedakan huruf besar dan kecil.
