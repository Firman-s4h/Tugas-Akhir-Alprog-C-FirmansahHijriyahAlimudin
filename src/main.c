//copy perintah di bawah ini dan paste ke terminal ketika di-run
// gcc "Tugas Akhir.c" -o program && ./program 

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_KURS 30

/* Struktur data utama untuk merepresentasikan entitas kurs mata uang asing */
typedef struct {
    char kode[10];          /* Kode ISO mata uang, misal: USD, JPY, EUR */
    char nama_valas[35];    /* Nama mata uang asing */
    double kurs_kemarin;    /* Nilai 1 unit valas dalam Rupiah (hari sebelumnya) */
    double kurs_hari_ini;   /* Nilai 1 unit valas dalam Rupiah (hari ini) */
    double selisih_rp;      /* Selisih nominal Rupiah (kurs_hari_ini - kurs_kemarin) */
    double persen_ubah;     /* Persentase perubahan kurs (%) */
    char status_rupiah[15]; /* MENGUAT, MELEMAH, atau STABIL */
} KursValas;

/* =========================================================================
   FUNGSI BANTU INPUT, VALIDASI & PENGOLAHAN TEKS
   ========================================================================= */

/* Membersihkan sisa karakter di buffer stdin agar pembacaan berikutnya aman */
void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* buang karakter sisa */
    }
}

/* Membaca string dengan aman dan menghapus karakter newline (\n) */
void bacaStringAman(char *buffer, int ukuran) {
    if (fgets(buffer, ukuran, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            bersihkanBuffer();
        }
    }
}

/* Mengubah seluruh huruf kode mata uang menjadi huruf kapital (misal: usd -> USD) */
void ubahKeKapital(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

/* Memeriksa apakah substring 'cari' terdapat dalam 'teks' (case-insensitive) */
int mengandungIgnoreCase(const char *teks, const char *cari) {
    if (*cari == '\0') {
        return 1;
    }
    for (int i = 0; teks[i] != '\0'; i++) {
        int j = 0;
        while (teks[i + j] != '\0' && cari[j] != '\0' &&
               tolower((unsigned char)teks[i + j]) == tolower((unsigned char)cari[j])) {
            j++;
        }
        if (cari[j] == '\0') {
            return 1;
        }
    }
    return 0;
}

/* Memeriksa apakah kode mata uang sudah terdaftar agar tidak duplikat */
int cekDuplikatKode(const KursValas daftar[], int jumlah, const char *kode) {
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(daftar[i].kode, kode) == 0) {
            return 1;
        }
    }
    return 0;
}

/* =========================================================================
   FUNGSI INTI PROGRAM (SESUAI KETENTUAN TUGAS AKHIR)
   ========================================================================= */

/* 1. Menghitung selisih kurs, persentase perubahan, dan status posisi Rupiah */
void evaluasiKurs(KursValas *k) {
    k->selisih_rp = k->kurs_hari_ini - k->kurs_kemarin;
    k->persen_ubah = (k->selisih_rp / k->kurs_kemarin) * 100.0;

    /* Jika harga valas turun, Rupiah menguat; jika harga valas naik, Rupiah melemah */
    if (k->selisih_rp < -0.001) {
        strcpy(k->status_rupiah, "MENGUAT");
    } else if (k->selisih_rp > 0.001) {
        strcpy(k->status_rupiah, "MELEMAH");
    } else {
        k->selisih_rp = 0.0;
        k->persen_ubah = 0.0;
        strcpy(k->status_rupiah, "STABIL");
    }
}

/* 2. Memuat 5 data kurs contoh (urutan sengaja acak untuk demonstrasi Bubble Sort) */
void muatDataContoh(KursValas daftar[], int *jumlah) {
    KursValas contoh[5] = {
        {"USD", "Dolar Amerika Serikat", 15950.00, 15820.00, 0.0, 0.0, ""},
        {"JPY", "Yen Jepang", 104.50, 106.20, 0.0, 0.0, ""},
        {"EUR", "Euro Uni Eropa", 17200.00, 17050.00, 0.0, 0.0, ""},
        {"SGD", "Dolar Singapura", 11850.00, 11850.00, 0.0, 0.0, ""},
        {"MYR", "Ringgit Malaysia", 3580.00, 3620.00, 0.0, 0.0, ""}
    };

    *jumlah = 5;
    for (int i = 0; i < *jumlah; i++) {
        daftar[i] = contoh[i];
        evaluasiKurs(&daftar[i]);
    }
}

