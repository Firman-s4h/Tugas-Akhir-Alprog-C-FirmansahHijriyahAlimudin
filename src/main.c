// Cara run di github: gcc src/main.c -o program && ./program
#include <stdio.h>
#define MAX_KURS 30

typedef struct {
    char kode[10], nama_valas[35], status_rupiah[15];
    double kurs_kemarin, kurs_hari_ini, selisih_rp, persen_ubah;
} KursValas;

void clearBuffer() { int c; while ((c = getchar()) != '\n' && c != EOF); }
void salinTeks(char tujuan[], const char asal[]) { int i = 0; while ((tujuan[i] = asal[i]) != '\0') i++; }
int samaTeks(const char a[], const char b[]) { int i = 0; while (a[i] && b[i] && a[i] == b[i]) i++; return a[i] == b[i]; }

void inputTeks(char teks[], int max) {
    if (fgets(teks, max, stdin)) {
        int i = 0;
        while (teks[i] && teks[i] != '\n') i++;
        if (teks[i] == '\n') teks[i] = '\0'; else clearBuffer();
    }
}

void inputTeksWajib(const char label[], char teks[], int max) {
    do {
        printf("%s", label);
        inputTeks(teks, max);
        if (teks[0] == '\0') printf("ERROR: Input tidak boleh kosong.\n");
    } while (teks[0] == '\0');
}

double inputAngkaPositif(const char label[]) {
    double val;
    while (1) {
        printf("%s", label);
        if (scanf("%lf", &val) == 1 && val > 0 && val <= 100000000) { clearBuffer(); return val; }
        printf("ERROR: Masukkan angka valid (> 0).\n"); clearBuffer();
    }
}

int cocokTeks(const char teks[], const char cari[]) {
    for (int i = 0; teks[i]; i++) {
        int j = 0;
        while (teks[i + j] && cari[j]) {
            char a = teks[i + j] + (teks[i + j] >= 'A' && teks[i + j] <= 'Z' ? 32 : 0);
            char b = cari[j] + (cari[j] >= 'A' && cari[j] <= 'Z' ? 32 : 0);
            if (a != b) break;
            j++;
        }
        if (!cari[j]) return 1;
    }
    return 0;
}

void evaluasiKurs(KursValas *k) {
    k->selisih_rp = k->kurs_hari_ini - k->kurs_kemarin;
    k->persen_ubah = (k->selisih_rp / k->kurs_kemarin) * 100.0;
    if (k->selisih_rp < -0.001) salinTeks(k->status_rupiah, "MENGUAT");
    else if (k->selisih_rp > 0.001) salinTeks(k->status_rupiah, "MELEMAH");
    else { k->selisih_rp = k->persen_ubah = 0.0; salinTeks(k->status_rupiah, "STABIL"); }
}

void muatDataContoh(KursValas daftar[], int *jumlah) {
    KursValas contoh[5] = {
        {"USD", "Dolar Amerika Serikat", "", 15950.0, 15820.0, 0, 0},
        {"JPY", "Yen Jepang", "", 104.5, 106.2, 0, 0},
        {"EUR", "Euro Uni Eropa", "", 17200.0, 17050.0, 0, 0},
        {"SGD", "Dolar Singapura", "", 11850.0, 11850.0, 0, 0},
        {"MYR", "Ringgit Malaysia", "", 3580.0, 3620.0, 0, 0}
    };
    *jumlah = 5;
    for (int i = 0; i < 5; i++) { daftar[i] = contoh[i]; evaluasiKurs(&daftar[i]); }
}

