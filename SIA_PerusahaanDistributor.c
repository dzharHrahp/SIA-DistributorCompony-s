#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
int getch(void)
{
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

/* ================= KONSTANTA & STRUKTUR DATA ================= */

#define MAX_BARANG 100
#define MAX_SUPPLIER 100
#define MAX_PELANGGAN 100

#define KODE_WIDTH 7
#define NAMA_WIDTH 21
#define STOK_WIDTH 13
#define HARGA_WIDTH 13
#define NILAI_WIDTH 20

/* ================= PROTOTYPE FUNCTION ================= */

void tampilMenu();
int inputMenu(char pesan[]);
void gotoxy(int x, int y);
void inputUsername(char username[]);
void inputPassword(char password[]);
int login();

int inputAngka(char pesan[]);
int inputKodeBarang(char kodeBarang[][10], int n, char kode[]);
int inputJumlahJual(int stokBarang[], int idx);
int inputJumlahBeli();
int cariBarang(char kodeBarang[][10], int n, char kode[]);
void delay2Detik();

void tampilJurnalIntro()
{
    /* Dibuat kosong agar tampilan jurnal langsung seperti contoh gambar */
    printf("\n");
}

void tampilHeaderJurnal(char judul[])
{
    /* Judul tetap diterima dari transaksi, tetapi tampilan utama dibuat seperti contoh */
    (void)judul;
    printf("Jurnal:\n");
}

void tampilBarisJurnal(char sisi[], char akun[], int nominal)
{
    if (strcmp(sisi, "Debit") == 0)
    {
        printf("D.  %-24s Rp.%12d\n", akun, nominal);
    }
    else
    {
        printf("        K.  %-18s Rp.%12d\n", akun, nominal);
    }
}

void tampilFooterJurnal()
{
    printf("-----------------------------------------------------------------------------\n");
}

void tampilKeterangan(char keterangan[])
{
    /* Keterangan tetap ditampilkan, sesuai permintaan boleh ada */
    printf("\nKeterangan : %s\n", keterangan);
}

void tampilAkunNeracaSaldo(char nama[], int debit, int kredit)
{
    if (debit != 0)
    {
        printf("%-28s Rp.%12d %18s\n", nama, debit, "");
    }
    else if (kredit != 0)
    {
        printf("%-28s %18s Rp.%12d\n", nama, "", kredit);
    }
}

void tampilAkunNeracaSaldoLengkap(char nama[], int saldo, char posisiNormal[])
{
    if (strcmp(posisiNormal, "Debit") == 0)
    {
        if (saldo >= 0)
            printf("%-28s Rp.%12d %18s\n", nama, saldo, "");
        else
            printf("%-28s %18s Rp.%12d\n", nama, "", -saldo);
    }
    else
    {
        if (saldo >= 0)
            printf("%-28s %18s Rp.%12d\n", nama, "", saldo);
        else
            printf("%-28s Rp.%12d %18s\n", nama, -saldo, "");
    }
}

int cariSupplier(char namaSupplier[][100], int n, char nama[]);
void tambahUtangSupplier(char namaSupplier[][100], int utangSupplier[], int *n, char nama[], int jumlah);
void kurangiUtangSupplier(char namaSupplier[][100], int utangSupplier[], int n, char nama[], int jumlah);
void tampilDaftarSupplier(char namaSupplier[][100], int utangSupplier[], int n);
void tampilDaftarBarang(char kodeBarang[][10], char namaBarang[][50], int stokBarang[], int hargaBeliBarang[], int n);

int cariPelanggan(char namaPelanggan[][100], int n, char nama[]);
void tambahPiutangPelanggan(char namaPelanggan[][100], int piutangPelanggan[], int *n, char nama[], int jumlah);
void kurangiPiutangPelanggan(char namaPelanggan[][100], int piutangPelanggan[], int n, char nama[], int jumlah);
void tampilDaftarPelanggan(char namaPelanggan[][100], int piutangPelanggan[], int n);

void penjualanKredit(
    int *piutangDagang,
    int *totalPenjualan,
    int *hpp,
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n,
    char namaPelanggan[][100],
    int piutangPelanggan[],
    int *jumlahPelanggan);

void pembelianKredit(
    int *utangDagang,
    int *totalPembelian,
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n,
    char namaSupplier[][100],
    int utangSupplier[],
    int *jumlahSupplier);

void penerimaanKas(
    int *kas,
    int *piutangDagang,
    int *pendapatanLain,
    int *uangMukaPenjualan,
    int *kasMasuk,
    char namaPelanggan[][100],
    int piutangPelanggan[],
    int jumlahPelanggan);

void pengeluaranKas(
    int *kas,
    int *utangDagang,
    int *bebanOperasional,
    int *bebanGaji,
    int *bebanPengiriman,
    int *bebanSewa,
    int *perlengkapan,
    int *kasKeluar,
    char namaSupplier[][100],
    int utangSupplier[],
    int jumlahSupplier);

void cekPersediaan(
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n);

/* ================= IMPLEMENTASI FUNCTION UTAMA ================= */

void delay2Detik()
{
#ifdef _WIN32
    Sleep(2000);
#else
    sleep(1);
#endif
}

int inputMenu(char pesan[])
{
    char teks[50];
    char *cek;
    int nilai;

    while (1)
    {
        printf("%s", pesan);
        scanf("%s", teks);
        nilai = (int)strtol(teks, &cek, 10);
        if (*cek == '\0' && nilai >= 0)
            return nilai;
        printf("Input tidak valid!\n");
    }
}

void gotoxy(int x, int y)
{
#ifdef _WIN32
    COORD posisi;
    posisi.X = x;
    posisi.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posisi);
#else
    printf("\033[%d;%dH", y + 1, x + 1);
#endif
}

