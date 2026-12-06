# Rancangan Top-Down: Perpustakaan Mini

Rancangan ini ditulis sebelum `perpustakaan.cpp` dibuat; kode mengikuti apa yang diputuskan di sini.

## 1. Masalah dan pengguna

Petugas perpustakaan kecil mencatat buku apa yang sedang dipinjam. Petugas bisa melihat daftar buku
beserta statusnya, mencatat peminjaman, mencatat pengembalian, dan mencari buku berdasarkan kata di
judulnya. Pengguna: satu petugas, di satu komputer, lewat terminal. Selesai berarti: status buku
selalu benar setelah dipinjam atau dikembalikan, dan masukan salah tidak merusak program.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu buku)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `judul[MAKS_BUKU]` | `string` | judul buku | tidak |
| `pengarang[MAKS_BUKU]` | `string` | nama pengarang | tidak |
| `tersedia[MAKS_BUKU]` | `bool` | `true` bila ada di rak, `false` bila dipinjam | ya, berubah saat pinjam dan kembali |
| `jumlah_buku` | `int` | banyaknya buku terpakai (6 dari daya tampung `MAKS_BUKU` = 10) | tidak |

## 3. Bagan hierarki

```
main
 |- bacaBulat              (tingkat 2, juga dipakai pinjamBuku dan kembalikanBuku)
 |- tampilkanBuku          (tingkat 1)
 |    |- cetakBaris        (tingkat 2)
 |- pinjamBuku             (tingkat 1)
 |    |- tampilkanBuku
 |    |- bacaBulat
 |- kembalikanBuku         (tingkat 1)
 |    |- tampilkanBuku
 |    |- bacaBulat
 |- cariJudul              (tingkat 1)
      |- bacaTeks          (tingkat 2)
      |- cocok             (tingkat 2)
      |- cetakBaris
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: daftar, pinjam, kembalikan, cari, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `bacaTeks(label)` | Membaca satu baris teks sampai tidak kosong | label | `string` | 2 |
| `cetakBaris(judul, pengarang, tersedia, i)` | Mencetak satu buku bernomor beserta statusnya | tiga larik `const`, indeks | `void` | 2 |
| `cocok(teks, kata)` | Menentukan apakah kata ada di dalam teks tanpa membedakan huruf besar kecil | dua `string` | `bool` | 2 |
| `tampilkanBuku(judul, pengarang, tersedia, jumlah)` | Mencetak seluruh buku beserta statusnya | tiga larik `const`, jumlah | `void` | 2 |
| `cariJudul(judul, pengarang, tersedia, jumlah)` | Mencetak buku yang judulnya memuat kata kunci | tiga larik `const`, jumlah | `void` | 3 |
| `pinjamBuku(judul, pengarang, tersedia, jumlah)` | Mencatat satu peminjaman bila bukunya tersedia | `tersedia` diubah (tanpa `const`), dua lainnya `const` | `void` | 3 |
| `kembalikanBuku(judul, pengarang, tersedia, jumlah)` | Mencatat satu pengembalian bila bukunya sedang dipinjam | `tersedia` diubah (tanpa `const`), dua lainnya `const` | `void` | 3 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): konstanta, semua prototipe, `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `bacaTeks`, `cetakBaris`, `cocok`, `tampilkanBuku`. Menu 1 sudah benar dan masukan salah sudah ditolak.
3. Tahap 3: `pinjamBuku`, `kembalikanBuku`, `cariJudul`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

1. Pinjam buku nomor 1: berhasil dan status menjadi dipinjam; pinjam nomor 1 lagi: ditolak "sedang dipinjam".
2. Kembalikan buku nomor 1: berhasil dan status kembali tersedia; kembalikan lagi: ditolak "tidak sedang dipinjam".
3. Ketik `abc` atau `9` pada menu dan pada nomor buku: ditolak dengan pesan rentang, tidak ada perulangan tanpa akhir.
4. Cari `LASKAR` (huruf besar): menemukan "Laskar Pelangi"; cari `xyz`: pesan tidak ada judul yang cocok.
