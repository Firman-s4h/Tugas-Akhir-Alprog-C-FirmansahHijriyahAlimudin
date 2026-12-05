# Catatan Proses Pengembangan
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal

- **Nama Lengkap:** Firmansah Hijriyah Alimudin
- **Kelas:** MKB-1B

---

## Entri 1 — Tahap 1: Pencarian Topik Awal dan Pembuatan Repositori GitHub
- **Tanggal:** 27 – 30 November 2026
- **Pekerjaan yang Dilakukan:** Mencari dan menetapkan topik awal proyek yaitu *Sistem Prioritas Tugas & Deadline Kuliah* pada tanggal 27 November 2026, membuat akun GitHub `Firman-s4h`, serta mempelajari konsep pemrograman modular dan mulai menyusun purwarupa kode C di VS Code hingga tanggal 30 November 2026.
- **Kendala / Keputusan:** Pada tahap eksplorasi awal di VS Code, sempat mengalami kendala kompilasi akibat penggunaan spasi pada penamaan berkas sumber serta masalah *input buffer* `scanf()` yang melewatkan pembacaan string `fgets()`. Diputuskan untuk membiasakan penamaan berkas tanpa spasi (`main.c`) dan membuat fungsi bantu pembersih *buffer* (`bersihkanBuffer()`).
- **Perubahan yang Dibuat:** Tersusunnya kerangka dasar struktur `struct`, fungsi input-output tervalidasi, serta terbentuknya akun GitHub pribadi `Firman-s4h` sebagai tempat penyimpanan proyek.

---

## Entri 2 — Tahap 2: Evaluasi Bentrok Topik dan Perombakan Total ke SIPEKA BETE
- **Tanggal:** 4 – 5 Desember 2026
- **Pekerjaan yang Dilakukan:** Melakukan pengecekan ulang daftar topik kelas, merombak keseluruhan konsep dan kode program ke topik baru **SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal** mulai 4 Desember 2026 di VS Code, serta menyusun struktur repositori GitHub (`README.md`, `src/main.c`, dan seluruh berkas dokumentasi di dalam folder `docs/`) pada 5 Desember 2026.
- **Kendala / Keputusan:** Ditemukan kendala bentrok topik utama karena alur input, proses, dan output pada topik lama (*Sistem Prioritas Tugas & Deadline Kuliah*) sama persis dengan topik yang diambil mahasiswa dari kelas A. Agar proyek tetap orisinal dan tidak beririsan dengan mahasiswa lain, diputuskan untuk merombak seluruh topik pada 4 Desember 2026 menjadi sistem pemantau kurs mata uang asing terhadap Rupiah yang dilengkapi perhitungan selisih kurs, persentase perubahan, simulasi konversi multi-valas, serta pengurutan *Bubble Sort*.
- **Perubahan yang Dibuat:** Mengganti seluruh kode pada `src/main.c` dengan struktur `struct KursValas` dan 12 fungsi modular untuk **SIPEKA BETE**, menyusun `README.md`, serta melengkapi dokumen pada folder `docs/` (`usulan-masalah.md`, `rancangan.md`, `laporan.md`, `pengujian.md`, `catatan-proses.md`, dan `penggunaan-ai.md`).