/* 3. Fitur Tambah Data Kurs Valas dengan validasi lengkap */
void tambahKurs(KursValas daftar[], int *jumlah) {
    if (*jumlah >= MAX_KURS) {
        printf("\n[PERINGATAN] Kapasitas penyimpanan penuh (maksimal %d mata uang).\n", MAX_KURS);
        return;
    }

    KursValas baru;
    printf("\n--- TAMBAH DATA KURS MATA UANG ASING ---\n");

    while (1) {
        printf("Kode Mata Uang (misal AUD, GBP) : ");
        bacaStringAman(baru.kode, sizeof(baru.kode));
        ubahKeKapital(baru.kode);

        if (strlen(baru.kode) == 0) {
            printf("ERROR: Kode mata uang tidak boleh kosong.\n");
        } else if (cekDuplikatKode(daftar, *jumlah, baru.kode)) {
            printf("ERROR: Kode mata uang '%s' sudah terdaftar.\n", baru.kode);
        } else {
            break;
        }
    }

    do {
        printf("Nama Mata Uang                  : ");
        bacaStringAman(baru.nama_valas, sizeof(baru.nama_valas));
        if (strlen(baru.nama_valas) == 0) {
            printf("ERROR: Nama mata uang tidak boleh kosong.\n");
        }
    } while (strlen(baru.nama_valas) == 0);

    while (1) {
        printf("Kurs Kemarin (dalam Rupiah)     : Rp ");
        if (scanf("%lf", &baru.kurs_kemarin) == 1 &&
            baru.kurs_kemarin > 0.0 && baru.kurs_kemarin <= 100000000.0) {
            bersihkanBuffer();
            break;
        }
        printf("ERROR: Masukkan nilai kurs yang valid (> 0).\n");
        bersihkanBuffer();
    }

    while (1) {
        printf("Kurs Hari Ini (dalam Rupiah)    : Rp ");
        if (scanf("%lf", &baru.kurs_hari_ini) == 1 &&
            baru.kurs_hari_ini > 0.0 && baru.kurs_hari_ini <= 100000000.0) {
            bersihkanBuffer();
            break;
        }
        printf("ERROR: Masukkan nilai kurs yang valid (> 0).\n");
        bersihkanBuffer();
    }

    evaluasiKurs(&baru);
    daftar[*jumlah] = baru;
    (*jumlah)++;

    printf("\nSUKSES: Kurs %s (%s) berhasil ditambahkan: Rp %.2f (%+.2f%% | Rupiah %s).\n",
           baru.kode, baru.nama_valas, baru.kurs_hari_ini, baru.persen_ubah, baru.status_rupiah);
}

/* 4. Fitur Tampilkan Daftar Kurs Mata Uang */
void tampilkanKurs(const KursValas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nPEMBERITAHUAN: Belum ada data kurs mata uang yang tersimpan.\n");
        return;
    }

    printf("\n========================================================================================================\n");
    printf("%-3s | %-6s | %-23s | %-14s | %-14s | %-12s | %-8s | %-10s\n",
           "No", "Kode", "Nama Mata Uang", "Kurs Kemarin", "Kurs Hari Ini", "Selisih (Rp)", "Ubah (%)", "Status Rp");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%-3d | %-6s | %-23s | Rp %11.2f | Rp %11.2f | %+12.2f | %+7.2f%% | %-10s\n",
               i + 1,
               daftar[i].kode,
               daftar[i].nama_valas,
               daftar[i].kurs_kemarin,
               daftar[i].kurs_hari_ini,
               daftar[i].selisih_rp,
               daftar[i].persen_ubah,
               daftar[i].status_rupiah);
    }
    printf("========================================================================================================\n");
}

