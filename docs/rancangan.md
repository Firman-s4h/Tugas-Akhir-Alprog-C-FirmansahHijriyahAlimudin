# Rancangan Program
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal

- **Nama Lengkap:** Firmansah Hijriyah Alimudin
- **Kelas:** [Isi Kelas Anda]
- **Mata Kuliah:** Algoritma dan Pemrograman C

---

## 1. *Pseudocode* Alur Utama dan Algoritma Program

```text
ALGORITMA SIPEKA_BETE

DEKLARASI
    KONSTANTA MAX_KURS = 30

    TIPE KursValas = RECORD
        kode          : STRING[10]
        nama_valas    : STRING[35]
        kurs_kemarin  : DOUBLE
        kurs_hari_ini : DOUBLE
        selisih_rp    : DOUBLE
        persen_ubah   : DOUBLE
        status_rupiah : STRING[15]
    AKHIR RECORD

    daftar_kurs : ARRAY[0..MAX_KURS-1] DARI KursValas
    jumlah_kurs : INTEGER ← 0
    pilihan     : INTEGER

PROSEDUR evaluasiKurs(VAR k : KursValas)
    k.selisih_rp  ← k.kurs_hari_ini - k.kurs_kemarin
    k.persen_ubah ← (k.selisih_rp / k.kurs_kemarin) * 100.0

    JIKA k.selisih_rp < -0.001 MAKA
        k.status_rupiah ← "MENGUAT"
    LAIN JIKA k.selisih_rp > 0.001 MAKA
        k.status_rupiah ← "MELEMAH"
    LAINNYA
        k.selisih_rp    ← 0.0
        k.persen_ubah   ← 0.0
        k.status_rupiah ← "STABIL"
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR muatDataContoh(VAR daftar[] : KursValas, VAR jumlah : INTEGER)
    Isi 5 data awal (USD, JPY, EUR, SGD, MYR) ke dalam daftar[]
    jumlah ← 5
    UNTUK i ← 0 HINGGA jumlah - 1 LAKUKAN
        PANGGIL evaluasiKurs(daftar[i])
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tambahKurs(VAR daftar[] : KursValas, VAR jumlah : INTEGER)
    JIKA jumlah >= MAX_KURS MAKA
        TAMPILKAN "Kapasitas penyimpanan penuh"
        KEMBALI
    AKHIR JIKA

    BACA baru.kode (validasi tidak kosong & tidak duplikat)
    BACA baru.nama_valas (validasi tidak kosong)
    BACA baru.kurs_kemarin (validasi nilai > 0)
    BACA baru.kurs_hari_ini (validasi nilai > 0)

    PANGGIL evaluasiKurs(baru)
    daftar[jumlah] ← baru
    jumlah ← jumlah + 1
AKHIR PROSEDUR

PROSEDUR tampilkanKurs(daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Belum ada data kurs yang tersimpan"
        KEMBALI
    AKHIR JIKA

    UNTUK i ← 0 HINGGA jumlah - 1 LAKUKAN
        TAMPILKAN i+1, daftar[i].kode, daftar[i].nama_valas, daftar[i].kurs_kemarin,
                  daftar[i].kurs_hari_ini, daftar[i].selisih_rp, daftar[i].persen_ubah,
                  daftar[i].status_rupiah
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR analisisDanSimulasiKurs(daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Belum ada data kurs untuk dianalisis"
        KEMBALI
    AKHIR JIKA

    BACA sub_pilihan (1 = Rekap Pergerakan Pasar, 2 = Simulasi Konversi Rupiah)
    JIKA sub_pilihan == 1 MAKA
        Hitung jumlah status MENGUAT, MELEMAH, STABIL, serta rata-rata persen_ubah
        Cari indeks dengan penguatan Rupiah terbesar (persen_ubah terkecil)
        Cari indeks dengan pelemahan Rupiah terbesar (persen_ubah terbesar)
        TAMPILKAN hasil rekapitulasi
    LAIN JIKA sub_pilihan == 2 MAKA
        BACA nominal_rp (validasi > 0)
        UNTUK i ← 0 HINGGA jumlah - 1 LAKUKAN
            hasil_hari_ini ← nominal_rp / daftar[i].kurs_hari_ini
            hasil_kemarin  ← nominal_rp / daftar[i].kurs_kemarin
            selisih_valas  ← hasil_hari_ini - hasil_kemarin
            TAMPILKAN daftar[i].kode, hasil_hari_ini, selisih_valas
        AKHIR UNTUK
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR urutkanKurs(VAR daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Belum ada data kurs untuk diurutkan"
        KEMBALI
    AKHIR JIKA

    BACA kriteria (1 = Kurs Hari Ini Tertinggi, 2 = Penguatan Rupiah Terbesar)
    UNTUK i ← 0 HINGGA jumlah - 2 LAKUKAN
        ada_pertukaran ← SALAH
        UNTUK j ← 0 HINGGA jumlah - i - 2 LAKUKAN
            perlu_tukar ← SALAH
            JIKA kriteria == 1 DAN daftar[j].kurs_hari_ini < daftar[j+1].kurs_hari_ini MAKA
                perlu_tukar ← BENAR
            LAIN JIKA kriteria == 2 DAN daftar[j].persen_ubah > daftar[j+1].persen_ubah MAKA
                perlu_tukar ← BENAR
            AKHIR JIKA

            JIKA perlu_tukar == BENAR MAKA
                TUKAR(daftar[j], daftar[j+1])
                ada_pertukaran ← BENAR
            AKHIR JIKA
        AKHIR UNTUK

        JIKA ada_pertukaran == SALAH MAKA
            HENTIKAN PERULANGAN
        AKHIR JIKA
    AKHIR UNTUK
    PANGGIL tampilkanKurs(daftar, jumlah)
AKHIR PROSEDUR

PROSEDUR cariKurs(daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Belum ada data kurs untuk dicari"
        KEMBALI
    AKHIR JIKA

    BACA kata_kunci (validasi tidak kosong)
    ditemukan ← 0
    UNTUK i ← 0 HINGGA jumlah - 1 LAKUKAN
        JIKA mengandungIgnoreCase(daftar[i].kode, kata_kunci) ATAU
             mengandungIgnoreCase(daftar[i].nama_valas, kata_kunci) MAKA
            TAMPILKAN detail daftar[i]
            ditemukan ← ditemukan + 1
        AKHIR JIKA
    AKHIR UNTUK

    JIKA ditemukan == 0 MAKA
        TAMPILKAN "Data tidak ditemukan"
    AKHIR JIKA
AKHIR PROSEDUR

ALGORITMA UTAMA
    PANGGIL muatDataContoh(daftar_kurs, jumlah_kurs)
    ULANGI
        TAMPILKAN menu utama (0 - 6)
        BACA pilihan
        PILIH pilihan
            KASUS 1: PANGGIL tambahKurs(daftar_kurs, jumlah_kurs)
            KASUS 2: PANGGIL tampilkanKurs(daftar_kurs, jumlah_kurs)
            KASUS 3: PANGGIL analisisDanSimulasiKurs(daftar_kurs, jumlah_kurs)
            KASUS 4: PANGGIL urutkanKurs(daftar_kurs, jumlah_kurs)
            KASUS 5: PANGGIL cariKurs(daftar_kurs, jumlah_kurs)
            KASUS 6: jumlah_kurs ← 0
            KASUS 0: TAMPILKAN pesan keluar
            SELAINNYA: TAMPILKAN pesan error pilihan tidak tersedia
        AKHIR PILIH
    SAMPAI pilihan == 0
AKHIR ALGORITMA
```

