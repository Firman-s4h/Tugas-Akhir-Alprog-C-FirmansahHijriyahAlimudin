# Rancangan Program
## SIPEKA BETE: Sistem Pemantau Kurs Asing Berbasis Terminal
- Nama Lengkap: Firmansah Hijriyah Alimudin
- Kelas: MKB-1B
---

## 1. Pseudocode Program

```text
ALGORITMA SIPEKA_BETE

DEKLARASI
    KONSTANTA MAX_KURS = 30

    TIPE KursValas = RECORD
        kode          : STRING[10]
        nama_valas    : STRING[35]
        status_rupiah : STRING[15]
        kurs_kemarin  : DOUBLE
        kurs_hari_ini : DOUBLE
        selisih_rp    : DOUBLE
        persen_ubah   : DOUBLE
    AKHIR RECORD

    daftar : ARRAY[0..MAX_KURS-1] DARI KursValas
    jumlah : INTEGER <- 0
    pilih  : INTEGER

PROSEDUR clearBuffer()
    SELAMA (c <- getchar()) != '\n' DAN c != EOF LAKUKAN
        /* buang sisa karakter di stdin */
    AKHIR SELAMA
AKHIR PROSEDUR

PROSEDUR salinTeks(VAR tujuan[] : CHAR, asal[] : CHAR)
    i <- 0
    SELAMA (tujuan[i] <- asal[i]) != '\0' LAKUKAN
        i <- i + 1
    AKHIR SELAMA
AKHIR PROSEDUR

FUNGSI samaTeks(a[] : CHAR, b[] : CHAR) : INTEGER
    i <- 0
    SELAMA a[i] != '\0' DAN b[i] != '\0' DAN a[i] == b[i] LAKUKAN
        i <- i + 1
    AKHIR SELAMA
    KEMBALIKAN (a[i] == b[i])
AKHIR FUNGSI

PROSEDUR inputTeks(VAR teks[] : CHAR, max : INTEGER)
    JIKA fgets(teks, max, stdin) BERHASIL MAKA
        i <- 0
        SELAMA teks[i] != '\0' DAN teks[i] != '\n' LAKUKAN
            i <- i + 1
        AKHIR SELAMA
        JIKA teks[i] == '\n' MAKA
            teks[i] <- '\0'
        LAINNYA
            PANGGIL clearBuffer()
        AKHIR JIKA
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR inputTeksWajib(label[] : CHAR, VAR teks[] : CHAR, max : INTEGER)
    ULANGI
        TAMPILKAN label
        PANGGIL inputTeks(teks, max)
        JIKA teks[0] == '\0' MAKA
            TAMPILKAN "ERROR: Input tidak boleh kosong."
        AKHIR JIKA
    SAMPAI teks[0] != '\0'
AKHIR PROSEDUR

FUNGSI inputAngkaPositif(label[] : CHAR) : DOUBLE
    ULANGI TERUS
        TAMPILKAN label
        JIKA scanf("%lf", val) == 1 DAN val > 0 DAN val <= 100000000 MAKA
            PANGGIL clearBuffer()
            KEMBALIKAN val
        AKHIR JIKA
        TAMPILKAN "ERROR: Masukkan angka valid (> 0)."
        PANGGIL clearBuffer()
    AKHIR ULANGI
AKHIR FUNGSI

FUNGSI cocokTeks(teks[] : CHAR, cari[] : CHAR) : INTEGER
    UNTUK i <- 0 HINGGA teks[i] != '\0' LAKUKAN
        j <- 0
        SELAMA teks[i + j] != '\0' DAN cari[j] != '\0' LAKUKAN
            a <- ubahKeHurufKecilASCII(teks[i + j])
            b <- ubahKeHurufKecilASCII(cari[j])
            JIKA a != b MAKA
                HENTIKAN SELAMA
            AKHIR JIKA
            j <- j + 1
        AKHIR SELAMA
        JIKA cari[j] == '\0' MAKA
            KEMBALIKAN 1
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN 0
AKHIR FUNGSI

PROSEDUR evaluasiKurs(VAR k : KursValas)
    k.selisih_rp  <- k.kurs_hari_ini - k.kurs_kemarin
    k.persen_ubah <- (k.selisih_rp / k.kurs_kemarin) * 100.0

    JIKA k.selisih_rp < -0.001 MAKA
        PANGGIL salinTeks(k.status_rupiah, "MENGUAT")
    LAIN JIKA k.selisih_rp > 0.001 MAKA
        PANGGIL salinTeks(k.status_rupiah, "MELEMAH")
    LAINNYA
        k.selisih_rp  <- 0.0
        k.persen_ubah <- 0.0
        PANGGIL salinTeks(k.status_rupiah, "STABIL")
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR muatDataContoh(VAR daftar[] : KursValas, VAR jumlah : INTEGER)
    Isi 5 data awal (USD, JPY, EUR, SGD, MYR) ke dalam daftar[]
    jumlah <- 5
    UNTUK i <- 0 HINGGA 4 LAKUKAN
        PANGGIL evaluasiKurs(daftar[i])
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tampilkanKurs(daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "INFO: Belum ada data kurs."
        KEMBALI
    AKHIR JIKA
    Cetak header tabel
    UNTUK i <- 0 HINGGA jumlah - 1 LAKUKAN
        Cetak baris data ke-(i + 1)
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tambahKurs(VAR daftar[] : KursValas, VAR jumlah : INTEGER)
    JIKA jumlah >= MAX_KURS MAKA
        TAMPILKAN "PERINGATAN: Kapasitas penuh"
        KEMBALI
    AKHIR JIKA

    ULANGI TERUS
        PANGGIL inputTeksWajib("Kode Mata Uang: ", baru.kode, sizeof(baru.kode))
        Ubah huruf kecil baru.kode menjadi kapital via selisih ASCII (-32)
        Cek duplikasi kode pada daftar[0..jumlah-1] dengan samaTeks()
        JIKA tidak duplikat MAKA
            HENTIKAN ULANGI
        AKHIR JIKA
        TAMPILKAN "ERROR: Kode sudah terdaftar."
    AKHIR ULANGI

    PANGGIL inputTeksWajib("Nama Mata Uang: ", baru.nama_valas, sizeof(baru.nama_valas))
    baru.kurs_kemarin  <- inputAngkaPositif("Kurs Kemarin (Rp): ")
    baru.kurs_hari_ini <- inputAngkaPositif("Kurs Hari Ini (Rp): ")

    PANGGIL evaluasiKurs(baru)
    daftar[jumlah] <- baru
    jumlah <- jumlah + 1
AKHIR PROSEDUR

PROSEDUR analisisDanSimulasi(daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "INFO: Belum ada data kurs."
        KEMBALI
    AKHIR JIKA

    BACA pilih (1 = Rekap Pergerakan Pasar, 2 = Simulasi Konversi Rupiah)
    JIKA pilih == 1 MAKA
        Hitung jumlah kuat, lemah, stabil, totalPersen, serta indeks idxKuat dan idxLemah
        TAMPILKAN hasil rekapitulasi dan rata-rata perubahan
    LAIN JIKA pilih == 2 MAKA
        rp <- inputAngkaPositif("Masukkan Nominal Rupiah: Rp ")
        UNTUK i <- 0 HINGGA jumlah - 1 LAKUKAN
            hariIni <- rp / daftar[i].kurs_hari_ini
            selisih <- hariIni - (rp / daftar[i].kurs_kemarin)
            TAMPILKAN daftar[i].kode, hariIni, selisih
        AKHIR UNTUK
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR urutkanKurs(VAR daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "INFO: Belum ada data kurs."
        KEMBALI
    AKHIR JIKA

    BACA pilih (1 = Kurs Hari Ini Tertinggi, 2 = Penguatan Rupiah Terbesar)
    UNTUK i <- 0 HINGGA jumlah - 2 LAKUKAN
        tukar <- 0
        UNTUK j <- 0 HINGGA jumlah - i - 2 LAKUKAN
            JIKA (pilih == 1 DAN daftar[j].kurs_hari_ini < daftar[j+1].kurs_hari_ini) ATAU
                 (pilih == 2 DAN daftar[j].persen_ubah > daftar[j+1].persen_ubah) MAKA
                TUKAR(daftar[j], daftar[j+1])
                tukar <- 1
            AKHIR JIKA
        AKHIR UNTUK
        JIKA tukar == 0 MAKA
            HENTIKAN PERULANGAN
        AKHIR JIKA
    AKHIR UNTUK
    PANGGIL tampilkanKurs(daftar, jumlah)
AKHIR PROSEDUR

PROSEDUR cariKurs(daftar[] : KursValas, jumlah : INTEGER)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "INFO: Belum ada data kurs."
        KEMBALI
    AKHIR JIKA

    PANGGIL inputTeksWajib("Masukkan Kode / Nama Valas: ", cari, sizeof(cari))
    ketemu <- 0
    UNTUK i <- 0 HINGGA jumlah - 1 LAKUKAN
        JIKA cocokTeks(daftar[i].kode, cari) == 1 ATAU cocokTeks(daftar[i].nama_valas, cari) == 1 MAKA
            TAMPILKAN detail daftar[i]
            ketemu <- ketemu + 1
        AKHIR JIKA
    AKHIR UNTUK
    JIKA ketemu == 0 MAKA
        TAMPILKAN "INFO: Kurs tidak ditemukan."
    AKHIR JIKA
AKHIR PROSEDUR

ALGORITMA UTAMA
    PANGGIL muatDataContoh(daftar, jumlah)
    ULANGI
        TAMPILKAN menu utama (0 - 6)
        BACA pilih
        PILIH pilih
            KASUS 1: PANGGIL tambahKurs(daftar, jumlah)
            KASUS 2: PANGGIL tampilkanKurs(daftar, jumlah)
            KASUS 3: PANGGIL analisisDanSimulasi(daftar, jumlah)
            KASUS 4: PANGGIL urutkanKurs(daftar, jumlah)
            KASUS 5: PANGGIL cariKurs(daftar, jumlah)
            KASUS 6: jumlah <- 0
            KASUS 0: TAMPILKAN "Terima kasih telah menggunakan SIPEKA BETE."
            SELAINNYA: TAMPILKAN "ERROR: Menu tidak tersedia."
        AKHIR PILIH
    SAMPAI pilih == 0
AKHIR ALGORITMA
```