void tampilkanKurs(KursValas daftar[], int jumlah) {
    if (jumlah == 0) { printf("\nINFO: Belum ada data kurs.\n"); return; }
    printf("\n%-3s | %-5s | %-23s | %-13s | %-13s | %-11s | %-8s | %-8s\n", "No", "Kode", "Nama Mata Uang", "Kurs Kemarin", "Kurs Hari Ini", "Selisih", "Ubah (%)", "Status");
    printf("----------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlah; i++)
        printf("%-3d | %-5s | %-23s | Rp %10.2f | Rp %10.2f | %+11.2f | %+7.2f%% | %-8s\n", i + 1, daftar[i].kode, daftar[i].nama_valas, daftar[i].kurs_kemarin, daftar[i].kurs_hari_ini, daftar[i].selisih_rp, daftar[i].persen_ubah, daftar[i].status_rupiah);
    
}

void tambahKurs(KursValas daftar[], int *jumlah) {
    if (*jumlah >= MAX_KURS) { printf("\nPERINGATAN: Kapasitas penuh (maks %d).\n", MAX_KURS); return; }
    KursValas baru;
    printf("\nTAMBAH DATA KURS BARU\n");
    while (1) {
        inputTeksWajib("Kode Mata Uang: ", baru.kode, sizeof(baru.kode));
        for (int i = 0; baru.kode[i]; i++) if (baru.kode[i] >= 'a' && baru.kode[i] <= 'z') baru.kode[i] -= 32;
        int duplikat = 0;
        for (int i = 0; i < *jumlah; i++) if (samaTeks(daftar[i].kode, baru.kode)) duplikat = 1;
        if (!duplikat) break;
        printf("ERROR: Kode '%s' sudah terdaftar.\n", baru.kode);
    }
    inputTeksWajib("Nama Mata Uang: ", baru.nama_valas, sizeof(baru.nama_valas));
    baru.kurs_kemarin = inputAngkaPositif("Kurs Kemarin (Rp): ");
    baru.kurs_hari_ini = inputAngkaPositif("Kurs Hari Ini (Rp): ");
    evaluasiKurs(&baru);
    daftar[(*jumlah)++] = baru;
    printf("\nSUKSES: %s berhasil ditambah -> Rp %.2f (%+.2f%% | Rupiah %s).\n", baru.kode, baru.kurs_hari_ini, baru.persen_ubah, baru.status_rupiah);
}

void analisisDanSimulasi(KursValas daftar[], int jumlah) {
    if (jumlah == 0) { printf("\nINFO: Belum ada data kurs.\n"); return; }
    int pilih;
    printf("\nANALISIS & SIMULASI KURS\n1. Rekap Pergerakan Pasar\n2. Simulasi Konversi Rupiah\nPilih (1/2): ");
    if (scanf("%d", &pilih) != 1 || (pilih != 1 && pilih != 2)) { clearBuffer(); printf("ERROR: Pilihan salah.\n"); return; }
    clearBuffer();
    if (pilih == 1) {
        int kuat = 0, lemah = 0, stabil = 0, idxKuat = 0, idxLemah = 0;
        double totalPersen = 0;
        for (int i = 0; i < jumlah; i++) {
            totalPersen += daftar[i].persen_ubah;
            if (daftar[i].selisih_rp < 0) kuat++; else if (daftar[i].selisih_rp > 0) lemah++; else stabil++;
            if (daftar[i].persen_ubah < daftar[idxKuat].persen_ubah) idxKuat = i;
            if (daftar[i].persen_ubah > daftar[idxLemah].persen_ubah) idxLemah = i;
        }
        printf("\nREKAP PERGERAKAN KURS RUPIAH \nTotal Valas    : %d/%d | Posisi Rp: %d Menguat, %d Melemah, %d Stabil\n", jumlah, MAX_KURS, kuat, lemah, stabil);
        printf("Rata-rata Ubah : %+.2f%%\nPenguatan Maks : [%s] %s (%+.2f%% -> Rp %.2f)\n", totalPersen / jumlah, daftar[idxKuat].kode, daftar[idxKuat].nama_valas, daftar[idxKuat].persen_ubah, daftar[idxKuat].kurs_hari_ini);
        printf("Pelemahan Maks : [%s] %s (%+.2f%% -> Rp %.2f)\n", daftar[idxLemah].kode, daftar[idxLemah].nama_valas, daftar[idxLemah].persen_ubah, daftar[idxLemah].kurs_hari_ini);
    } else {
        double rp = inputAngkaPositif("Masukkan Nominal Rupiah: Rp ");
        printf("\nSIMULASI KONVERSI Rp %.2f\n", rp);
        for (int i = 0; i < jumlah; i++) {
            double hariIni = rp / daftar[i].kurs_hari_ini;
            printf("%-5s (%-22s) : %10.2f %s (Selisih: %+.2f)\n", daftar[i].kode, daftar[i].nama_valas, hariIni, daftar[i].kode, hariIni - (rp / daftar[i].kurs_kemarin));
        }
    }
}

void urutkanKurs(KursValas daftar[], int jumlah) {
    if (jumlah == 0) { printf("\nINFO: Belum ada data kurs.\n"); return; }
    int pilih;
    printf("\nURUTKAN KURS (BUBBLE SORT) \n1. Kurs Hari Ini Tertinggi\n2. Penguatan Rupiah Terbesar\nPilih (1/2): ");
    if (scanf("%d", &pilih) != 1 || (pilih != 1 && pilih != 2)) { clearBuffer(); printf("ERROR: Pilihan salah.\n"); return; }
    clearBuffer();
    for (int i = 0; i < jumlah - 1; i++) {
        int tukar = 0;
        for (int j = 0; j < jumlah - i - 1; j++) {
            if ((pilih == 1 && daftar[j].kurs_hari_ini < daftar[j + 1].kurs_hari_ini) || (pilih == 2 && daftar[j].persen_ubah > daftar[j + 1].persen_ubah)) {
                KursValas temp = daftar[j]; daftar[j] = daftar[j + 1]; daftar[j + 1] = temp;
                tukar = 1;
            }
        }
        if (!tukar) break;
    }
    printf("\nSUKSES: Data berhasil diurutkan.\n");
    tampilkanKurs(daftar, jumlah);
}

void cariKurs(KursValas daftar[], int jumlah) {
    if (jumlah == 0) { printf("\nINFO: Belum ada data kurs.\n"); return; }
    char cari[35];
    inputTeksWajib("\nCARI KURS (LINEAR SEARCH) \nMasukkan Kode / Nama Valas: ", cari, sizeof(cari));
    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        if (cocokTeks(daftar[i].kode, cari) || cocokTeks(daftar[i].nama_valas, cari)) {
            printf("- [%s] %s | Kemarin: Rp %.2f | Hari Ini: Rp %.2f (%+.2f%% - %s)\n", daftar[i].kode, daftar[i].nama_valas, daftar[i].kurs_kemarin, daftar[i].kurs_hari_ini, daftar[i].persen_ubah, daftar[i].status_rupiah);
            ketemu++;
        }
    }
    if (ketemu == 0) printf("INFO: Kurs '%s' tidak ditemukan.\n", cari); else printf("Total ditemukan: %d data.\n", ketemu);
}