/* 5. Fitur Pengolahan Data Bermakna: Rekap Pergerakan & Simulasi Konversi Multi-Valas */
void analisisDanSimulasiKurs(const KursValas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nPEMBERITAHUAN: Belum ada data kurs untuk dianalisis.\n");
        return;
    }

    int sub_pilihan;
    printf("\n--- PENGOLAHAN DATA & SIMULASI KURS RUPIAH ---\n");
    printf("1. Rekapitulasi & Analisis Pergerakan Pasar Valas\n");
    printf("2. Simulasi Konversi Nominal Rupiah ke Semua Valas\n");
    printf("Pilihan Anda (1/2): ");

    if (scanf("%d", &sub_pilihan) != 1 || (sub_pilihan != 1 && sub_pilihan != 2)) {
        bersihkanBuffer();
        printf("ERROR: Pilihan tidak valid.\n");
        return;
    }
    bersihkanBuffer();

    if (sub_pilihan == 1) {
        int jml_menguat = 0, jml_melemah = 0, jml_stabil = 0;
        double total_persen = 0.0;
        int idx_terkuat = 0; /* persen_ubah paling negatif (kurs valas turun paling dalam) */
        int idx_terlemah = 0; /* persen_ubah paling positif (kurs valas naik paling tinggi) */

        for (int i = 0; i < jumlah; i++) {
            total_persen += daftar[i].persen_ubah;

            if (strcmp(daftar[i].status_rupiah, "MENGUAT") == 0) {
                jml_menguat++;
            } else if (strcmp(daftar[i].status_rupiah, "MELEMAH") == 0) {
                jml_melemah++;
            } else {
                jml_stabil++;
            }

            if (daftar[i].persen_ubah < daftar[idx_terkuat].persen_ubah) {
                idx_terkuat = i;
            }
            if (daftar[i].persen_ubah > daftar[idx_terlemah].persen_ubah) {
                idx_terlemah = i;
            }
        }

        printf("\n==================== REKAPITULASI & ANALISIS KURS RUPIAH ====================\n");
        printf("Total Mata Uang Dipantau   : %d valas (Kapasitas: %d/%d)\n", jumlah, jumlah, MAX_KURS);
        printf("Posisi Rupiah Hari Ini     : %d MENGUAT | %d MELEMAH | %d STABIL\n",
               jml_menguat, jml_melemah, jml_stabil);
        printf("Rata-rata Perubahan Kurs   : %+.2f%%\n", total_persen / jumlah);
        printf("-----------------------------------------------------------------------------\n");
        printf("PENGUATAN RUPIAH TERBESAR  : [%s] %s (%+.2f%% -> Rp %.2f)\n",
               daftar[idx_terkuat].kode,
               daftar[idx_terkuat].nama_valas,
               daftar[idx_terkuat].persen_ubah,
               daftar[idx_terkuat].kurs_hari_ini);
        printf("PELEMAHAN RUPIAH TERBESAR  : [%s] %s (%+.2f%% -> Rp %.2f)\n",
               daftar[idx_terlemah].kode,
               daftar[idx_terlemah].nama_valas,
               daftar[idx_terlemah].persen_ubah,
               daftar[idx_terlemah].kurs_hari_ini);
        printf("=============================================================================\n");

    } else {
        double nominal_rp;
        while (1) {
            printf("\nMasukkan Nominal Rupiah yang ingin disimulasikan: Rp ");
            if (scanf("%lf", &nominal_rp) == 1 && nominal_rp > 0.0) {
                bersihkanBuffer();
                break;
            }
            printf("ERROR: Masukkan nominal Rupiah yang valid (> 0).\n");
            bersihkanBuffer();
        }

        printf("\n================ SIMULASI KONVERSI Rp %.2f ================\n", nominal_rp);
        printf("%-6s | %-23s | %-15s | %-15s\n",
               "Kode", "Mata Uang", "Nilai Hari Ini", "Selisih vs Kemarin");
        printf("--------------------------------------------------------------------\n");

        for (int i = 0; i < jumlah; i++) {
            double hasil_hari_ini = nominal_rp / daftar[i].kurs_hari_ini;
            double hasil_kemarin = nominal_rp / daftar[i].kurs_kemarin;
            double selisih_valas = hasil_hari_ini - hasil_kemarin;

            printf("%-6s | %-23s | %11.2f %-3s | %+11.2f %-3s\n",
                   daftar[i].kode,
                   daftar[i].nama_valas,
                   hasil_hari_ini, daftar[i].kode,
                   selisih_valas, daftar[i].kode);
        }
        printf("====================================================================\n");
    }
}

/* 6. Fitur Pengurutan Manual (Algoritma Bubble Sort) */
void urutkanKurs(KursValas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nPEMBERITAHUAN: Belum ada data kurs untuk diurutkan.\n");
        return;
    }

    int pilihan;
    printf("\n--- PILIH KRITERIA PENGURUTAN (BUBBLE SORT) ---\n");
    printf("1. Nilai Kurs Hari Ini Tertinggi ke Terendah\n");
    printf("2. Penguatan Rupiah Terbesar (Perubahan Terendah ke Tertinggi)\n");
    printf("Pilihan Anda (1/2): ");

    if (scanf("%d", &pilihan) != 1 || (pilihan != 1 && pilihan != 2)) {
        bersihkanBuffer();
        printf("ERROR: Pilihan kriteria pengurutan tidak valid.\n");
        return;
    }
    bersihkanBuffer();

    /* Implementasi Bubble Sort manual */
    for (int i = 0; i < jumlah - 1; i++) {
        int ada_pertukaran = 0;

        for (int j = 0; j < jumlah - i - 1; j++) {
            int perlu_tukar = 0;

            if (pilihan == 1) {
                /* Descending berdasarkan kurs_hari_ini */
                if (daftar[j].kurs_hari_ini < daftar[j + 1].kurs_hari_ini) {
                    perlu_tukar = 1;
                }
            } else {
                /* Ascending berdasarkan persen_ubah (paling minus = Rupiah paling menguat) */
                if (daftar[j].persen_ubah > daftar[j + 1].persen_ubah) {
                    perlu_tukar = 1;
                }
            }

            if (perlu_tukar) {
                KursValas temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
                ada_pertukaran = 1;
            }
        }

        /* Optimasi: berhenti lebih awal jika array sudah terurut sempurna */
        if (!ada_pertukaran) {
            break;
        }
    }

    printf("\nSUKSES: Data kurs berhasil diurutkan menggunakan Bubble Sort.\n");
    tampilkanKurs(daftar, jumlah);
}