---

## 2. Rancangan Struktur Data

Program menggunakan tipe data bentukan struct KursValas yang disimpan dalam array KursValas daftar[30]:

| Nama Atribut | Tipe Data | Keterangan dan Peran |
| :--- | :--- | :--- |
| kode | char[10] | Kode ISO mata uang asing (contoh: USD, JPY, EUR). |
| nama_valas | char[35] | Nama lengkap mata uang asing (contoh: Dolar Amerika Serikat). |
| status_rupiah | char[15] | Label kondisi Rupiah otomatis (MENGUAT, MELEMAH, atau STABIL). |
| kurs_kemarin | double | Nilai tukar 1 unit mata uang asing dalam Rupiah pada hari sebelumnya. |
| kurs_hari_ini | double | Nilai tukar 1 unit mata uang asing dalam Rupiah pada hari ini. |
| selisih_rp | double | Hasil perhitungan selisih nominal Rupiah (kurs_hari_ini - kurs_kemarin). |
| persen_ubah | double | Hasil perhitungan persentase kenaikan atau penurunan kurs (%). |

---

## 3. Daftar Fungsi dan Pembagian Tanggung Jawab

Selain fungsi utama main() yang mengatur perulangan menu do-while, program dipecah menjadi 14 fungsi buatan sendiri dengan pembagian tanggung jawab sebagai berikut:

1. clearBuffer(): Membuang sisa karakter di dalam input buffer (stdin) hingga karakter baris baru (\n) agar pembacaan input berikutnya tidak terlewati.
2. salinTeks(): Menyalin string sumber ke array tujuan karakter demi karakter secara manual tanpa pustaka string.h.
3. samaTeks(): Membandingkan kesamaan dua string secara presisi karakter demi karakter untuk validasi duplikasi kode mata uang.
4. inputTeks(): Membaca teks dari terminal memakai fgets() secara aman dan mengubah karakter baris baru (\n) menjadi penutup string (\0).
5. inputTeksWajib(): Memastikan pengguna tidak memasukkan teks kosong pada kolom wajib seperti kode valas, nama valas, maupun kata kunci pencarian.
6. inputAngkaPositif(): Memvalidasi masukan angka desimal agar berupa bilangan numerik valid di atas 0 hingga batas maksimum yang wajar.
7. cocokTeks(): Memeriksa apakah potongan kata kunci pencarian terdapat di dalam kode atau nama valas secara case-insensitive menggunakan selisih kode ASCII (+32).
8. evaluasiKurs(): Menghitung selisih nominal Rupiah, persentase perubahan kurs harian, serta menentukan label status_rupiah.
9. muatDataContoh(): Mengisi 5 data contoh awal (USD, JPY, EUR, SGD, MYR) ke dalam array saat program pertama kali dijalankan.
10. tampilkanKurs(): Mencetak seluruh data kurs yang tersimpan ke layar terminal dalam bentuk tabel yang sejajar.
11. tambahKurs(): Menangani proses penambahan data mata uang baru beserta konversi kode ke huruf kapital (-32) dan pengecekan duplikasi.
12. analisisDanSimulasi(): Mengolah data menjadi rekapitulasi tren pasar (jumlah menguat/melemah/stabil, rata-rata perubahan, pergerakan ekstrem) serta menjalankan simulasi konversi satu nominal Rupiah ke seluruh valas.
13. urutkanKurs(): Mengurutkan array daftar secara manual menggunakan algoritma Bubble Sort berdasarkan kurs hari ini tertinggi atau penguatan Rupiah terbesar.
14. cariKurs(): Mencari data kurs secara manual menggunakan algoritma Linear Search pada atribut kode maupun nama_valas.

---

## 4. Kendala Awal Purwarupa dan Upaya Perbaikannya

- Kendala yang Dihadapi: Saat menguji purwarupa awal program di VS Code pada sistem operasi Ubuntu, muncul dua kendala teknis. Pertama, pembacaan teks untuk nama mata uang pada menu tambah data sering terlewati secara otomatis setelah pengguna memasukkan pilihan menu angka karena karakter newline (\n) dari scanf() masih tertinggal di dalam buffer stdin dan langsung dibaca oleh fgets(). Kedua, saat awal mencoba kompilasi dengan nama file yang mengandung spasi, compiler gcc gagal memproses file karena menganggap spasi sebagai pemisah argumen.
- Upaya Perbaikan: Membuat fungsi bantu clearBuffer() untuk mengosongkan sisa karakter pada stdin setiap selesai memanggil scanf(), membungkus pembacaan string dengan inputTeks() dan inputTeksWajib(), serta menamai berkas kode sumber tanpa spasi (src/main.c). Setelah perbaikan tersebut, proses kompilasi dan seluruh alur input berjalan lancar tanpa hambatan.