void inputUsername(char username[])
{
    int i = 0;
    char ch;
    while (1)
    {
        ch = getch();
        if (ch == 13 || ch == 10)
        {
            username[i] = '\0';
            break;
        }
        else if (ch == 8 || ch == 127)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (i < 49)
        {
            username[i++] = ch;
            printf("%c", ch);
        }
    }
}

void inputPassword(char password[])
{
    int i = 0;
    char ch;
    while (1)
    {
        ch = getch();
        if (ch == 13 || ch == 10)
        {
            password[i] = '\0';
            break;
        }
        else if (ch == 8 || ch == 127)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (i < 49)
        {
            password[i++] = ch;
            printf("*");
        }
    }
}

int login()
{
    char username[50];
    char password[50];
    int percobaan = 0;

#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

    while (percobaan < 3)
    {
        printf("=============================================\n");
        printf("                 LOGIN SISTEM\n");
        printf("=============================================\n");
        printf("Username : ");
        inputUsername(username);
        printf("\nPassword : ");
        inputPassword(password);
        printf("\n");

        if (strcmp(username, "Admin") == 0 && strcmp(password, "kelompok1_kerenn") == 0)
        {
            printf("Login berhasil!\n");
            delay2Detik();
#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif
            return 1;
        }

        percobaan++;
        printf("Username atau Password salah!\n\n");
    }

    printf("Anda gagal login 3 kali!\n");
    return 0;
}

int inputAngka(char pesan[])
{
    char teks[50];
    char *cek;
    int nilai;
    int percobaan = 0;

    while (percobaan < 3)
    {
        printf("%s", pesan);
        scanf("%s", teks);
        nilai = (int)strtol(teks, &cek, 10);
        if (*cek == '\0' && nilai > 0)
            return nilai;
        printf("Input tidak valid! Jumlah tidak boleh nol atau negatif.\n\n");
        percobaan++;
    }
    return -1;
}

int cariBarang(char kodeBarang[][10], int n, char kode[])
{
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(kodeBarang[i], kode) == 0)
            return i;
    return -1;
}

int inputKodeBarang(char kodeBarang[][10], int n, char kode[])
{
    int percobaan = 0;
    int idx;
    while (percobaan < 3)
    {
        printf("Masukkan kode barang : ");
        scanf("%s", kode);
        idx = cariBarang(kodeBarang, n, kode);
        if (idx != -1)
            return idx;
        printf("Kode barang tidak ditemukan!\n\n");
        percobaan++;
    }
    return -1;
}

int inputJumlahJual(int stokBarang[], int idx)
{
    int jumlah = inputAngka("Jumlah barang : ");
    if (jumlah == -1)
        return -1;
    if (jumlah > stokBarang[idx])
    {
        printf("Stok tidak mencukupi! Stok tersedia hanya %d unit.\n", stokBarang[idx]);
        return -1;
    }
    return jumlah;
}

int inputJumlahBeli()
{
    return inputAngka("Jumlah barang : ");
}

void tampilMenu()
{
    printf("\n");
    printf("=============================================\n");
    printf("   SISTEM INFORMASI AKUNTANSI DISTRIBUSI\n");
    printf("=============================================\n\n");
    printf("1. Penjualan Kredit\n");
    printf("2. Pembelian Kredit\n");
    printf("3. Penerimaan Kas\n");
    printf("4. Pengeluaran Kas\n");
    printf("5. Cek Persediaan\n");
    printf("0. Keluar Program & Tampilkan Laporan Keuangan\n\n");
    printf("=============================================\n");
}

int cariSupplier(char namaSupplier[][100], int n, char nama[])
{
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(namaSupplier[i], nama) == 0)
            return i;
    return -1;
}

void tambahUtangSupplier(char namaSupplier[][100], int utangSupplier[], int *n, char nama[], int jumlah)
{
    int idx = cariSupplier(namaSupplier, *n, nama);
    if (idx != -1)
    {
        utangSupplier[idx] += jumlah;
        return;
    }
    if (*n < MAX_SUPPLIER)
    {
        strcpy(namaSupplier[*n], nama);
        utangSupplier[*n] = jumlah;
        (*n)++;
    }
}

void kurangiUtangSupplier(char namaSupplier[][100], int utangSupplier[], int n, char nama[], int jumlah)
{
    int idx = cariSupplier(namaSupplier, n, nama);
    if (idx != -1)
    {
        utangSupplier[idx] -= jumlah;
        if (utangSupplier[idx] < 0)
            utangSupplier[idx] = 0;
    }
}

void tampilDaftarSupplier(char namaSupplier[][100], int utangSupplier[], int n)
{
    int i, ada = 0;
    printf("\nDaftar Utang kepada Supplier:\n");
    printf("------------------------------------------\n");
    printf("No   Nama Supplier             Utang\n");
    printf("------------------------------------------\n");
    for (i = 0; i < n; i++)
        if (utangSupplier[i] > 0)
        {
            printf("%-4d %-23s Rp. %d\n", i + 1, namaSupplier[i], utangSupplier[i]);
            ada = 1;
        }
    if (!ada)
        printf("(Tidak ada supplier yang berutang)\n");
    printf("------------------------------------------\n");
}

