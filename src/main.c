// daftar pustaka, konstanta, dan struktur data
#include <stdio.h>
#define MAX_KURS 30

typedef struct{
    char kode[10], nama_valas[35], status_rupiah[15];
    double kurs_kemarin, kurs_sekarang, selisih_rp, perubahan_persen;
} KursValas; // selesai

// buffer dan string manual
void clearBuffer() 
{
    int c; while ((c = getchar()) != '\n' && c != EOF); 
}
void salinTeks(char tujuan[], const char asal[]) 
{ 
    int i = 0; while ((tujuan[i] = asal[i]) != '\0') i++; 
}
int teksSama(const char a[], const char b[])
{ 
    int i = 0; while(a[i] && b[i] && a[i] == b[i]) i++; return a[i] == b[i]; 
}

void inputTeks(char teks[], int max) 
{
    if(fgets(teks, max, stdin)) 
    {
        int i = 0;
        while(teks[i] && teks[i] != '\n') i++;
        if(teks[i] == '\n') teks[i] = '\0'; else clearBuffer();        
    }
} // selesai

// validasi input dan pencocokan kata kunci (ASCII)
void periksaInput(const char label[], char teks[], int max) 
{
    do {
        printf("%s", label);
        inputTeks(teks, max);
        if(teks[0] == '\0') printf("ERROR: Input dilarang kosong.\n");
    } while(teks[0] == '\0');
}

double inputAngkaPositif(const char label[])
{
    double val;
    while(1)
    {
        printf("%s", label);
        if(scanf("%lf", &val) == 1 && val > 0 && val <= 100000000){clearBuffer(); return val;}
        printf("ERROR: Masukkan angka valid.\n"); clearBuffer();   
    }
}

int samakanTeks(const char teks[], const char cari[])
{
    for(int i = 0; teks[i]; i++)
    {
        int j = 0;
        while(teks[i + j] && cari[j])
        {
            char a = teks[i + j] + (teks[i + j] >= 'A' && teks[i + j] <= 'Z' ? 32 : 0);
            char b = cari[j] + (cari[j] >= 'A' && cari[j] <= 'Z' ? 32 : 0);
            if(a != b) break;
            j++;
        }
        if(!cari[j]) return 1;
    } return 0;
} // selesai

// evaluasi status kurs dan isi 5 contoh data
void evaluasiKurs(KursValas*k){
    k->selisih_rp = k->kurs_sekarang - k->kurs_kemarin;
    k->perubahan_persen = (k->selisih_rp / k->kurs_kemarin) * 100.0;
    if(k->selisih_rp < -0.001) salinTeks(k->status_rupiah, "MENGUAT");
    else if(k->selisih_rp > 0.001) salinTeks(k->status_rupiah, "MELEMAH");
    else{k->selisih_rp = k->perubahan_persen = 0.0; salinTeks(k->status_rupiah, "STABIL"); }
}

void contohData(KursValas daftar[], int *jumlah){
    KursValas contoh[5] = {
        {"USD", "Dolar Amerika Serikat", "", 18386.20, 18374.85, 0, 0},
        {"JPY", "Yen Jepang", "", 114.40, 114.55, 0, 0},
        {"EUR", "Euro Uni Eropa", "", 19943.00, 19962, 0, 0},
        {"SGD", "Dolar Singapura", "", 14192.95, 14208.40, 0, 0},
        {"MYR", "Ringgit Malaysia", "", 4390.05, 4412.33, 0, 0}
    }; // data ini diambil dari internet pada tanggak 6 desember dan 7 desember
    *jumlah = 5;
    for(int i = 0; i < 5; i++)
    {
        daftar[i] = contoh[i]; evaluasiKurs(&daftar[i]); 
    }
} // selesai

// tampilkan daftar kurs
void tampilkanKurs(KursValas daftar[], int jumlah){
    if(jumlah == 0)
    { 
        printf("\nINFO: Belum ada data kurs.\n"); return; 
    }
    printf("\n%-3s | %-5s | %-23s | %-13s | %-13s | %-11s | %-8s | %-8s\n", "No", "Kode", "Nama Mata Uang", "Kurs Kemarin", "Kurs Hari Ini", "Selisih", "Perubahan (%)", "Status");
    printf("-------------------------------------------------------------------------------------------------------------\n");
    for(int i = 0; i < jumlah; i++)
    {
        printf("%-3d | %-5s | %-23s | Rp %10.2f | Rp %10.2f | %+11.2f |      %+7.2f%% | %-8s\n", i + 1, daftar[i].kode, daftar[i].nama_valas, daftar[i].kurs_kemarin, daftar[i].kurs_sekarang, daftar[i].selisih_rp, daftar[i].perubahan_persen, daftar[i].status_rupiah);
    }
} // selesai

