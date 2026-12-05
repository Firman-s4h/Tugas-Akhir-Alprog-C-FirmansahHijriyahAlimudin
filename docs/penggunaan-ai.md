# Pernyataan Penggunaan AI — Tahap 3

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah diskusi brainstorming pemilihan topik proyek agar tidak beririsan dengan topik lain, penyusunan kerangka awal struktur kode bahasa C beserta perbaikan kendala kompilasi di terminal Ubuntu, serta perapian struktur dokumentasi; bagian yang terpengaruh adalah perancangan struktur `struct KursValas`, fungsi validasi *input buffer*, implementasi algoritma *Bubble Sort* dan *Linear Search*, serta kerangka laporan; kontribusi saya adalah menentukan topik akhir **SIPEKA BETE**, merumuskan kebutuhan fitur dan data simulasi kurs, mengompilasi serta menguji langsung seluruh skenario program di VS Code pada lingkungan Ubuntu, memverifikasi hasil perhitungan matematika konversi dan persentase perubahan kurs, serta menyusun penyesuaian akhir seluruh dokumentasi; dan cara saya memeriksa hasilnya adalah dengan mengompilasi kode menggunakan `gcc -Wall -Wextra` tanpa peringatan error, menjalankan seluruh menu secara manual di terminal lokal, mencocokkan keluaran persentase dan konversi program dengan perhitungan kalkulator mandiri, serta menguji kasus batas seperti data kosong dan input tidak valid.

---

## Daftar Interaksi (*Prompt*) Paling Berpengaruh

### 1. *Brainstorming* Topik dan Penamaan Proyek
- **Perintah (*Prompt*):** Meminta bantuan *brainstorming* topik alternatif yang sederhana namun memenuhi syarat pengolahan data bermakna dan *Bubble Sort*, kemudian mendiskusikan topik sistem pemantau kurs mata uang Rupiah terhadap mata uang asing hingga menetapkan nama *SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal*.
- **Ringkasan Keluaran:** AI memberikan beberapa variasi ide topik beserta pemetaan atribut `struct`, menyarankan penambahan fitur rekap penguatan/pelemahan Rupiah serta simulasi konversi multi-valas agar tidak sekadar menjadi kalkulator tunggal, dan membantu memformulasikan singkatan judul proyek.
- **Bagian yang Diterima / Diubah / Ditolak:** Menerima konsep perbandingan kurs kemarin dan hari ini serta fitur simulasi konversi multi-valas; menolak variasi singkatan yang terasa terlalu panjang dan mempertahankan judul *SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal* yang dilengkapi penjelasan konteks Rupiah pada deskripsi program.
- **Cara Memeriksa Hasilnya:** Membandingkan topik yang dipilih dengan daftar 56 topik mahasiswa lain di kelas untuk memastikan tidak ada kesamaan, serta mencocokkannya dengan rubrik ketentuan tugas akhir.

### 2. Penyusunan Kerangka Kode Bahasa C dengan *Bubble Sort* dan *Linear Search*
- **Perintah (*Prompt*):** Meminta pembuatan kerangka kode program bahasa C berbasis terminal yang rapi dan modular untuk topik pemantau kurs Rupiah terhadap valas dengan algoritma pengurutan manual *Bubble Sort* dan pencarian manual *Linear Search*.
- **Ringkasan Keluaran:** AI menghasilkan struktur kode C lengkap dengan `struct KursValas` (kapasitas 30), 5 data contoh awal, 12 fungsi terpisah di luar `main()`, validasi input, pengolahan persentase perubahan kurs, simulasi konversi, *Bubble Sort* dengan optimasi *early exit*, serta *Linear Search* *case-insensitive*.
- **Bagian yang Diterima / Diubah / Ditolak:** Menerima struktur modular fungsi, logika `evaluasiKurs()`, serta algoritma *Bubble Sort* dan *Linear Search*; menyesuaikan identitas judul proyek di dalam banner menu terminal dan menguji ulang seluruh alur input agar sesuai dengan kebutuhan demonstrasi.
- **Cara Memeriksa Hasilnya:** Membaca alur tiap fungsi baris demi baris untuk memastikan tidak ada penggunaan pustaka `qsort()`/`bsearch()`, mengompilasi dengan flag `-Wall -Wextra`, dan memverifikasi hasil perhitungan program menggunakan kalkulator manual.

### 3. *Troubleshooting* Kompilasi di VS Code (Ubuntu) dan Pengujian Program
- **Perintah (*Prompt*):** Melaporkan tangkapan layar error kompilasi di terminal VS Code Ubuntu (`gcc: fatal error: input file 'Tugas' is the same as output file`) serta menanyakan langkah pengujian dan dokumentasi yang dibutuhkan.
- **Ringkasan Keluaran:** AI mengidentifikasi penyebab error berasal dari spasi pada nama berkas `Tugas Akhir.c` saat dijalankan melalui perintah otomatis VS Code, menyarankan pengubahan nama file menjadi `main.c` tanpa spasi, serta memberikan panduan perintah `gcc` dan daftar kelengkapan dokumentasi.
- **Bagian yang Diterima / Diubah / Ditolak:** Menerima solusi penghapusan spasi pada nama berkas sumber (`src/main.c`) dan menyusun ulang struktur folder repositori sesuai templat resmi tugas akhir.
- **Cara Memeriksa Hasilnya:** Mengganti nama file menjadi `main.c`, menjalankan ulang kompilasi dan eksekusi di terminal VS Code Ubuntu hingga program berjalan lancar tanpa pesan error, lalu mencatat hasil uji ke dalam dokumen pengujian.