---

## 2. Rancangan Struktur Data (`struct`)

Program menggunakan tipe data bentukan `struct KursValas` yang disimpan dalam array `KursValas daftar_kurs[30]`:

| Nama Atribut | Tipe Data | Keterangan & Peran |
| :--- | :--- | :--- |
| `kode` | `char[10]` | Kode ISO mata uang asing (contoh: `USD`, `JPY`, `EUR`). |
| `nama_valas` | `char[35]` | Nama lengkap mata uang asing (contoh: `Dolar Amerika Serikat`). |
| `kurs_kemarin` | `double` | Nilai tukar 1 unit mata uang asing dalam Rupiah pada hari sebelumnya. |
| `kurs_hari_ini` | `double` | Nilai tukar 1 unit mata uang asing dalam Rupiah pada hari ini. |
| `selisih_rp` | `double` | Hasil perhitungan selisih nominal Rupiah (`kurs_hari_ini - kurs_kemarin`). |
| `persen_ubah` | `double` | Hasil perhitungan persentase kenaikan/penurunan kurs (%). |
| `status_rupiah` | `char[15]` | Label kondisi Rupiah otomatis (`MENGUAT`, `MELEMAH`, atau `STABIL`). |

---

## 3. Daftar Fungsi dan Pembagian Tanggung Jawab