// tambah data kurs
void tambahKurs(KursValas daftar[], int *jumlah)
{
    if(*jumlah >= MAX_KURS) 
    { 
        printf("\nPERINATAN: Kapasitas penuh (maksimal 30 data).\n"); return;
    }
    KursValas baru;
    printf("\nTambah Data Kurs Baru\n");
    while(1)
    {
        periksaInput("Kode Mata Uang: ", baru.kode, sizeof(baru.kode));
        for(int i = 0; baru.kode[i]; i++) if(baru.kode[i] >= 'a' && baru.kode[i] <= 'z') baru.kode[i] -= 32;
        int duplikat = 0;
        for(int i = 0; i < *jumlah; i++) if(teksSama(daftar[i].kode, baru.kode)) duplikat = 1;
        if(!duplikat) break;
        printf("ERROR: Kode '%s' sudah terdaftar.\n", baru.kode);
    }
    periksaInput("Nama Mata Uang: ", baru.nama_valas, sizeof(baru.nama_valas));
    baru.kurs_kemarin = inputAngkaPositif("Kurs Kemarin (Rp): ");
    baru.kurs_sekarang = inputAngkaPositif("Kurs Hari Ini (Rp): ");
    evaluasiKurs(&baru);
    daftar[(*jumlah)++] = baru;
    printf("\nSUKSES: %s berhasil ditambah -> Rp %.2f (%+.2f%% | Rupiah %s).\n", baru.kode, baru.kurs_sekarang, baru.perubahan_persen, baru.status_rupiah);
} // selesai

// analisis pergerakan pasar dan simulasi konversi
void analisisSimulasi(KursValas daftar[], int jumlah)
{
    if(jumlah == 0)
    { 
        printf("\nINFO: Belum ada data kurs.\n"); return; 
    }
    int pilih;
    printf("\nANALISIS & SIMULASI KURS\n1. Rekap Pergerakan Pasar\n2. Simulasi Konversi Rupiah\nPilih (1/2)");
    if(scanf("%d", &pilih) != 1 || (pilih != 1 && pilih != 2)) 
    {
        clearBuffer(); printf("ERROR: Pilihan salah (harus 1 atau 2)\n"); return;
    } clearBuffer();
    if(pilih == 1)
    {
        int stabil = 0, kuat = 0, lemah = 0, idxKuat = 0, idxLemah = 0;
        double totalPersen = 0;
        for(int i = 0; i < jumlah; i++)
        {
            totalPersen += daftar[i].perubahan_persen;
            if(daftar[i].selisih_rp < 0) kuat++; else if(daftar[i].selisih_rp > 0) lemah++; else stabil++;
            if(daftar[i].perubahan_persen < daftar[idxKuat].perubahan_persen) idxKuat = i;
            if(daftar[i].perubahan_persen > daftar[idxLemah].perubahan_persen) idxLemah = i;
        }
        printf("\nREKAP PERGERAKKAN KURS RUPIAH\nTotal Valas    : %d/%d | Posisi Rp: %d Menguat, %d Melemah, %d Stabil\n", jumlah, MAX_KURS, kuat, lemah, stabil);
        printf("Rata-rata perubahan : %+.2f%%\nPenguatan Maks : [%s] %s (%+.2f%% -> Rp %.2f)\n", totalPersen / jumlah, daftar[idxKuat].kode, daftar[idxKuat].nama_valas, daftar[idxKuat].perubahan_persen, daftar[idxKuat].kurs_sekarang);
        printf("Pelemahan Maks : [%s] %s (%+.2f%% -> Rp %.2f)\n", daftar[idxLemah].kode, daftar[idxLemah].nama_valas, daftar[idxLemah].perubahan_persen, daftar[idxLemah].kurs_sekarang);
    } else {
        double rp = inputAngkaPositif("Masukkan Nominal Rupiah: Rp ");
        printf("\nSIMULASI KONVERSI Rp %.2f\n", rp);
        for(int i = 0; i < jumlah; i++)
        {
            double hariIni = rp / daftar[i].kurs_sekarang;
            printf("%-5s (%-22s) : %10.2f %s (Selisih: %+.2f\n", daftar[i].kode, daftar[i].nama_valas, hariIni, daftar[i].kode, hariIni - (rp / daftar[i].kurs_kemarin));
        }
    }
} // selesai