int main() {
    KursValas daftar[MAX_KURS];
    int jumlah = 0, pilih;
    muatDataContoh(daftar, &jumlah);
    do {
        printf("\nPROGRAM SIPEKA BETE: PEMANTAU KURS ASING \n1. Tambah Data Kurs\n2. Tampilkan Daftar Kurs\n3. Analisis & Simulasi Konversi\n4. Urutkan Kurs (Bubble Sort)\n5. Cari Kurs (Linear Search)\n6. Reset Data\n0. Keluar\nPilih menu (0-6): ");
        if (scanf("%d", &pilih) != 1) { clearBuffer(); printf("\nERROR: Masukkan angka 0-6.\n"); pilih = -1; continue; }
        clearBuffer();
        switch (pilih) {
            case 1: tambahKurs(daftar, &jumlah); break;
            case 2: tampilkanKurs(daftar, jumlah); break;
            case 3: analisisDanSimulasi(daftar, jumlah); break;
            case 4: urutkanKurs(daftar, jumlah); break;
            case 5: cariKurs(daftar, jumlah); break;
            case 6: jumlah = 0; printf("\nINFO: Semua data dikosongkan.\n"); break;
            case 0: printf("\nTerima kasih telah menggunakan program SIPEKA BETE.\n"); break;
            default: printf("\nERROR: Menu %d tidak tersedia.\n", pilih);
        }
    } while (pilih != 0);
    return 0;
}
