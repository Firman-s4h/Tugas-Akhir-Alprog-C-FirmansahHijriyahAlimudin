# Dokumentasi Pengujian Program
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal

- Nama Lengkap: Firmansah Hijriyah Alimudin
- Kelas: MKB-1B
- Operating System: Ubuntu Linux
- Compiler:  Compiler GCC (`gcc -Wall -Wextra src/main.c -o program`)

---

## Tabel Hasil Pengujian Fungsional

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :---: | :--- | :--- | :--- | :---: | :--- |
| 1 | **Alur normal dengan masukan valid:**<br>Pilih menu `1`, masukkan Kode `AUD`, Nama `Dolar Australia`, Kurs Kemarin `10500`, Kurs Hari Ini `10350`. Lanjut pilih menu `2` dan menu `3` (sub-menu `1` & `2` dengan input `Rp 1000000`). | Data `AUD` tersimpan dengan selisih `-150.00` (`-1.43%`) dan status `MENGUAT`. Menu `2` menampilkan 6 baris data dalam tabel rapi. Menu `3` menampilkan rekap (3 menguat, 2 melemah, 1 stabil) serta hasil konversi `Rp 1.000.000` ke 6 valas. | Data `AUD` berhasil ditambahkan, tampil rapi di tabel menu `2`, dan hasil analisis serta simulasi konversi pada menu `3` sesuai perhitungan manual. | Berhasil | Seluruh alur utama berjalan normal tanpa error. |
| 2 | **Kondisi belum ada data (data kosong):**<br>Pilih menu `6` (Reset data), lalu secara berurutan memilih menu `2` (Tampilkan), menu `3` (Analisis), menu `4` (Urutkan), dan menu `5` (Cari). | Program tidak mengalami *crash* dan menampilkan pesan informasi bahwa data kurs masih kosong pada setiap fitur yang diakses. | Muncul pesan `[INFO] Belum ada data kurs...` pada masing-masing menu `2`, `3`, `4`, dan `5`, lalu kembali ke menu utama. | Berhasil | Penanganan array kosong (`jumlah == 0`) bekerja dengan baik. |
| 3 | **Pencarian dengan data ditemukan:**<br>Pada kondisi 5 data awal tersedia, pilih menu `5` lalu masukkan kata kunci `usd` (huruf kecil) dan uji ulang dengan `Yen`. | Program menemukan data `USD` (Dolar Amerika Serikat) dan `JPY` (Yen Jepang) meskipun penulisan huruf besar/kecil berbeda. | Program menampilkan detail lengkap `USD` dan `JPY` beserta pesan `Total ditemukan: 1 mata uang.` | Berhasil | Pencarian *case-insensitive* pada kode dan nama valas berjalan akurat. |
| 4 | **Pencarian dengan data tidak ditemukan:**<br>Pilih menu `5` lalu masukkan kata kunci `GBP`. | Program menampilkan pemberitahuan bahwa data dengan kata kunci `GBP` tidak ditemukan. | Muncul pesan `[INFO] Tidak ditemukan data kurs dengan kata kunci 'GBP'.` | Berhasil | *Linear Search* memeriksa seluruh indeks hingga akhir array. |
| 5 | **Pengurutan dari urutan awal belum teratur:**<br>Dari urutan awal acak (`USD: 15820`, `JPY: 106.20`, `EUR: 17050`, `SGD: 11850`, `MYR: 3620`), pilih menu `4` lalu pilih opsi `1` (Kurs tertinggi ke terendah). | Daftar kurs terurut rapi dari nilai kurs terbesar ke terendah: `EUR`, `USD`, `SGD`, `MYR`, lalu `JPY`. | Tabel hasil pengurutan menampilkan urutan `EUR (17050.00)`, `USD (15820.00)`, `SGD (11850.00)`, `MYR (3620.00)`, `JPY (106.20)`. | Berhasil | Algoritma *Bubble Sort* berfungsi sesuai kriteria pengurutan. |
| 6 | **Validasi pilihan menu salah (angka di luar rentang & input huruf):**<br>Pada menu utama, masukkan angka `9`, lalu coba masukkan teks `abc`. | Program menolak input, membersihkan *buffer*, menampilkan pesan error, dan meminta input ulang tanpa terjebak *infinite loop*. | Muncul pesan `[ERROR] Pilihan menu 9 tidak tersedia...` dan `[ERROR] Input tidak valid...`, lalu menu utama tampil kembali secara normal. | Berhasil | Fungsi `bersihkanBuffer()` mencegah *infinite loop* saat input non-numerik. |
| 7 | **Validasi duplikasi kode dan nilai kurs tidak valid:**<br>Pilih menu `1`, masukkan kode `usd` (sudah ada), lalu setelah memasukkan kode baru `KRW`, coba masukkan kurs kemarin `-500` dan `0`. | Program menolak kode `USD` karena duplikat, serta menolak nilai kurs `<= 0` hingga pengguna memasukkan angka positif yang valid. | Muncul pesan `[ERROR] Kode mata uang 'USD' sudah terdaftar.` dan `[ERROR] Masukkan nilai kurs yang valid (> 0).` | Berhasil | Validasi integritas data mencegah masuknya nilai kurs nol atau negatif. |