void tampilDaftarBarang(char kodeBarang[][10], char namaBarang[][50], int stokBarang[], int hargaBeliBarang[], int n)
{
    int i;
    printf("\nDaftar Barang:\n");
    printf("--------------------------------------------------------\n");
    printf("Kode   Nama Barang              Stok   Harga Beli\n");
    printf("--------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-6s %-24s %-6d Rp. %d\n", kodeBarang[i], namaBarang[i], stokBarang[i], hargaBeliBarang[i]);
    printf("--------------------------------------------------------\n");
}

int cariPelanggan(char namaPelanggan[][100], int n, char nama[])
{
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(namaPelanggan[i], nama) == 0)
            return i;
    return -1;
}

void tambahPiutangPelanggan(char namaPelanggan[][100], int piutangPelanggan[], int *n, char nama[], int jumlah)
{
    int idx = cariPelanggan(namaPelanggan, *n, nama);
    if (idx != -1)
    {
        piutangPelanggan[idx] += jumlah;
        return;
    }
    if (*n < MAX_PELANGGAN)
    {
        strcpy(namaPelanggan[*n], nama);
        piutangPelanggan[*n] = jumlah;
        (*n)++;
    }
}

void kurangiPiutangPelanggan(char namaPelanggan[][100], int piutangPelanggan[], int n, char nama[], int jumlah)
{
    int idx = cariPelanggan(namaPelanggan, n, nama);
    if (idx != -1)
    {
        piutangPelanggan[idx] -= jumlah;
        if (piutangPelanggan[idx] < 0)
            piutangPelanggan[idx] = 0;
    }
}

void tampilDaftarPelanggan(char namaPelanggan[][100], int piutangPelanggan[], int n)
{
    int i, ada = 0;
    printf("\nDaftar Pelanggan yang Berpiutang:\n");
    printf("------------------------------------------\n");
    printf("No   Nama Pelanggan           Piutang\n");
    printf("------------------------------------------\n");
    for (i = 0; i < n; i++)
        if (piutangPelanggan[i] > 0)
        {
            printf("%-4d %-23s Rp. %d\n", i + 1, namaPelanggan[i], piutangPelanggan[i]);
            ada = 1;
        }
    if (!ada)
        printf("(Tidak ada pelanggan yang berpiutang)\n");
    printf("------------------------------------------\n");
}

void penjualanKredit(
    int *piutangDagang,
    int *totalPenjualan,
    int *hpp,
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n,
    char namaPelanggan[][100],
    int piutangPelanggan[],
    int *jumlahPelanggan)
{
    char pelanggan[100], kode[10];
    int idx, hargaJual, jumlahBarang, totalJual, totalHPP;

    printf("\n=============================================\n");
    printf("             PENJUALAN KREDIT\n");
    printf("=============================================\n\n");
    printf("Nama pelanggan      : ");
    scanf(" %[^\n]", pelanggan);
    tampilDaftarBarang(kodeBarang, namaBarang, stokBarang, hargaBeliBarang, n);
    idx = inputKodeBarang(kodeBarang, n, kode);
    if (idx == -1)
        return;
    printf("Nama barang         : %s\n", namaBarang[idx]);
    printf("Harga pokok/satuan  : %d\n", hargaBeliBarang[idx]);
    hargaJual = inputAngka("Harga jual/satuan   : ");
    if (hargaJual == -1)
        return;
    jumlahBarang = inputJumlahJual(stokBarang, idx);
    if (jumlahBarang == -1)
        return;

    totalJual = jumlahBarang * hargaJual;
    totalHPP = jumlahBarang * hargaBeliBarang[idx];
    *piutangDagang += totalJual;
    *totalPenjualan += totalJual;
    *hpp += totalHPP;
    stokBarang[idx] -= jumlahBarang;
    tambahPiutangPelanggan(namaPelanggan, piutangPelanggan, jumlahPelanggan, pelanggan, totalJual);

    printf("\nTotal penjualan     : Rp. %d\n", totalJual);
    printf("Total HPP           : Rp. %d\n", totalHPP);
    printf("\nTransaksi berhasil disimpan.\n");

    tampilJurnalIntro();
    tampilHeaderJurnal("Jurnal Penjualan Kredit");
    tampilBarisJurnal("Debit", "Piutang Usaha", totalJual);
    tampilBarisJurnal("Kredit", "Penjualan", totalJual);
    tampilKeterangan("Mencatat penjualan barang secara kredit kepada pelanggan.");
    tampilFooterJurnal();

    tampilHeaderJurnal("Jurnal Harga Pokok Penjualan");
    tampilBarisJurnal("Debit", "Harga Pokok Penjualan", totalHPP);
    tampilBarisJurnal("Kredit", "Persediaan Barang", totalHPP);
    tampilKeterangan("Mencatat pengurangan persediaan karena barang telah dijual.");
    tampilFooterJurnal();
}

