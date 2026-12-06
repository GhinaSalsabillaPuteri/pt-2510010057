// Perpustakaan Mini (KERANGKA STUB): daftar buku, pinjam, kembalikan, cari judul.
// Rancangan top-down: main hanya menu dan pemanggilan fungsi.
// Semua fungsi di bawah main masih berupa stub (TODO) dan sudah bisa dikompilasi.
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BUKU = 10;

// Tingkat 1: sub-masalah yang dipanggil main
void tampilkanBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
// Tingkat 2: pembantu (bacaBulat juga dipakai main)
int bacaBulat(const string& label, int bawah, int atas);
string bacaTeks(const string& label);
void cetakBaris(const string judul[], const string pengarang[], const bool tersedia[], int i);
bool cocok(string teks, string kata);

int main() {
    string judul[MAKS_BUKU] = {"Laskar Pelangi", "Bumi Manusia", "Negeri 5 Menara",
                               "Filosofi Teras", "Atomic Habits", "Dunia Sophie"};
    string pengarang[MAKS_BUKU] = {"Andrea Hirata", "Pramoedya Ananta Toer", "Ahmad Fuadi",
                                   "Henry Manampiring", "James Clear", "Jostein Gaarder"};
    bool tersedia[MAKS_BUKU] = {true, true, true, true, true, true};
    int jumlah_buku = 6;

    int pilihan = 0;
    do {
        cout << "\n=== Perpustakaan Mini ===\n";
        cout << "1. Daftar buku\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Cari judul\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 2:
                pinjamBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 3:
                kembalikanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 4:
                cariJudul(judul, pengarang, tersedia, jumlah_buku);
                break;
            default:
                cout << "Perpustakaan ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// ---------------------------------------------------------------
// Tingkat 2: pembantu
// ---------------------------------------------------------------

// TODO: baca satu baris, ulangi sampai berupa bilangan bulat dalam [bawah, atas].
//       Jika masukan habis (EOF), kembalikan bawah agar tidak berputar tanpa akhir.
int bacaBulat(const string& label, int bawah, int atas) {
    (void)label; (void)atas;
    return bawah;  // stub
}

// TODO: baca satu baris teks yang tidak kosong. Jika EOF, kembalikan teks kosong.
string bacaTeks(const string& label) {
    (void)label;
    return "";  // stub
}

// TODO: cetak satu baris buku: nomor, judul, pengarang, status.
void cetakBaris(const string judul[], const string pengarang[], const bool tersedia[], int i) {
    (void)judul; (void)pengarang; (void)tersedia; (void)i;
}

// TODO: benar jika kata muncul di dalam teks, tanpa membedakan huruf besar/kecil.
bool cocok(string teks, string kata) {
    (void)teks; (void)kata;
    return false;  // stub
}

// ---------------------------------------------------------------
// Tingkat 1: sub-masalah
// ---------------------------------------------------------------

// TODO: cetak seluruh buku beserta status ketersediaannya.
void tampilkanBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    (void)judul; (void)pengarang; (void)tersedia; (void)jumlah;
}

// TODO: tampilkan daftar, pilih nomor buku (0 batal), tolak bila sedang dipinjam,
//       lalu tandai dipinjam.
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    (void)judul; (void)pengarang; (void)tersedia; (void)jumlah;
}

// TODO: tampilkan daftar, pilih nomor buku (0 batal), tolak bila memang belum dipinjam,
//       lalu tandai tersedia.
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    (void)judul; (void)pengarang; (void)tersedia; (void)jumlah;
}

// TODO: minta kata kunci, cetak semua buku yang judulnya memuat kata itu,
//       beri tahu bila tidak ada yang cocok.
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    (void)judul; (void)pengarang; (void)tersedia; (void)jumlah;
}