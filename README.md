# Kelompok-LALAPAN-IBU
Anggota: Joshua Christian Haryono, Eikon Galang Rafhael Sanjaya, Revel Nico Lai
## Pembagian Tugas Kelompok

- **Revel Nico Lai (Arsitektur Data, File I/O & UI):** Merancang struktur data (`struct ItemStok` dan `struct Pesanan`) beserta variabel global, mengimplementasikan penyimpanan file permanen (`loadData()` dan `saveData()` untuk `stok_lalapan.txt`, `pesanan_lalapan.txt`, dan `counter_stok.txt`), alur menu utama di `main()`, serta berkolaborasi dalam perancangan tampilan & utilitas UI (`cetakBanner()`, `cetakTerimaKasih()`, `clearBuffer()`, `pauseScreen()`).

- **Eikon Galang (CRUD Stok & Menu Ibu Kantin):** Mengimplementasikan seluruh pengelolaan menu dan stok warung, yaitu `tambahStok()` dengan sistem ID otomatis unik (`ST-xx`), `tampilkanStok()` dengan tabel rapi dan indikator `[TIPIS]` untuk stok `<= 5`, `updateStok()` untuk restok harian/ubah harga menggunakan pointer, serta `hapusStok()` untuk menghapus item dan menggeser indeks array.

- **Joshua Christian Haryono (Transaksi Pesanan, Searching, Sorting & UI):** Mengimplementasikan fitur transaksi pembeli yaitu `buatPesanan()` (validasi stok, hitung total otomatis, kurangi stok, cetak nota), `tampilkanPesanan()`, `updateStatusPesanan()`, dan `batalkanPesanan()` (pengembalian stok ke daftar stok), fitur pencarian `cariStok()` (*Linear Search* + `strstr()`), pengurutan harga `sortStokHarga()` (*Bubble Sort Ascending*), serta berkolaborasi dalam perancangan tampilan & utilitas UI (`cetakBanner()`, `cetakTerimaKasih()`, `clearBuffer()`, `pauseScreen()`).