void pembelianKredit(
    int *utangDagang,
    int *totalPembelian,
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n,
    char namaSupplier[][100],
    int utangSupplier[],
    int *jumlahSupplier)
{
    char supplier[100], kode[10];
    int idx, hargaBeli, jumlahBarang, totalBeli;

    printf("\n=============================================\n");
    printf("             PEMBELIAN KREDIT\n");
    printf("=============================================\n\n");
    printf("Nama supplier       : ");
    scanf(" %[^\n]", supplier);
    tampilDaftarBarang(kodeBarang, namaBarang, stokBarang, hargaBeliBarang, n);
    idx = inputKodeBarang(kodeBarang, n, kode);
    if (idx == -1)
        return;
    printf("Nama barang         : %s\n", namaBarang[idx]);
    hargaBeli = hargaBeliBarang[idx];
    printf("Harga beli/satuan   : Rp. %d\n", hargaBeli);
    jumlahBarang = inputJumlahBeli();
    if (jumlahBarang == -1)
        return;

    totalBeli = jumlahBarang * hargaBeli;
    *utangDagang += totalBeli;
    *totalPembelian += totalBeli;
    stokBarang[idx] += jumlahBarang;
    /* Harga beli memakai harga default barang, tidak diinput manual */
    tambahUtangSupplier(namaSupplier, utangSupplier, jumlahSupplier, supplier, totalBeli);

    printf("\nTotal pembelian     : Rp. %d\n", totalBeli);
    printf("\nTransaksi berhasil disimpan.\n");
    tampilJurnalIntro();
    tampilHeaderJurnal("Jurnal Pembelian Kredit");
    tampilBarisJurnal("Debit", "Persediaan Barang", totalBeli);
    tampilBarisJurnal("Kredit", "Utang Usaha", totalBeli);
    tampilKeterangan("Mencatat pembelian barang dagang secara kredit dari supplier.");
    tampilFooterJurnal();
}

void penerimaanKas(
    int *kas,
    int *piutangDagang,
    int *pendapatanLain,
    int *uangMukaPenjualan,
    int *kasMasuk,
    char namaPelanggan[][100],
    int piutangPelanggan[],
    int jumlahPelanggan)
{
    int pilihan, bayar;
    printf("\n=============================================\n");
    printf("              PENERIMAAN KAS\n");
    printf("=============================================\n\n");
    printf("1. Penerimaan Pelunasan Piutang\n");
    printf("2. Penerimaan Uang Muka Pelanggan\n");
    printf("3. Penerimaan Pendapatan Lain-lain\n");
    printf("=============================================\n");
    pilihan = inputAngka("Pilih jenis penerimaan kas : ");
    if (pilihan == -1)
        return;

    if (pilihan == 1)
    {
        char pelanggan[100];
        int idxPelanggan;
        tampilDaftarPelanggan(namaPelanggan, piutangPelanggan, jumlahPelanggan);
        printf("Nama pelanggan      : ");
        scanf(" %[^\n]", pelanggan);
        idxPelanggan = cariPelanggan(namaPelanggan, jumlahPelanggan, pelanggan);
        if (idxPelanggan == -1)
        {
            printf("Nama pelanggan tidak ditemukan!\n");
            return;
        }
        printf("Piutang pelanggan   : Rp. %d\n", piutangPelanggan[idxPelanggan]);
        bayar = inputAngka("Jumlah pembayaran   : ");
        if (bayar == -1 || bayar > piutangPelanggan[idxPelanggan])
        {
            printf("Transaksi dibatalkan.\n");
            return;
        }
        *kas += bayar;
        *kasMasuk += bayar;
        *piutangDagang -= bayar;
        kurangiPiutangPelanggan(namaPelanggan, piutangPelanggan, jumlahPelanggan, pelanggan, bayar);
        tampilJurnalIntro();
        tampilHeaderJurnal("Jurnal Penerimaan Pelunasan Piutang");
        tampilBarisJurnal("Debit", "Kas", bayar);
        tampilBarisJurnal("Kredit", "Piutang Usaha", bayar);
        tampilKeterangan("Mencatat penerimaan kas dari pelanggan atas pelunasan piutang.");
        tampilFooterJurnal();
    }
    else if (pilihan == 2)
    {
        char pelanggan[100];
        printf("Nama pelanggan      : ");
        scanf(" %[^\n]", pelanggan);
        bayar = inputAngka("Jumlah uang muka    : ");
        if (bayar == -1)
            return;
        *kas += bayar;
        *kasMasuk += bayar;
        *uangMukaPenjualan += bayar;
        tampilJurnalIntro();
        tampilHeaderJurnal("Jurnal Penerimaan Uang Muka");
        tampilBarisJurnal("Debit", "Kas", bayar);
        tampilBarisJurnal("Kredit", "Pendapatan Dibayar Dimuka", bayar);
        tampilKeterangan("Mencatat penerimaan uang muka dari pelanggan.");
        tampilFooterJurnal();
    }
    else if (pilihan == 3)
    {
        char namaPendapatan[100];
        printf("Nama pendapatan     : ");
        scanf(" %[^\n]", namaPendapatan);
        bayar = inputAngka("Jumlah pendapatan   : ");
        if (bayar == -1)
            return;
        *kas += bayar;
        *kasMasuk += bayar;
        *pendapatanLain += bayar;
        tampilJurnalIntro();
        tampilHeaderJurnal("Jurnal Penerimaan Pendapatan Lain-lain");
        tampilBarisJurnal("Debit", "Kas", bayar);
        tampilBarisJurnal("Kredit", "Pendapatan Lain-lain", bayar);
        tampilKeterangan("Mencatat penerimaan kas dari pendapatan lain-lain.");
        tampilFooterJurnal();
    }
    else
        printf("Pilihan tidak tersedia.\n");
}