// pengurutan
void urutkanKurs(KursValas daftar[], int jumlah)
{
    if(jumlah == 0)
    {
        printf("\nINFO: Belum ada data kurs.\n"); return; 
    }
    int pilih;
    printf("\nURUTKAN KURS \n1. Kurs Hari Ini Tertinggi\n2. Penguatan Rupiah Terbesar\nPilih (1/2): ");
    if(scanf("%d", &pilih) != 1 || (pilih != 1 && pilih != 2))
    {
        clearBuffer(); printf("ERROR: Pilihan salah.\n"); return; 
    }
    clearBuffer();
    for(int i = 0; i < jumlah - 1; i++)
    {
        int tukar = 0;
        for(int j = 0; j < jumlah - i - 1; j++)
        {
            if((pilih == 1 && daftar[j].kurs_sekarang < daftar[j + 1].kurs_sekarang) || (pilih == 2 && daftar[j].perubahan_persen > daftar[j + 1].perubahan_persen))
            {
                KursValas temp = daftar[j]; daftar[j] = daftar[j + 1]; daftar[j + 1] = temp;
                tukar = 1;
            }
        } if(!tukar) break;
    } printf("\nSUKSES: Data berhasil diurutkan.\n");
    tampilkanKurs(daftar, jumlah);
} // selesai

// mencari kurs
void mencariKurs(KursValas daftar[], int jumlah)
{
      if(jumlah == 0)
    {
        printf("\nINFO: Belum ada data kurs.\n"); return; 
    } char cari[35];
    periksaInput("\nCARI KURS \nMasukkan Kode / Nama Valas: ", cari, sizeof(cari));
    int ketemu = 0;
    for(int i = 0; i < jumlah; i++ )
    {
        if(samakanTeks(daftar[i].kode, cari) || samakanTeks(daftar[i].nama_valas, cari))
        {
            printf("- [%s] %s | Kemarin: Rp %.2f | Hari Ini: Rp %.2f (%+.2f - %s)\n", daftar[i].kode, daftar[i].nama_valas, daftar[i].kurs_kemarin, daftar[i].kurs_sekarang, daftar[i].perubahan_persen, daftar[i].status_rupiah);
            ketemu ++;
        }
    } if(ketemu == 0) printf("INFO: Kurs '%s' tidak ditemukan.\n", cari); else printf("Totak ditemukan: %d data.\n", ketemu);
} // selesai

// main
int main()
{
    KursValas daftar[MAX_KURS];
    int jumlah = 0, pilih;
    contohData(daftar, &jumlah);
    do {
        printf("\nPROGRAM SIPEKA BETE: PEMANTAU KURS ASING");
        printf("\n1. Tambah Data Kurs");
        printf("\n2. Tampilkan Daftar Kurs");
        printf("\n3. Analisis & Simulasi Konversi");
        printf("\n4. Urutkan Kurs");
        printf("\n5. Cari Kurs");
        printf("\n6. Reset Data");
        printf("\n0. Keluar");
        printf("\nPilih menu (0-6): ");

        if(scanf("%d", &pilih) != 1) 
        {
            clearBuffer(); printf("\nERROR: Masukkan angka 0-6"); pilih = -1; continue;
        } clearBuffer();
        switch(pilih)
        {
            case 1: tambahKurs(daftar, &jumlah); break;
            case 2: tampilkanKurs(daftar, jumlah); break;
            case 3: analisisSimulasi(daftar, jumlah); break;
            case 4: urutkanKurs(daftar, jumlah); break;
            case 5: mencariKurs(daftar, jumlah); break;
            case 6: jumlah = 0; printf("\nINFO: Semua data dihapus.\n"); break;
            case 0: printf("\nTerimakasih sudah menggunakan program SIPEKA BETE.\n"); break;
            default: printf("\nERROR: Menu %d tidak tersedia, mohon pilih antara 0-6.\n", pilih);
        }
    } while (pilih != 0);
    return 0;
}
