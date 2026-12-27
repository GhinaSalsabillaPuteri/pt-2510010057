// kos.cpp: pengelolaan kamar dan pembayaran kos.
// Bulan disimpan sebagai satu angka (tahun * 12 + bulan - 1), sehingga
// lama tunggakan cukup dihitung dengan pengurangan.
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 30;                    // jumlah kamar paling banyak
const string BERKAS = "kos.txt";
const int TARIF_MIN = 100000;
const int TARIF_MAKS = 10000000;
const int TAHUN_MIN = 2020;
const int TAHUN_MAKS = 2035;
const int BATAS_LUNAS = 2040 * 12 + 11; // bayar di muka paling jauh Desember 2040

struct Kamar {
    int nomor;
    int tarif;          // rupiah per bulan
    int lunasSampai;    // kode bulan terakhir yang dibayar, 0 jika kosong
    string penghuni;    // "-" berarti kamar kosong
};

int bacaBulat(string label, int bawah, int atas);
string bacaNama(string label);
int bacaBulan(string label);
string tulisBulan(int kode);
int hitungTunggakan(const Kamar& k, int bulanCek);
int cariKamar(const Kamar daftar[], int jumlah, int nomor);
void tampilkanKamar(const Kamar daftar[], int jumlah);
void isiKamar(Kamar daftar[], int& jumlah);
void catatPembayaran(Kamar daftar[], int jumlah);
void daftarMenunggak(const Kamar daftar[], int jumlah);
void kosongkanKamar(Kamar daftar[], int jumlah);
int muatDaftar(Kamar daftar[], string nama_berkas, int& dilewati);
bool simpanDaftar(const Kamar daftar[], int jumlah, string nama_berkas);

int main() {
    Kamar daftar[MAKS];
    int dilewati = 0;
    int jumlah = muatDaftar(daftar, BERKAS, dilewati);
    cout << "=== Buku Kos ===\n" << "Kamar dimuat: " << jumlah << "\n";
    if (dilewati > 0) {
        cout << "PERINGATAN: " << dilewati << " baris di " << BERKAS
             << " tidak dimuat (rusak, ganda, atau melebihi MAKS).\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. Daftar kamar\n2. Isi kamar\n3. Catat pembayaran\n"
             << "4. Daftar menunggak\n5. Kosongkan kamar\n0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1: tampilkanKamar(daftar, jumlah); break;
            case 2: isiKamar(daftar, jumlah); break;
            case 3: catatPembayaran(daftar, jumlah); break;
            case 4: daftarMenunggak(daftar, jumlah); break;
            case 5: kosongkanKamar(daftar, jumlah); break;
            default:
                if (dilewati > 0 && bacaBulat("Menyimpan akan membuang baris yang tidak dimuat. "
                                              "Tetap simpan? 1 ya, 0 tidak", 0, 1) == 0) {
                    cout << "Keluar tanpa menyimpan.\n";
                } else if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan ke " << BERKAS << ".\n";
                } else {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

// Membaca bilangan bulat dalam rentang. "abc", "3abc", dan "2.5" ditolak.
int bacaBulat(string label, int bawah, int atas) {
    while (true) {
        int nilai = 0;
        string sisa;
        cout << label << " (" << bawah << " sampai " << atas << "): ";
        cin >> nilai;
        bool gagal = cin.fail();
        if (cin.eof()) {
            cout << "\nMasukan berakhir. Program ditutup tanpa menyimpan.\n";
            exit(1);
        }
        cin.clear();
        getline(cin, sisa);             // ambil sisa baris
        bool bersih = sisa.find_first_not_of(" \t\r") == string::npos;
        if (!gagal && bersih && nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Masukan tidak sah, coba lagi.\n";
    }
}

// Nama tidak boleh kosong, tidak boleh "-" (tanda kamar kosong).
string bacaNama(string label) {
    string nama;
    while (true) {
        cout << label << ": ";
        if (!getline(cin, nama)) {
            cout << "\nMasukan berakhir. Program ditutup tanpa menyimpan.\n";
            exit(1);
        }
        size_t awal = nama.find_first_not_of(" \t\r");
        if (awal != string::npos) {
            size_t akhir = nama.find_last_not_of(" \t\r");
            nama = nama.substr(awal, akhir - awal + 1);
            if (nama != "-") {
                return nama;
            }
        }
        cout << "Nama tidak boleh kosong atau \"-\".\n";
    }
}

int bacaBulan(string label) {
    cout << label << "\n";
    int bulan = bacaBulat("  Bulan", 1, 12);
    int tahun = bacaBulat("  Tahun", TAHUN_MIN, TAHUN_MAKS);
    return tahun * 12 + bulan - 1;
}

string tulisBulan(int kode) {
    return to_string(kode % 12 + 1) + "/" + to_string(kode / 12);
}

// Banyak bulan yang belum dibayar sampai dengan bulanCek.
int hitungTunggakan(const Kamar& k, int bulanCek) {
    if (k.penghuni == "-" || bulanCek <= k.lunasSampai) {
        return 0;
    }
    return bulanCek - k.lunasSampai;
}

// Mengembalikan indeks kamar, atau -1 jika nomor belum terdaftar.
int cariKamar(const Kamar daftar[], int jumlah, int nomor) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nomor == nomor) {
            return i;
        }
    }
    return -1;
}