void pengeluaranKas(
    int *kas,
    int *utangDagang,
    int *bebanOperasional,
    int *bebanGaji,
    int *bebanPengiriman,
    int *bebanSewa,
    int *perlengkapan,
    int *kasKeluar,
    char namaSupplier[][100],
    int utangSupplier[],
    int jumlahSupplier)
{
    int pilihan, jumlah;
    printf("\n=============================================\n");
    printf("              PENGELUARAN KAS\n");
    printf("=============================================\n\n");
    printf("1. Pembayaran Utang ke Supplier\n");
    printf("2. Pembayaran Beban Operasional\n");
    printf("3. Pembayaran Gaji Karyawan\n");
    printf("4. Pembayaran Biaya Pengiriman\n");
    printf("5. Pembelian Perlengkapan\n");
    printf("6. Pembayaran Sewa Gudang/Toko\n");
    printf("=============================================\n");
    pilihan = inputAngka("Pilih jenis pengeluaran kas : ");
    if (pilihan == -1)
        return;

    if (pilihan == 1)
    {
        char supplier[100];
        int idxSupplier;
        tampilDaftarSupplier(namaSupplier, utangSupplier, jumlahSupplier);
        printf("Nama supplier       : ");
        scanf(" %[^\n]", supplier);
        idxSupplier = cariSupplier(namaSupplier, jumlahSupplier, supplier);
        if (idxSupplier == -1)
        {
            printf("Nama supplier tidak ditemukan!\n");
            return;
        }
        printf("Utang supplier      : Rp. %d\n", utangSupplier[idxSupplier]);
        jumlah = inputAngka("Jumlah pembayaran   : ");
        if (jumlah == -1 || jumlah > utangSupplier[idxSupplier] || jumlah > *kas)
        {
            printf("Transaksi dibatalkan.\n");
            return;
        }
        *kas -= jumlah;
        *kasKeluar += jumlah;
        *utangDagang -= jumlah;
        kurangiUtangSupplier(namaSupplier, utangSupplier, jumlahSupplier, supplier, jumlah);
        tampilJurnalIntro();
        tampilHeaderJurnal("Jurnal Pembayaran Utang ke Supplier");
        tampilBarisJurnal("Debit", "Utang Usaha", jumlah);
        tampilBarisJurnal("Kredit", "Kas", jumlah);
        tampilKeterangan("Mencatat pembayaran utang kepada supplier.");
        tampilFooterJurnal();
    }
    else if (pilihan >= 2 && pilihan <= 6)
    {
        char nama[100];
        char akun[50];
        printf("Nama keterangan     : ");
        scanf(" %[^\n]", nama);
        jumlah = inputAngka("Jumlah pembayaran   : ");
        if (jumlah == -1 || jumlah > *kas)
        {
            printf("Kas tidak mencukupi / transaksi dibatalkan.\n");
            return;
        }
        *kas -= jumlah;
        *kasKeluar += jumlah;

        if (pilihan == 2)
        {
            *bebanOperasional += jumlah;
            strcpy(akun, "Beban Operasional");
        }
        else if (pilihan == 3)
        {
            *bebanGaji += jumlah;
            strcpy(akun, "Beban Gaji");
        }
        else if (pilihan == 4)
        {
            *bebanPengiriman += jumlah;
            strcpy(akun, "Beban Pengiriman");
        }
        else if (pilihan == 5)
        {
            *perlengkapan += jumlah;
            strcpy(akun, "Perlengkapan");
        }
        else
        {
            *bebanSewa += jumlah;
            strcpy(akun, "Beban Sewa");
        }

        tampilJurnalIntro();
        tampilHeaderJurnal("Jurnal Pengeluaran Kas");
        tampilBarisJurnal("Debit", akun, jumlah);
        tampilBarisJurnal("Kredit", "Kas", jumlah);
        tampilKeterangan("Mencatat transaksi pengeluaran kas perusahaan.");
        tampilFooterJurnal();
    }
    else
        printf("Pilihan tidak tersedia.\n");
}

void cekPersediaan(
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n)
{
    int i, totalNilai = 0, nilai;
    printf("\n=============================================\n");
    printf("              CEK PERSEDIAAN\n");
    printf("=============================================\n\n");
    printf("%-7s%-21s%-13s%-13s%-20s\n", "Kode", "Nama Barang", "Stok Akhir", "Harga Beli", "Nilai Persediaan");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
    {
        nilai = stokBarang[i] * hargaBeliBarang[i];
        printf("%-7s%-21s%-13d%-13dRp. %d\n", kodeBarang[i], namaBarang[i], stokBarang[i], hargaBeliBarang[i], nilai);
        totalNilai += nilai;
    }
    printf("------------------------------------------------------------------------\n");
    printf("%-54sRp. %d\n", "Total Nilai Persediaan", totalNilai);
    printf("=============================================\n");
}

