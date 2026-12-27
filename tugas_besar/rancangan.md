# Rancangan Top-Down: Buku Kos

Nama / NPM: (isi nama) / (isi NPM)
Tema: Pengelolaan Kos-kosan

## 1. Masalah dan pengguna

Penjaga kos sering mencatat pembayaran di buku tulis, sehingga sulit tahu siapa yang menunggak dan
berapa jumlahnya. Program ini dipakai penjaga kos untuk melihat kamar, mengisi penghuni, mencatat
pembayaran beberapa bulan sekaligus, dan menghitung tunggakan per bulan tertentu. Dianggap selesai
jika tagihan yang tampil cocok dengan hitungan tangan dan data tetap ada setelah program ditutup.

## 2. Data yang disimpan

Satu struct `Kamar` per kamar, disimpan dalam larik `daftar[MAKS]` (MAKS = 30) dengan `jumlah` terpakai.

| Ruang struct | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nomor` | `int` | nomor kamar 1 sampai 999, unik | tidak |
| `tarif` | `int` | rupiah per bulan | tidak (diisi saat kamar didaftarkan) |
| `lunasSampai` | `int` | kode bulan = tahun * 12 + bulan - 1; 0 jika kosong | ya |
| `penghuni` | `string` | nama penghuni; `-` jika kosong | ya |

Format satu baris berkas: `nomor tarif lunasSampai penghuni`
Berkas baru dipakai pada Pertemuan 16.
Contoh: `101 650000 24321 Rahmat Hidayat` (24321 berarti lunas sampai 10/2026).

Aturan tagihan: sewa dibayar di awal bulan, jadi bulan yang diperiksa ikut dihitung.
Tunggakan = bulan diperiksa - `lunasSampai` (minimal 0).

## 3. Bagan hierarki

```
main
 |- muatDaftar            (tahap 3)
 |    |- cariKamar
 |- bacaBulat
 |- tampilkanKamar
 |    |- tulisBulan
 |- isiKamar
 |    |- bacaBulat
 |    |- cariKamar
 |    |- bacaNama
 |    |- bacaBulan
 |         |- bacaBulat
 |- catatPembayaran
 |    |- bacaBulat
 |    |- cariKamar
 |    |- tulisBulan
 |- daftarMenunggak
 |    |- bacaBulan
 |    |    |- bacaBulat
 |    |- hitungTunggakan
 |- kosongkanKamar        (tahap 3, fitur tambahan)
 |    |- bacaBulat
 |    |- cariKamar
 |    |- bacaBulan
 |    |    |- bacaBulat
 |    |- hitungTunggakan
 |- simpanDaftar          (tahap 3)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menjalankan menu berulang sampai pilihan 0. | - | `int` | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah. | label, bawah, atas | `int` | 1 |
| `bacaNama` | Membaca nama yang tidak kosong. | label | `string` | 2 |
| `bacaBulan` | Membaca bulan dan tahun menjadi kode bulan. | label | `int` | 2 |
| `tulisBulan` | Mengubah kode bulan menjadi teks bulan/tahun. | kode | `string` | 2 |
| `hitungTunggakan` | Menghitung banyak bulan yang belum dibayar. | `const Kamar&`, bulanCek | `int` | 2 |
| `cariKamar` | Mencari indeks kamar berdasarkan nomor. | `const Kamar[]`, jumlah, nomor | `int` | 2 |
| `tampilkanKamar` | Menampilkan semua kamar. | `const Kamar[]`, jumlah | `void` | 2 |
| `isiKamar` | Mengisi kamar kosong atau mendaftarkan kamar baru. | `Kamar[]`, `int& jumlah` | `void` | 2 |
| `catatPembayaran` | Memajukan bulan lunas dan mencetak kwitansi. | `Kamar[]`, jumlah | `void` | 2 |
| `daftarMenunggak` | Menampilkan penunggak beserta total tagihan. | `const Kamar[]`, jumlah | `void` | 2 |
| `kosongkanKamar` | Menampilkan sisa tagihan lalu mengosongkan kamar. | `Kamar[]`, jumlah | `void` | 3 |
| `muatDaftar` | Memuat berkas dan melewati baris yang tidak sah. | `Kamar[]`, nama berkas, `int& dilewati` | `int` | 3 |
| `simpanDaftar` | Menulis semua kamar ke berkas. | `const Kamar[]`, jumlah, nama berkas | `bool` | 3 |

## 5. Rencana tahap

1. Tahap 1 (Pertemuan 15): `main`, `bacaBulat`, semua fungsi lain stub.
2. Tahap 2 (Pertemuan 15): tampilkan, isi, bayar, menunggak beserta pembantunya.
3. Tahap 3 (Pertemuan 16): `muatDaftar`, `simpanDaftar`, dan `kosongkanKamar`.

## 6. Uji yang direncanakan

- Jalan normal: isi kamar 101 (mulai 8/2026), bayar 3 bulan, periksa 12/2026: tunggakan 2 bulan.
- Masukan salah tipe: `abc`, `3abc`, `2.5` pada pilihan menu ditolak.
- Batas: daftar kosong; daftar penuh (MAKS diubah menjadi 3).
- Berkas: pilih 0, buka lagi, data kamar masih ada.