void tampilkanKamar(const Kamar daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada kamar.\n";
        return;
    }
    int terisi = 0;
    cout << left << setw(7) << "Kamar" << setw(11) << "Tarif"
         << setw(15) << "Lunas sampai" << "Penghuni\n";
    for (int i = 0; i < jumlah; i++) {
        const Kamar& k = daftar[i];
        bool kosong = k.penghuni == "-";
        cout << setw(7) << k.nomor << setw(11) << k.tarif
             << setw(15) << (kosong ? "-" : tulisBulan(k.lunasSampai))
             << (kosong ? "(kosong)" : k.penghuni) << "\n";
        if (!kosong) {
            terisi++;
        }
    }
    cout << right << "Terisi " << terisi << " dari " << jumlah << " kamar.\n";
}

// Mengisi kamar kosong, atau mendaftarkan nomor kamar baru.
void isiKamar(Kamar daftar[], int& jumlah) {
    int nomor = bacaBulat("Nomor kamar", 1, 999);
    int p = cariKamar(daftar, jumlah, nomor);
    if (p != -1 && daftar[p].penghuni != "-") {
        cout << "Kamar " << nomor << " sudah ditempati " << daftar[p].penghuni << ".\n";
        return;
    }
    if (p == -1) {
        if (jumlah >= MAKS) {
            cout << "Daftar penuh (" << MAKS << " kamar). Kamar baru ditolak.\n";
            return;
        }
        p = jumlah;
        daftar[p].nomor = nomor;
        daftar[p].tarif = bacaBulat("Tarif per bulan", TARIF_MIN, TARIF_MAKS);
        jumlah++;
    }
    daftar[p].penghuni = bacaNama("Nama penghuni");
    // Belum membayar apa pun: lunas sampai sebulan sebelum masuk.
    daftar[p].lunasSampai = bacaBulan("Mulai menempati") - 1;
    cout << "Kamar " << nomor << " diisi " << daftar[p].penghuni << ".\n";
}

void catatPembayaran(Kamar daftar[], int jumlah) {
    int p = cariKamar(daftar, jumlah, bacaBulat("Nomor kamar", 1, 999));
    if (p == -1 || daftar[p].penghuni == "-") {
        cout << "Kamar tidak ditemukan atau sedang kosong.\n";
        return;
    }
    int lama = bacaBulat("Bayar untuk berapa bulan", 1, 12);
    if (daftar[p].lunasSampai + lama > BATAS_LUNAS) {
        cout << "Melewati batas pembayaran di muka.\n";
        return;
    }
    int mulai = daftar[p].lunasSampai + 1;
    daftar[p].lunasSampai += lama;
    cout << "--- Kwitansi ---\n"
         << "Kamar " << daftar[p].nomor << " a.n. " << daftar[p].penghuni << "\n"
         << "Untuk  " << tulisBulan(mulai) << " s.d. " << tulisBulan(daftar[p].lunasSampai) << "\n"
         << "Total  Rp" << static_cast<long long>(lama) * daftar[p].tarif << "\n";
}