void tampilNeracaSaldoAwal(
    int totalPenjualan,
    int piutangDagang,
    int utangDagang,
    int kas,
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n,
    int hpp,
    int bebanOperasional,
    int bebanGaji,
    int bebanPengiriman,
    int bebanSewa,
    int pendapatanLain,
    int perlengkapan,
    int modalPemilik,
    int pendapatanDiterimaDimuka)
{
    int i;
    int nilaiPersediaan = 0;
    int totalDebit;
    int totalKredit;

    for (i = 0; i < n; i++)
    {
        nilaiPersediaan += stokBarang[i] * hargaBeliBarang[i];
    }

    totalDebit = kas + piutangDagang + nilaiPersediaan + perlengkapan + hpp +
                 bebanOperasional + bebanGaji + bebanPengiriman + bebanSewa;

    totalKredit = utangDagang + pendapatanDiterimaDimuka + modalPemilik +
                  totalPenjualan + pendapatanLain;

    printf("\n");
    printf("                         IKHTISAR KEUANGAN PERUSAHAAN\n\n");
    printf("============================= NERACA SALDO =============================\n");
    printf("%-28s %18s %18s\n", "NAMA AKUN", "DEBIT", "KREDIT");
    printf("========================================================================\n");
    tampilAkunNeracaSaldoLengkap("Kas", kas, "Debit");
    tampilAkunNeracaSaldoLengkap("Piutang Usaha", piutangDagang, "Debit");
    tampilAkunNeracaSaldoLengkap("Persediaan Barang", nilaiPersediaan, "Debit");
    tampilAkunNeracaSaldoLengkap("Perlengkapan", perlengkapan, "Debit");
    tampilAkunNeracaSaldoLengkap("Harga Pokok Penjualan", hpp, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Operasional", bebanOperasional, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Gaji", bebanGaji, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Pengiriman", bebanPengiriman, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Sewa", bebanSewa, "Debit");
    tampilAkunNeracaSaldoLengkap("Utang Usaha", utangDagang, "Kredit");
    tampilAkunNeracaSaldoLengkap("Pendapatan Dibayar Dimuka", pendapatanDiterimaDimuka, "Kredit");
    tampilAkunNeracaSaldoLengkap("Modal Pemilik", modalPemilik, "Kredit");
    tampilAkunNeracaSaldoLengkap("Penjualan", totalPenjualan, "Kredit");
    tampilAkunNeracaSaldoLengkap("Pendapatan Lain-lain", pendapatanLain, "Kredit");
    printf("========================================================================\n");
    printf("%-28s Rp.%12d %18s Rp.%12d\n", "Jumlah", totalDebit, "", totalKredit);
    printf("========================================================================\n\n");

    (void)kodeBarang;
    (void)namaBarang;
}