/* 7. Fitur Pencarian Manual (Algoritma Linear Search) */
void cariKurs(const KursValas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nPEMBERITAHUAN: Belum ada data kurs untuk dicari.\n");
        return;
    }

    char kata_kunci[35];
    printf("\n--- PENCARIAN KURS MATA UANG (LINEAR SEARCH) ---\n");
    printf("Masukkan Kode atau Nama Mata Uang (misal USD / Yen): ");
    bacaStringAman(kata_kunci, sizeof(kata_kunci));

    if (strlen(kata_kunci) == 0) {
        printf("ERROR: Kata kunci pencarian tidak boleh kosong.\n");
        return;
    }

    int ditemukan = 0;
    printf("\nHasil pencarian untuk '%s':\n", kata_kunci);
    printf("--------------------------------------------------------------------------------------------------------\n");

    /* Implementasi Linear Search manual */
    for (int i = 0; i < jumlah; i++) {
        if (mengandungIgnoreCase(daftar[i].kode, kata_kunci) ||
            mengandungIgnoreCase(daftar[i].nama_valas, kata_kunci)) {
            printf("- [%s] %s | Kemarin: Rp %.2f | Hari Ini: Rp %.2f | Selisih: %+.2f (%+.2f%% - Rupiah %s)\n",
                   daftar[i].kode,
                   daftar[i].nama_valas,
                   daftar[i].kurs_kemarin,
                   daftar[i].kurs_hari_ini,
                   daftar[i].selisih_rp,
                   daftar[i].persen_ubah,
                   daftar[i].status_rupiah);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("PEMBERITAHUAN: Tidak ditemukan data kurs dengan kata kunci '%s'.\n", kata_kunci);
    } else {
        printf("--------------------------------------------------------------------------------------------------------\n");
        printf("Total ditemukan: %d mata uang.\n", ditemukan);
    }
}

/* =========================================================================
   FUNGSI UTAMA (MENU BERULANG)
   ========================================================================= */
int main(void) {
    KursValas daftar_kurs[MAX_KURS];
    int jumlah_kurs = 0;
    int pilihan;

    /* Memuat 5 data kurs contoh saat program pertama kali dijalankan */
    muatDataContoh(daftar_kurs, &jumlah_kurs);

    do {
        printf("\n=============================================================\n");
        printf("  SIPEKA BETE: SISTEM PEMANTAU KURS ASING BERBASIS TERMINAL\n");
        printf("=============================================================\n");
        printf("1. Tambah Data Kurs Mata Uang\n");
        printf("2. Tampilkan Semua Daftar Kurs\n");
        printf("3. Analisis Pergerakan & Simulasi Konversi Rupiah\n");
        printf("4. Urutkan Daftar Kurs (Bubble Sort)\n");
        printf("5. Cari Kurs Mata Uang (Linear Search)\n");
        printf("6. Kosongkan Semua Data (Reset)\n");
        printf("0. Keluar Program\n");
        printf("-------------------------------------------------------------\n");
        printf("Pilih menu (0-6): ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            printf("\nERROR: Input tidak valid. Masukkan angka 0 sampai 6.\n");
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tambahKurs(daftar_kurs, &jumlah_kurs);
                break;
            case 2:
                tampilkanKurs(daftar_kurs, jumlah_kurs);
                break;
            case 3:
                analisisDanSimulasiKurs(daftar_kurs, jumlah_kurs);
                break;
            case 4:
                urutkanKurs(daftar_kurs, jumlah_kurs);
                break;
            case 5:
                cariKurs(daftar_kurs, jumlah_kurs);
                break;
            case 6:
                jumlah_kurs = 0;
                printf("\nPEMBERITAHUAN: Seluruh data kurs mata uang telah dikosongkan.\n");
                break;
            case 0:
                printf("\nTerima kasih telah menggunakan Sistem Pemantau Kurs Rupiah.\n");
                break;
            default:
                printf("\nERROR: Pilihan menu %d tidak tersedia. Pilih antara 0 - 6.\n", pilihan);
        }
    } while (pilihan != 0);

    return 0;
}
