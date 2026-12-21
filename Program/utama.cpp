#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char idStok[10];
    char kategori[25];      // Contoh: Lauk, Sambal, Minuman, Paket
    char namaItem[40];      // Contoh: Ayam Goreng, Lele, Tempe
    int harga;
    int stok;
} ItemStok;

typedef struct {
    char idOrder[12];
    char namaPembeli[35];
    char idStok[10];
    char namaItem[40];
    int jumlah;
    int totalHarga;
    char status[20];
} Pesanan;

ItemStok daftarStok[100];
int jumlahStok = 0;
int lastIdStok = 0;

Pesanan daftarOrder[200];
int jumlahOrder = 0;

void clearBuffer();
void pauseScreen();
void cetakBanner();
void cetakTerimaKasih();
void loadData();
void saveData();

void tampilkanStok();
void tambahStok();
void updateStok();
void hapusStok();

void buatPesanan();
void tampilkanPesanan();
void updateStatusPesanan();
void batalkanPesanan();

void cariStok();
void sortStokHarga();

int main() {
    loadData();
    int pilihan;

    do {
        system("cls");
        cetakBanner();
        printf("  1. Lihat Daftar Stok & Menu Lalapan\n");
        printf("  2. Tambah Menu / Item Stok Baru\n");
        printf("  3. Update Harga / Restok Harian\n");
        printf("  4. Hapus Item dari Daftar\n");
        printf("  ----------------------------------------------------------------------\n");
        printf("  5. Catat Pesanan Pembeli (Stok Berkurang Otomatis)\n");
        printf("  6. Lihat Daftar Pesanan\n");
        printf("  7. Tandai Pesanan Selesai\n");
        printf("  8. Batalkan Pesanan (Kembalikan Stok)\n");
        printf("  ----------------------------------------------------------------------\n");
        printf("  9. Cari Menu / Bahan Lalapan\n");
        printf("  10. Urutkan Harga Termurah - Termahal\n");
        printf("  0. Simpan & Keluar\n");
        printf("==========================================================================\n");
        printf("Pilih menu [0-10]: ");

        if (scanf("%d", &pilihan) != 1) {
            clearBuffer();
            pilihan = -1;
        } else {
            clearBuffer();
        }

        if (pilihan >= 1 && pilihan <= 10) {
            system("cls");
        }

        switch (pilihan) {
            case 1: tampilkanStok(); pauseScreen(); break;
            case 2: tambahStok(); pauseScreen(); break;
            case 3: updateStok(); pauseScreen(); break;
            case 4: hapusStok(); pauseScreen(); break;
            case 5: buatPesanan(); pauseScreen(); break;
            case 6: tampilkanPesanan(); pauseScreen(); break;
            case 7: updateStatusPesanan(); pauseScreen(); break;
            case 8: batalkanPesanan(); pauseScreen(); break;
            case 9: cariStok(); pauseScreen(); break;
            case 10: sortStokHarga(); pauseScreen(); break;
            case 0:
                system("cls");
                saveData();
                cetakTerimaKasih();
                break;
            default:
                printf("\n[!] Pilihan tidak valid. Silakan coba lagi.\n");
                pauseScreen();
        }
    } while (pilihan != 0);

    return 0;
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseScreen() {
    printf("\nTekan ENTER untuk kembali ke menu utama...");
    getchar();
}

void cetakBanner() {
    printf("\n==========================================================================\n");
    printf("   _       _    _       _    ____   _    _   _ _  ___   _ \n");
    printf("  | |     / \\  | |     / \\  |  _ \\ / \\  | \\ | | |/ / | | |\n");
    printf("  | |    / _ \\ | |    / _ \\ | |_) / _ \\ |  \\| | ' /| | | |\n");
    printf("  | |___/ ___ \\| |___/ ___ \\|  __/ ___ \\| |\\  | . \\| |_| |\n");
    printf("  |____/_/   \\_\\____/_/   \\_\\_| /_/   \\_\\_| \\_|_|\\_\\\\___/ \n");
    printf("\n");
    printf("                  SISTEM STOK & PESANAN IBU KANTIN                        \n");
    printf("==========================================================================\n");
}


void cetakTerimaKasih() {
    printf("\n==========================================================================\n");
    printf("              TERIMA KASIH - DATA STOK TELAH DISIMPAN AMAN               \n");
    printf("                     Warung Lalapan Ibu Kantin                           \n");
    printf("==========================================================================\n");
}

void loadData() {
    FILE *fStok = fopen("stok_lalapan.txt", "r");
    if (fStok != NULL) {
        jumlahStok = 0;
        lastIdStok = 0;
        while (fscanf(fStok, "%[^|]|%[^|]|%[^|]|%d|%d\n",
                      daftarStok[jumlahStok].idStok,
                      daftarStok[jumlahStok].kategori,
                      daftarStok[jumlahStok].namaItem,
                      &daftarStok[jumlahStok].harga,
                      &daftarStok[jumlahStok].stok) == 5) {
            int angkaId = 0;
            if (sscanf(daftarStok[jumlahStok].idStok, "ST-%d", &angkaId) == 1) {
                if (angkaId > lastIdStok) {
                    lastIdStok = angkaId;
                }
            }
            jumlahStok++;
        }
        fclose(fStok);
    }

    FILE *fCounter = fopen("counter_stok.txt", "r");
    if (fCounter != NULL) {
        int savedCounter = 0;
        if (fscanf(fCounter, "%d", &savedCounter) == 1) {
            if (savedCounter > lastIdStok) {
                lastIdStok = savedCounter;
            }
        }
        fclose(fCounter);
    }

    FILE *fOrder = fopen("pesanan_lalapan.txt", "r");
    if (fOrder != NULL) {
        jumlahOrder = 0;
        while (fscanf(fOrder, "%[^|]|%[^|]|%[^|]|%[^|]|%d|%d|%[^\n]\n",
                      daftarOrder[jumlahOrder].idOrder,
                      daftarOrder[jumlahOrder].namaPembeli,
                      daftarOrder[jumlahOrder].idStok,
                      daftarOrder[jumlahOrder].namaItem,
                      &daftarOrder[jumlahOrder].jumlah,
                      &daftarOrder[jumlahOrder].totalHarga,
                      daftarOrder[jumlahOrder].status) == 7) {
            jumlahOrder++;
        }
        fclose(fOrder);
    }
}

void saveData() {
    FILE *fStok = fopen("stok_lalapan.txt", "w");
    if (fStok != NULL) {
        for (int i = 0; i < jumlahStok; i++) {
            fprintf(fStok, "%s|%s|%s|%d|%d\n",
                    daftarStok[i].idStok,
                    daftarStok[i].kategori,
                    daftarStok[i].namaItem,
                    daftarStok[i].harga,
                    daftarStok[i].stok);
        }
        fclose(fStok);
    }

    FILE *fCounter = fopen("counter_stok.txt", "w");
    if (fCounter != NULL) {
        fprintf(fCounter, "%d", lastIdStok);
        fclose(fCounter);
    }

    FILE *fOrder = fopen("pesanan_lalapan.txt", "w");
    if (fOrder != NULL) {
        for (int i = 0; i < jumlahOrder; i++) {
            fprintf(fOrder, "%s|%s|%s|%s|%d|%d|%s\n",
                    daftarOrder[i].idOrder,
                    daftarOrder[i].namaPembeli,
                    daftarOrder[i].idStok,
                    daftarOrder[i].namaItem,
                    daftarOrder[i].jumlah,
                    daftarOrder[i].totalHarga,
                    daftarOrder[i].status);
        }
        fclose(fOrder);
    }
}

void tampilkanStok() {
    printf("\n+------------------------------------------------------------------------------+\n");
    printf("|                     DAFTAR STOK & MENU WARUNG LALAPAN                        |\n");
    printf("+----------+---------------+------------------------+------------+-------------+\n");
    printf("| %-8s | %-13s | %-22s | %-10s | %-11s |\n", "ID", "Kategori", "Nama Menu / Bahan", "Harga", "Sisa Stok");
    printf("+----------+---------------+------------------------+------------+-------------+\n");
    if (jumlahStok == 0) {
        printf("|                        Belum ada data stok menu.                             |\n");
    } else {
        for (int i = 0; i < jumlahStok; i++) {
            printf("| %-8s | %-13s | %-22s | Rp %-7d | %-4d %-6s |\n",
                   daftarStok[i].idStok,
                   daftarStok[i].kategori,
                   daftarStok[i].namaItem,
                   daftarStok[i].harga,
                   daftarStok[i].stok,
                   (daftarStok[i].stok <= 5) ? "[TIPIS]" : "porsi");
        }
    }
    printf("+----------+---------------+------------------------+------------+-------------+\n");
    printf("  Keterangan: Label [TIPIS] muncul otomatis jika sisa stok <= 5 porsi.\n");
}

void tambahStok() {
    if (jumlahStok >= 100) {
        printf("\n[!] Kapasitas daftar stok sudah penuh.\n");
        return;
    }
    ItemStok baru;
    lastIdStok++;
    sprintf(baru.idStok, "ST-%02d", lastIdStok);

    printf("\n--- TAMBAH ITEM STOK / MENU BARU ---\n");
    printf("ID Otomatis                     : %s\n", baru.idStok);
    printf("Kategori (Lauk/Sambal/Minuman)  : ");
    fgets(baru.kategori, sizeof(baru.kategori), stdin);
    baru.kategori[strcspn(baru.kategori, "\n")] = 0;

    printf("Nama Menu / Bahan Lalapan       : ");
    fgets(baru.namaItem, sizeof(baru.namaItem), stdin);
    baru.namaItem[strcspn(baru.namaItem, "\n")] = 0;

    printf("Harga Jual (Rp)                 : ");
    scanf("%d", &baru.harga);
    clearBuffer();

    printf("Stok Awal (porsi)               : ");
    scanf("%d", &baru.stok);
    clearBuffer();

    daftarStok[jumlahStok++] = baru;
    saveData();
    printf("[OK] Item '%s' berhasil ditambahkan ke stok.\n", baru.namaItem);
}

void updateStok() {
    tampilkanStok();
    if (jumlahStok == 0) return;

    char cariId[10];
    printf("\nMasukkan ID Stok yang ingin diubah/restok: ");
    fgets(cariId, sizeof(cariId), stdin);
    cariId[strcspn(cariId, "\n")] = 0;

    for (int i = 0; i < jumlahStok; i++) {
        if (strcmp(daftarStok[i].idStok, cariId) == 0) {
            ItemStok *s = &daftarStok[i];
            int opsi;
            printf("\nMenu dipilih: %s (Harga: Rp %d | Stok: %d)\n", s->namaItem, s->harga, s->stok);
            printf("1. Tambah Stok Masuk (Restok)\n");
            printf("2. Ubah Harga & Total Stok Manual\n");
            printf("Pilih [1-2]: ");
            scanf("%d", &opsi);
            clearBuffer();

            if (opsi == 1) {
                int tambah;
                printf("Masukkan jumlah stok masuk: ");
                scanf("%d", &tambah);
                clearBuffer();
                if (tambah > 0) {
                    s->stok += tambah;
                    saveData();
                    printf("[OK] Stok berhasil ditambah! Sisa stok sekarang: %d porsi.\n", s->stok);
                } else {
                    printf("[!] Jumlah tidak valid.\n");
                }
            } else if (opsi == 2) {
                printf("Harga baru (sebelumnya %d) : ", s->harga);
                scanf("%d", &s->harga);
                clearBuffer();
                printf("Stok baru (sebelumnya %d)  : ", s->stok);
                scanf("%d", &s->stok);
                clearBuffer();
                saveData();
                printf("[OK] Data harga dan stok berhasil diperbarui.\n");
            } else {
                printf("[!] Opsi tidak valid.\n");
            }
            return;
        }
    }
    printf("[!] ID Stok tidak ditemukan.\n");
}

void hapusStok() {
    tampilkanStok();
    if (jumlahStok == 0) return;

    char cariId[10];
    printf("\nMasukkan ID Stok yang ingin dihapus: ");
    fgets(cariId, sizeof(cariId), stdin);
    cariId[strcspn(cariId, "\n")] = 0;

    for (int i = 0; i < jumlahStok; i++) {
        if (strcmp(daftarStok[i].idStok, cariId) == 0) {
            for (int j = i; j < jumlahStok - 1; j++) {
                daftarStok[j] = daftarStok[j + 1];
            }
            jumlahStok--;
            saveData();
            printf("[OK] Item berhasil dihapus dari daftar stok.\n");
            return;
        }
    }
    printf("[!] ID Stok tidak ditemukan.\n");
}

void buatPesanan() {
    tampilkanStok();
    if (jumlahStok == 0) return;

    char idPilih[10];
    printf("\nMasukkan ID Menu yang dipesan: ");
    fgets(idPilih, sizeof(idPilih), stdin);
    idPilih[strcspn(idPilih, "\n")] = 0;

    int idx = -1;
    for (int i = 0; i < jumlahStok; i++) {
        if (strcmp(daftarStok[i].idStok, idPilih) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("[!] ID Menu tidak ditemukan.\n");
        return;
    }

    ItemStok *s = &daftarStok[idx];
    if (s->stok <= 0) {
        printf("[!] Maaf, stok '%s' sedang habis!\n", s->namaItem);
        return;
    }

    Pesanan baru;
    sprintf(baru.idOrder, "PSN-%03d", jumlahOrder + 1);
    strcpy(baru.idStok, s->idStok);
    strcpy(baru.namaItem, s->namaItem);

    printf("Nama Pembeli : ");
    fgets(baru.namaPembeli, sizeof(baru.namaPembeli), stdin);
    baru.namaPembeli[strcspn(baru.namaPembeli, "\n")] = 0;

    printf("Jumlah Porsi (Tersedia %d): ", s->stok);
    scanf("%d", &baru.jumlah);
    clearBuffer();

    if (baru.jumlah <= 0 || baru.jumlah > s->stok) {
        printf("[!] Jumlah pesanan melebihi stok atau tidak valid.\n");
        return;
    }

    baru.totalHarga = s->harga * baru.jumlah;
    strcpy(baru.status, "Diproses");
    s->stok -= baru.jumlah;

    daftarOrder[jumlahOrder++] = baru;
    saveData();

    printf("\n  .------------------------------------------.\n");
    printf("  |       NOTA WARUNG LALAPAN IBU KANTIN     |\n");
    printf("  |------------------------------------------|\n");
    printf("  | ID Pesan : %-29s |\n", baru.idOrder);
    printf("  | Pembeli  : %-29s |\n", baru.namaPembeli);
    printf("  | Menu     : %-29s |\n", baru.namaItem);
    printf("  | Jumlah   : %-2d porsi                      |\n", baru.jumlah);
    printf("  | Total    : Rp %-26d |\n", baru.totalHarga);
    printf("  | Status   : %-29s |\n", baru.status);
    printf("  '------------------------------------------'\n");
}

void tampilkanPesanan() {
    printf("\n+--------------------------------------------------------------------------------+\n");
    printf("|                       DAFTAR PESANAN WARUNG LALAPAN                            |\n");
    printf("+----------+-----------------+----------------------+------+------------+--------------+\n");
    printf("| %-8s | %-15s | %-20s | %-4s | %-10s | %-12s |\n", "ID Pesan", "Pembeli", "Menu", "Qty", "Total", "Status");
    printf("+----------+-----------------+----------------------+------+------------+--------------+\n");
    if (jumlahOrder == 0) {
        printf("|                              Belum ada pesanan.                                |\n");
    } else {
        for (int i = 0; i < jumlahOrder; i++) {
            printf("| %-8s | %-15s | %-20s | %-4d | Rp %-7d | %-12s |\n",
                   daftarOrder[i].idOrder,
                   daftarOrder[i].namaPembeli,
                   daftarOrder[i].namaItem,
                   daftarOrder[i].jumlah,
                   daftarOrder[i].totalHarga,
                   daftarOrder[i].status);
        }
    }
    printf("+----------+-----------------+----------------------+------+------------+--------------+\n");
}

void updateStatusPesanan() {
    tampilkanPesanan();
    if (jumlahOrder == 0) return;

    char cariId[12];
    printf("\nMasukkan ID Pesanan yang sudah selesai: ");
    fgets(cariId, sizeof(cariId), stdin);
    cariId[strcspn(cariId, "\n")] = 0;

    for (int i = 0; i < jumlahOrder; i++) {
        if (strcmp(daftarOrder[i].idOrder, cariId) == 0) {
            if (strcmp(daftarOrder[i].status, "Dibatalkan") == 0) {
                printf("[!] Pesanan sudah dibatalkan.\n");
                return;
            }
            strcpy(daftarOrder[i].status, "Selesai");
            saveData();
            printf("[OK] Status %s diubah menjadi 'Selesai'.\n", daftarOrder[i].idOrder);
            return;
        }
    }
    printf("[!] ID Pesanan tidak ditemukan.\n");
}

void batalkanPesanan() {
    tampilkanPesanan();
    if (jumlahOrder == 0) return;

    char cariId[12];
    printf("\nMasukkan ID Pesanan yang ingin dibatalkan: ");
    fgets(cariId, sizeof(cariId), stdin);
    cariId[strcspn(cariId, "\n")] = 0;

    for (int i = 0; i < jumlahOrder; i++) {
        if (strcmp(daftarOrder[i].idOrder, cariId) == 0) {
            if (strcmp(daftarOrder[i].status, "Dibatalkan") == 0) {
                printf("[!] Pesanan ini sudah dibatalkan sebelumnya.\n");
                return;
            }
            for (int j = 0; j < jumlahStok; j++) {
                if (strcmp(daftarStok[j].idStok, daftarOrder[i].idStok) == 0) {
                    daftarStok[j].stok += daftarOrder[i].jumlah;
                    break;
                }
            }
            strcpy(daftarOrder[i].status, "Dibatalkan");
            saveData();
            printf("[OK] Pesanan %s dibatalkan dan stok dikembalikan.\n", daftarOrder[i].idOrder);
            return;
        }
    }
    printf("[!] ID Pesanan tidak ditemukan.\n");
}

void cariStok() {
    if (jumlahStok == 0) {
        printf("\n[!] Daftar stok masih kosong.\n");
        return;
    }
    char keyword[40];
    printf("\nMasukkan nama menu/bahan yang dicari (cth: Ayam, Lele): ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    printf("\n--- HASIL PENCARIAN STOK ---\n");
    int ketemu = 0;
    for (int i = 0; i < jumlahStok; i++) {
        if (strstr(daftarStok[i].namaItem, keyword) != NULL) {
            printf("%s | %s | %s | Rp %d | Stok: %d\n",
                   daftarStok[i].idStok,
                   daftarStok[i].kategori,
                   daftarStok[i].namaItem,
                   daftarStok[i].harga,
                   daftarStok[i].stok);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        printf("Menu tidak ditemukan (perhatikan huruf besar/kecil).\n");
    }
}

void sortStokHarga() {
    if (jumlahStok == 0) {
        printf("\n[!] Daftar stok masih kosong.\n");
        return;
    }

    for (int i = 0; i < jumlahStok - 1; i++) {
        for (int j = 0; j < jumlahStok - i - 1; j++) {
            if (daftarStok[j].harga > daftarStok[j + 1].harga) {
                ItemStok temp = daftarStok[j];
                daftarStok[j] = daftarStok[j + 1];
                daftarStok[j + 1] = temp;
            }
        }
    }
    printf("\n[OK] Daftar menu diurutkan dari harga termurah:\n");
    tampilkanStok();
}