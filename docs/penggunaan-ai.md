# Pernyataan Penggunaan AI
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal
```
Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah diskusi brainstorming pemilihan topik baru agar tidak bentrok dengan mahasiswa lain, perancangan struktur kode bahasa C yang ringkas di bawah 200 baris hanya menggunakan pustaka stdio.h, perbaikan kendala kompilasi di terminal Ubuntu, serta perapian struktur dokumentasi; bagian yang terpengaruh adalah perancangan struktur struct KursValas, fungsi manipulasi teks berbasis kode ASCII, fungsi validasi input, implementasi algoritma Bubble Sort dan Linear Search, serta kerangka dokumentasi; kontribusi saya adalah menentukan topik akhir SIPEKA BETE, merumuskan kebutuhan fitur dan data simulasi kurs, mengompilasi serta menguji langsung seluruh skenario program di VS Code pada lingkungan Ubuntu, memverifikasi hasil perhitungan matematika konversi dan persentase perubahan kurs, serta menyusun penyesuaian akhir seluruh dokumentasi; dan cara saya memeriksa hasilnya adalah dengan mengompilasi kode menggunakan gcc -Wall -Wextra tanpa peringatan error, menjalankan seluruh menu secara manual di terminal lokal, mencocokkan keluaran persentase dan konversi program dengan perhitungan kalkulator mandiri, serta menguji kasus batas seperti data kosong dan input tidak valid.
```
---

## Daftar Prompt Paling Berpengaruh

### 1. Brainstorming Topik Baru dan Penamaan Proyek
- Pertanyaan / Perintah (Prompt): Meminta bantuan brainstorming topik alternatif yang sederhana namun memenuhi syarat pengolahan data bermakna dan Bubble Sort setelah topik sebelumnya beririsan dengan mahasiswa kelas lain, lalu mendiskusikan topik sistem pemantau kurs mata uang Rupiah terhadap mata uang asing hingga menetapkan nama SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal.
- Ringkasan Keluaran: AI memberikan variasi ide topik beserta pemetaan atribut struct, menyarankan penambahan fitur rekap penguatan/pelemahan Rupiah serta simulasi konversi multi-valas agar tidak sekadar menjadi kalkulator tunggal, dan membantu memformulasikan singkatan judul proyek.
- Bagian yang Diterima / Diubah / Ditolak: Menerima konsep perbandingan kurs kemarin dan hari ini serta fitur simulasi konversi multi-valas; menolak variasi singkatan yang terasa terlalu panjang dan mempertahankan judul SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal dengan penjelasan konteks Rupiah pada deskripsi program.
- Cara Memeriksa Hasilnya: Membandingkan topik yang dipilih dengan daftar 56 topik mahasiswa lain di kelas untuk memastikan tidak ada kesamaan, serta mencocokkannya dengan ketentuan tugas akhir.

### 2. Penyusunan dan Penyederhanaan Kode Bahasa C Hanya Menggunakan stdio.h
- Pertanyaan / Perintah (Prompt): Meminta pembuatan kerangka kode program bahasa C berbasis terminal untuk topik pemantau kurs Rupiah terhadap valas dengan algoritma manual Bubble Sort dan Linear Search, lalu meminta agar kode diringkas di bawah 200 baris (minimal 150 baris) serta hanya menggunakan pustaka stdio.h tanpa string.h dan ctype.h.
- Ringkasan Keluaran: AI menghasilkan kode C sepanjang 185 baris dengan struct KursValas (kapasitas 30), 5 data contoh awal, 14 fungsi buatan sendiri di luar main(), fungsi manipulasi teks dan konversi huruf berbasis tabel ASCII, pengolahan persentase perubahan kurs, simulasi konversi, Bubble Sort dengan early exit, serta Linear Search case-insensitive.
- Bagian yang Diterima / Diubah / Ditolak: Menerima struktur fungsi modular, logika manipulasi string manual berbasis ASCII, serta algoritma Bubble Sort dan Linear Search; menyesuaikan baris perintah kompilasi dan menguji ulang seluruh alur input di terminal lokal.
- Cara Memeriksa Hasilnya: Membaca alur setiap fungsi baris demi baris untuk memastikan hanya memakai stdio.h dan tidak memakai fungsi pustaka pengurutan/pencarian siap pakai, mengompilasi dengan flag -Wall -Wextra, dan mencocokkan hasil perhitungan program dengan kalkulator manual.

### 3. Troubleshooting Kompilasi di VS Code (Ubuntu) dan Sinkronisasi Dokumentasi
- Pertanyaan / Perintah (Prompt): Melaporkan error kompilasi di terminal VS Code Ubuntu akibat spasi pada nama file serta meminta penyusunan dan sinkronisasi seluruh berkas dokumentasi repositori agar sesuai dengan kode program final.
- Ringkasan Keluaran: AI mengidentifikasi penyebab error berasal dari spasi pada nama berkas saat dikompilasi dengan gcc, menyarankan pengubahan nama file menjadi src/main.c tanpa spasi, serta membantu menyusun draf dokumen pengujian, catatan proses, laporan, dan pernyataan penggunaan AI.
- Bagian yang Diterima / Diubah / Ditolak: Menerima solusi penamaan berkas src/main.c tanpa spasi, menyesuaikan isi catatan proses dengan kronologi pengerjaan pribadi di akun GitHub Firman-s4h, serta menyelaraskan daftar fungsi di seluruh berkas dokumentasi dengan kode versi 185 baris.
- Cara Memeriksa Hasilnya: Menjalankan kompilasi dan eksekusi ulang di terminal VS Code Ubuntu hingga berjalan lancar tanpa error, lalu memeriksa kesesuaian seluruh nama fungsi dan keluaran program pada dokumen pengujian.