void daftarMenunggak(const Kamar daftar[], int jumlah) {
    int bulanIni = bacaBulan("Periksa tunggakan per bulan");
    long long total = 0;
    int banyak = 0;
    for (int i = 0; i < jumlah; i++) {
        int telat = hitungTunggakan(daftar[i], bulanIni);
        if (telat > 0) {
            long long tagihan = static_cast<long long>(telat) * daftar[i].tarif;
            cout << "Kamar " << daftar[i].nomor << ", " << daftar[i].penghuni << ": "
                 << telat << " bulan, Rp" << tagihan << "\n";
            total += tagihan;
            banyak++;
        }
    }
    if (banyak == 0) {
        cout << "Tidak ada tunggakan.\n";
    } else {
        cout << banyak << " kamar menunggak, total Rp" << total << "\n";
    }
}

// Fitur tambahan: penghuni pindah, sisa tagihan ditampilkan dulu.
void kosongkanKamar(Kamar daftar[], int jumlah) {
    int p = cariKamar(daftar, jumlah, bacaBulat("Nomor kamar", 1, 999));
    if (p == -1 || daftar[p].penghuni == "-") {
        cout << "Kamar tidak ditemukan atau sudah kosong.\n";
        return;
    }
    int telat = hitungTunggakan(daftar[p], bacaBulan("Bulan keluar"));
    if (telat > 0) {
        cout << daftar[p].penghuni << " masih menunggak " << telat << " bulan, Rp"
             << static_cast<long long>(telat) * daftar[p].tarif << "\n";
    }
    if (bacaBulat("Kosongkan kamar? 1 ya, 0 batal", 0, 1) == 0) {
        cout << "Dibatalkan.\n";
        return;
    }
    daftar[p].penghuni = "-";
    daftar[p].lunasSampai = 0;
    cout << "Kamar " << daftar[p].nomor << " sekarang kosong.\n";
}

// Satu baris: nomor tarif lunasSampai nama. Berkas belum ada bukan error.
int muatDaftar(Kamar daftar[], string nama_berkas, int& dilewati) {
    ifstream masuk(nama_berkas);
    if (!masuk.is_open()) {
        return 0;
    }
    int jumlah = 0;
    string baris;
    while (getline(masuk, baris)) {
        if (!baris.empty() && baris.back() == '\r') {
            baris.pop_back();
        }
        if (baris.empty()) {
            continue;
        }
        istringstream pecah(baris);
        Kamar k;
        bool sah = static_cast<bool>(pecah >> k.nomor >> k.tarif >> k.lunasSampai);
        sah = sah && static_cast<bool>(getline(pecah >> ws, k.penghuni));
        sah = sah && k.nomor >= 1 && k.nomor <= 999
                  && k.tarif >= TARIF_MIN && k.tarif <= TARIF_MAKS;
        if (sah && k.penghuni == "-") {
            sah = k.lunasSampai == 0;
        } else if (sah) {
            sah = k.lunasSampai >= TAHUN_MIN * 12 - 1 && k.lunasSampai <= BATAS_LUNAS;
        }
        if (sah && jumlah < MAKS && cariKamar(daftar, jumlah, k.nomor) == -1) {
            daftar[jumlah] = k;
            jumlah++;
        } else {
            dilewati++;
        }
    }
    return jumlah;
}

bool simpanDaftar(const Kamar daftar[], int jumlah, string nama_berkas) {
    ofstream keluar(nama_berkas);
    if (!keluar.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        keluar << daftar[i].nomor << ' ' << daftar[i].tarif << ' '
               << daftar[i].lunasSampai << ' ' << daftar[i].penghuni << '\n';
    }
    keluar.close();
    return !keluar.fail();
}