Selain fungsi `main()` yang mengatur perulangan menu utama menggunakan `do-while`, program dipecah menjadi **12 fungsi modular**:

1. **`bersihkanBuffer()`**: Membersihkan sisa karakter pada *input buffer* (`stdin`) hingga karakter baris baru (`\n`) agar pembacaan input berikutnya tidak terlewati.
2. **`bacaStringAman()`**: Membaca input teks menggunakan `fgets()` secara aman dan menghapus karakter `\n` di akhir string.
3. **`ubahKeKapital()`**: Mengonversi huruf kecil pada input kode valas menjadi huruf kapital secara otomatis (misal `usd` menjadi `USD`).
4. **`mengandungIgnoreCase()`**: Memeriksa apakah *substring* kata kunci pencarian terdapat di dalam teks target tanpa membedakan huruf besar dan kecil.
5. **`cekDuplikatKode()`**: Mengecek apakah kode mata uang yang akan ditambahkan sudah ada di dalam array untuk mencegah duplikasi data.
6. **`evaluasiKurs()`**: Menghitung selisih nominal Rupiah, persentase perubahan kurs harian, dan menentukan label `status_rupiah`.
7. **`muatDataContoh()`**: Mengisi 5 data awal (`USD`, `JPY`, `EUR`, `SGD`, `MYR`) ke dalam array saat program pertama kali dijalankan untuk kebutuhan demonstrasi.
8. **`tambahKurs()`**: Menangani penambahan data mata uang baru lengkap dengan validasi kode kosong, duplikasi kode, dan rentang nilai kurs (`> 0`).
9. **`tampilkanKurs()`**: Menampilkan seluruh data kurs yang tersimpan dalam format tabel terminal yang rapi dan sejajar.
10. **`analisisDanSimulasiKurs()`**: Mengolah data menjadi rekapitulasi jumlah mata uang yang menguat/melemah/stabil, mengidentifikasi pergerakan paling tajam, serta menjalankan simulasi konversi satu nominal Rupiah ke seluruh valas.
11. **`urutkanKurs()`**: Mengurutkan data kurs secara manual menggunakan algoritma **Bubble Sort** berdasarkan kurs hari ini tertinggi atau penguatan Rupiah terbesar.
12. **`cariKurs()`**: Mencari data kurs berdasarkan kode maupun potongan nama mata uang secara manual menggunakan algoritma **Linear Search**.

---

## 4. Kendala Awal Purwarupa dan Upaya Perbaikannya

- **Kendala yang Dihadapi:** Saat menguji purwarupa awal program di VS Code pada sistem operasi Ubuntu, muncul dua kendala teknis. Pertama, input teks untuk nama mata uang pada menu tambah data (`tambahKurs`) sering terlewati secara otomatis setelah pengguna mengetikkan angka pilihan menu karena karakter *newline* (`\n`) dari `scanf()` masih tertinggal di dalam *buffer* `stdin` dan langsung terbaca oleh `fgets()`. Kedua, saat awal mencoba kompilasi dengan nama file yang mengandung spasi, *compiler* `gcc` gagal memproses file karena menganggap spasi sebagai pemisah argumen.
- **Upaya Perbaikan:** Membuat fungsi bantu `bersihkanBuffer()` untuk mengosongkan sisa karakter pada `stdin` setiap selesai menggunakan `scanf()`, membungkus pembacaan string dengan `bacaStringAman()`, serta menamai berkas kode sumber tanpa spasi (`src/main.c`). Setelah perbaikan tersebut, proses kompilasi dan alur input berjalan lancar tanpa hambatan.
