// Perpustakaan Mini: daftar buku, pinjam, kembalikan, cari judul.
// Dirancang top-down (lihat rancangan.md): main hanya menu dan pemanggilan fungsi.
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

// Membaca satu baris, mengulang sampai berupa bilangan bulat dalam [bawah, atas].
// Jika masukan habis (EOF), mengembalikan bawah supaya tidak berputar tanpa akhir.
int bacaBulat(const string& label, int bawah, int atas) {
    while (true) {
        cout << label << ": ";
        string baris;
        if (!getline(cin, baris)) {
            return bawah;
        }
        try {
            size_t terbaca = 0;
            int nilai = stoi(baris, &terbaca);
            if (terbaca == baris.size() && nilai >= bawah && nilai <= atas) {
                return nilai;
            }
        } catch (...) {
            // bukan angka atau terlalu besar: jatuh ke pesan di bawah
        }
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". ";
    }
}

// Membaca satu baris teks yang tidak kosong. Jika EOF, mengembalikan teks kosong.
string bacaTeks(const string& label) {
    while (true) {
        cout << label << ": ";
        string baris;
        if (!getline(cin, baris)) {
            return "";
        }
        if (!baris.empty()) {
            return baris;
        }
        cout << "Tidak boleh kosong. ";
    }
}

// Mencetak satu baris buku: nomor, judul, pengarang, status.
void cetakBaris(const string judul[], const string pengarang[], const bool tersedia[], int i) {
    cout << (i + 1) << ". " << judul[i] << " - " << pengarang[i] << " ["
         << (tersedia[i] ? "tersedia" : "dipinjam") << "]\n";
}

// Benar jika kata muncul di dalam teks, tanpa membedakan huruf besar dan kecil.
bool cocok(string teks, string kata) {
    for (char& c : teks) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    for (char& c : kata) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return teks.find(kata) != string::npos;
}

// Mencetak seluruh buku beserta status ketersediaannya.
void tampilkanBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    cout << "\n--- Daftar Buku ---\n";
    for (int i = 0; i < jumlah; i++) {
        cetakBaris(judul, pengarang, tersedia, i);
    }
}

// Satu peminjaman: pilih nomor buku, tolak bila sedang dipinjam, lalu tandai dipinjam.
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    tampilkanBuku(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBulat("Nomor buku yang dipinjam (0 batal)", 0, jumlah);
    if (nomor == 0) {
        cout << "Peminjaman dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    if (!tersedia[i]) {
        cout << "Maaf, \"" << judul[i] << "\" sedang dipinjam.\n";
    } else {
        tersedia[i] = false;
        cout << "Berhasil meminjam \"" << judul[i] << "\".\n";
    }
}

// Satu pengembalian: pilih nomor buku, tolak bila memang belum dipinjam, lalu tandai tersedia.
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    tampilkanBuku(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBulat("Nomor buku yang dikembalikan (0 batal)", 0, jumlah);
    if (nomor == 0) {
        cout << "Pengembalian dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    if (tersedia[i]) {
        cout << "\"" << judul[i] << "\" tidak sedang dipinjam.\n";
    } else {
        tersedia[i] = true;
        cout << "Terima kasih, \"" << judul[i] << "\" sudah dikembalikan.\n";
    }
}

// Mencetak semua buku yang judulnya memuat kata yang dicari; memberi tahu bila tidak ada.
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    string kata = bacaTeks("Kata kunci judul");
    int ketemu = 0;
    cout << "\n--- Hasil Pencarian ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (cocok(judul[i], kata)) {
            cetakBaris(judul, pengarang, tersedia, i);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << "Tidak ada judul yang memuat \"" << kata << "\".\n";
    }
}