void laporanKeuangan(
    int totalPenjualan,
    int totalPembelian,
    int piutangDagang,
    int utangDagang,
    int kasMasuk,
    int kasKeluar,
    int kas,
    char kodeBarang[][10],
    char namaBarang[][50],
    int stokBarang[],
    int hargaBeliBarang[],
    int n,
    int hpp,
    int bebanOperasional,
    int bebanGaji,
    int bebanPengiriman,
    int bebanSewa,
    int pendapatanLain,
    int perlengkapan,
    int modalPemilik,
    int uangMukaPenjualan)
{
    int i;
    int nilaiPersediaan = 0;
    int pendapatanTotal;
    int totalBeban;
    int labaBersih;
    int saldoLabaAwal = 0;
    int dividen = 0;
    int saldoLabaAkhir;

    int totalDebit;
    int totalKredit;
    int totalAset;
    int totalKewajiban;
    int totalModal;
    int totalKewajibanModal;

    for (i = 0; i < n; i++)
    {
        nilaiPersediaan += stokBarang[i] * hargaBeliBarang[i];
    }

    pendapatanTotal = totalPenjualan + pendapatanLain;
    totalBeban = hpp + bebanOperasional + bebanGaji + bebanPengiriman + bebanSewa;
    labaBersih = pendapatanTotal - totalBeban;
    saldoLabaAkhir = saldoLabaAwal + labaBersih - dividen;

    /* Neraca saldo sebelum penutupan: aset + beban di debit, kewajiban + modal + pendapatan di kredit */
    totalDebit = kas + piutangDagang + nilaiPersediaan + perlengkapan + hpp +
                 bebanOperasional + bebanGaji + bebanPengiriman + bebanSewa;
    totalKredit = utangDagang + uangMukaPenjualan + modalPemilik +
                  totalPenjualan + pendapatanLain;

    totalAset = kas + piutangDagang + nilaiPersediaan + perlengkapan;
    totalKewajiban = utangDagang + uangMukaPenjualan;
    totalModal = modalPemilik + saldoLabaAkhir;
    totalKewajibanModal = totalKewajiban + totalModal;

    printf("\n");
    printf("                         IKHTISAR KEUANGAN PERUSAHAAN\n\n");
    printf("============================= NERACA SALDO =============================\n");
    printf("%-28s %18s %18s\n", "NAMA AKUN", "DEBIT", "KREDIT");
    printf("========================================================================\n");
    tampilAkunNeracaSaldoLengkap("Kas", kas, "Debit");
    tampilAkunNeracaSaldoLengkap("Piutang Usaha", piutangDagang, "Debit");
    tampilAkunNeracaSaldoLengkap("Persediaan Barang", nilaiPersediaan, "Debit");
    tampilAkunNeracaSaldoLengkap("Perlengkapan", perlengkapan, "Debit");
    tampilAkunNeracaSaldoLengkap("Harga Pokok Penjualan", hpp, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Operasional", bebanOperasional, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Gaji", bebanGaji, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Pengiriman", bebanPengiriman, "Debit");
    tampilAkunNeracaSaldoLengkap("Beban Sewa", bebanSewa, "Debit");
    tampilAkunNeracaSaldoLengkap("Utang Usaha", utangDagang, "Kredit");
    tampilAkunNeracaSaldoLengkap("Pendapatan Dibayar Dimuka", uangMukaPenjualan, "Kredit");
    tampilAkunNeracaSaldoLengkap("Modal Pemilik", modalPemilik, "Kredit");
    tampilAkunNeracaSaldoLengkap("Penjualan", totalPenjualan, "Kredit");
    tampilAkunNeracaSaldoLengkap("Pendapatan Lain-lain", pendapatanLain, "Kredit");
    printf("========================================================================\n");
    printf("%-28s Rp.%12d %18s Rp.%12d\n", "Jumlah", totalDebit, "", totalKredit);
    printf("========================================================================\n\n\n");

    /* ===================== LAPORAN LABA RUGI ===================== */
    printf("                         PT. PERUSAHAAN DISTRIBUTOR\n");
    printf("                            LAPORAN LABA RUGI\n");
    printf("                UNTUK PERIODE YANG BERAKHIR 31 DESEMBER 2025\n");
    printf("========================================================================\n");
    printf("%-34s %20s Rp.%12d\n", "Penjualan", "", totalPenjualan);
    printf("%-34s %20s Rp.%12d\n", "Pendapatan Lain-lain", "", pendapatanLain);
    printf("%54s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n\n", "Total Pendapatan", "", pendapatanTotal);

    printf("%-34s Rp.%12d\n", "Harga Pokok Penjualan", hpp);
    printf("%-34s Rp.%12d\n", "Beban Operasional", bebanOperasional);
    printf("%-34s Rp.%12d\n", "Beban Gaji", bebanGaji);
    printf("%-34s Rp.%12d\n", "Beban Pengiriman", bebanPengiriman);
    printf("%-34s Rp.%12d\n", "Beban Sewa", bebanSewa);
    printf("%34s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n", "Total Beban", "", totalBeban);
    printf("%54s---------------- -\n", "");
    printf("%-34s %20s Rp.%12d\n", "LABA/RUGI BERSIH", "", labaBersih);
    printf("========================================================================\n\n\n");

    /* ===================== LAPORAN SALDO LABA ===================== */
    printf("                         PT. PERUSAHAAN DISTRIBUTOR\n");
    printf("                            LAPORAN SALDO LABA\n");
    printf("                UNTUK PERIODE YANG BERAKHIR 31 DESEMBER 2025\n");
    printf("========================================================================\n");
    printf("%-34s %20s Rp.%12d\n", "Saldo Laba Awal", "", saldoLabaAwal);
    printf("%-34s %20s Rp.%12d\n", "LABA/RUGI BERSIH", "", labaBersih);
    printf("%-34s %19s(Rp.%12d)\n", "Dividen", "", dividen);
    printf("%54s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n", "Saldo Laba Akhir", "", saldoLabaAkhir);
    printf("========================================================================\n\n\n");

    /* ===================== LAPORAN POSISI KEUANGAN ===================== */
    printf("                         PT. PERUSAHAAN DISTRIBUTOR\n");
    printf("                         LAPORAN POSISI KEUANGAN\n");
    printf("                              31 DESEMBER 2025\n");
    printf("========================================================================\n");
    printf("                               ASET\n");
    printf("%-34s Rp.%12d\n", "Kas", kas);
    printf("%-34s Rp.%12d\n", "Piutang Usaha", piutangDagang);
    printf("%-34s Rp.%12d\n", "Persediaan Barang", nilaiPersediaan);
    printf("%-34s Rp.%12d\n", "Perlengkapan", perlengkapan);
    printf("%34s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n\n", "Total Aset", "", totalAset);

    printf("                         KEWAJIBAN & MODAL\n");
    printf("%-34s\n", "KEWAJIBAN");
    printf("%-34s %20s Rp.%12d\n", "Utang Usaha", "", utangDagang);
    printf("%-34s %20s Rp.%12d\n", "Pendapatan Dibayar Dimuka", "", uangMukaPenjualan);
    printf("%54s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n\n", "Total Kewajiban", "", totalKewajiban);

    printf("%-34s\n", "MODAL");
    printf("%-34s Rp.%12d\n", "Modal Pemilik", modalPemilik);
    printf("%-34s Rp.%12d\n", "Saldo Laba Akhir", saldoLabaAkhir);
    printf("%34s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n", "Total Modal", "", totalModal);
    printf("%54s---------------- +\n", "");
    printf("%-34s %20s Rp.%12d\n\n", "Total Kewajiban & Modal", "", totalKewajibanModal);
    printf("========================================================================\n");
    printf("-------------------------------PROGRAM SELESAI---------------------------\n");

    if (totalDebit != totalKredit || totalAset != totalKewajibanModal)
    {
        printf("\nPERINGATAN: Laporan belum balance. Periksa akun transaksi.\n");
    }

    (void)totalPembelian;
    (void)kasMasuk;
    (void)kasKeluar;
    (void)kodeBarang;
    (void)namaBarang;
}

int main()
{
    if (!login())
    {
        return 0;
    }

    int pilihan;

    /* DATA BARANG DAGANGAN */
    char kodeBarang[MAX_BARANG][10];
    char namaBarang[MAX_BARANG][50];
    int stokBarang[MAX_BARANG];
    int hargaBeliBarang[MAX_BARANG];

    strcpy(kodeBarang[0], "B001");
    strcpy(namaBarang[0], "Beras 5 Kg");
    stokBarang[0] = 12;
    hargaBeliBarang[0] = 55000;

    strcpy(kodeBarang[1], "B002");
    strcpy(namaBarang[1], "Minyak Goreng 1L");
    stokBarang[1] = 35;
    hargaBeliBarang[1] = 14000;

    strcpy(kodeBarang[2], "B003");
    strcpy(namaBarang[2], "Gula Pasir 1 Kg");
    stokBarang[2] = 30;
    hargaBeliBarang[2] = 12000;
    int jumlahBarang = 3;

    char namaSupplier[MAX_SUPPLIER][100];
    int utangSupplier[MAX_SUPPLIER];
    int jumlahSupplier = 3;

    strcpy(namaSupplier[0], "Izhar");
    utangSupplier[0] = 1100000;

    strcpy(namaSupplier[1], "Faiq");
    utangSupplier[1] = 500000;

    strcpy(namaSupplier[2], "Budi");
    utangSupplier[2] = 750000;

    char namaPelanggan[MAX_PELANGGAN][100];
    int piutangPelanggan[MAX_PELANGGAN];
    int jumlahPelanggan = 1;

    strcpy(namaPelanggan[0], "PT Sumber Rezeki");
    piutangPelanggan[0] = 500000;

    /* AKUN */
    int kas = 8500000;          /* Saldo awal kas */
    int piutangDagang = 500000; /* Saldo awal piutang */
    int utangDagang = 2350000;
    int totalPenjualan = 3000000; /* Saldo awal penjualan */
    int totalPembelian = 2350000;
    int hpp = 100000;               /* Saldo awal HPP */
    int pendapatanLain = 500000;    /* Saldo awal pendapatan lain-lain */
    int uangMukaPenjualan = 250000; /* Akun: Pendapatan Dibayar Dimuka */
    int bebanOperasional = 300000;
    int bebanGaji = 500000;
    int bebanPengiriman = 150000;
    int bebanSewa = 250000;
    int perlengkapan = 500000;
    int kasMasuk = 0;
    int kasKeluar = 0;
    int nilaiPersediaanAwal = 0;
    int modalPemilik = 0;
    int i;

    for (i = 0; i < jumlahBarang; i++)
    {
        nilaiPersediaanAwal += stokBarang[i] * hargaBeliBarang[i];
    }

    modalPemilik = (kas + piutangDagang + nilaiPersediaanAwal + perlengkapan + hpp +
                    bebanOperasional + bebanGaji + bebanPengiriman + bebanSewa) -
                   (utangDagang + uangMukaPenjualan + totalPenjualan + pendapatanLain);

    /* Neraca saldo awal ditampilkan sebelum pilihan menu/transaksi */
    tampilNeracaSaldoAwal(
        totalPenjualan,
        piutangDagang,
        utangDagang,
        kas,
        kodeBarang,
        namaBarang,
        stokBarang,
        hargaBeliBarang,
        jumlahBarang,
        hpp,
        bebanOperasional,
        bebanGaji,
        bebanPengiriman,
        bebanSewa,
        pendapatanLain,
        perlengkapan,
        modalPemilik,
        uangMukaPenjualan);

    do
    {
        tampilMenu();

        pilihan = inputMenu("Pilih menu : ");

        switch (pilihan)
        {
        case 1:
            penjualanKredit(
                &piutangDagang,
                &totalPenjualan,
                &hpp,
                kodeBarang,
                namaBarang,
                stokBarang,
                hargaBeliBarang,
                jumlahBarang,
                namaPelanggan,
                piutangPelanggan,
                &jumlahPelanggan);

            printf("\nTekan Enter untuk kembali ke menu...");
            getchar();
            getchar();

            break;

        case 2:
            pembelianKredit(
                &utangDagang,
                &totalPembelian,
                kodeBarang,
                namaBarang,
                stokBarang,
                hargaBeliBarang,
                jumlahBarang,
                namaSupplier,
                utangSupplier,
                &jumlahSupplier);

            printf("\nTekan Enter untuk kembali ke menu...");
            getchar();
            getchar();

            break;

        case 3:
            penerimaanKas(
                &kas,
                &piutangDagang,
                &pendapatanLain,
                &uangMukaPenjualan,
                &kasMasuk,
                namaPelanggan,
                piutangPelanggan,
                jumlahPelanggan);

            printf("\nTekan Enter untuk kembali ke menu...");
            getchar();
            getchar();

            break;

        case 4:
            pengeluaranKas(
                &kas,
                &utangDagang,
                &bebanOperasional,
                &bebanGaji,
                &bebanPengiriman,
                &bebanSewa,
                &perlengkapan,
                &kasKeluar,
                namaSupplier,
                utangSupplier,
                jumlahSupplier);

            printf("\nTekan Enter untuk kembali ke menu...");
            getchar();
            getchar();

            break;

        case 5:
            cekPersediaan(
                kodeBarang,
                namaBarang,
                stokBarang,
                hargaBeliBarang,
                jumlahBarang);

            printf("\nTekan Enter untuk kembali ke menu...");
            getchar();
            getchar();

            break;

        case 0:
            cekPersediaan(
                kodeBarang,
                namaBarang,
                stokBarang,
                hargaBeliBarang,
                jumlahBarang);

            laporanKeuangan(
                totalPenjualan,
                totalPembelian,
                piutangDagang,
                utangDagang,
                kasMasuk,
                kasKeluar,
                kas,
                kodeBarang,
                namaBarang,
                stokBarang,
                hargaBeliBarang,
                jumlahBarang,
                hpp,
                bebanOperasional,
                bebanGaji,
                bebanPengiriman,
                bebanSewa,
                pendapatanLain,
                perlengkapan,
                modalPemilik,
                uangMukaPenjualan);

            printf("\nTerima kasih telah menggunakan program.\n");
            return 0;

        default:
            printf("\nPilihan tidak tersedia.\n");

            printf("\nTekan Enter untuk kembali ke menu...");
            getchar();
            getchar();
        }

    } while (pilihan != 0);

    return 0;
}
