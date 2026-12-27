# Catatan Singkat Tugas Besar: Buku Kos

Nama / NPM: (isi) / (isi)
Tema: Pengelolaan Kos-kosan
Berkas: `kos.cpp`, `kos.txt`
Tautan GitHub (folder tugas_besar): (isi)
Tautan video demo (YouTube, tidak publik): (isi)
Nomor kartu tantangan: (isi)

## 1. Apa yang dikerjakan program

Membantu penjaga kos mencatat penghuni dan pembayaran. Fiturnya: daftar kamar, isi kamar, catat
pembayaran dengan kwitansi, daftar menunggak, dan kosongkan kamar.

## 2. Cara kerja singkat

- Data: struct `Kamar` (nomor, tarif, lunasSampai, penghuni) di `daftar[MAKS]`, jumlah terpakai `jumlah`.
- Alur: memuat `kos.txt`, menu berulang sampai 0, lalu menyimpan.
- Bulan disimpan sebagai satu angka supaya tunggakan cukup dihitung dengan pengurangan.
- Fungsi inti (Pertemuan 15): tampilkanKamar, isiKamar, catatPembayaran, daftarMenunggak.
- Fitur tambahan (Pertemuan 16): kosongkanKamar.

## 3. Yang berubah dari Pertemuan 15 ke Pertemuan 16

Menambah muatDaftar, simpanDaftar, dan kosongkanKamar. Rancangan tidak diganti.

## 4. Uji yang dilakukan dan hasilnya

| Uji | Masukan | Hasil yang diharapkan | Hasil sebenarnya |
|---|---|---|---|
| Jalan normal | periksa 12/2026 pada data contoh | kamar 101 dan 103, total Rp2900000 | sesuai |
| Salah tipe | `abc`, `3abc`, `2.5` pada menu | ditolak, ditanya ulang | sesuai |
| Batas | MAKS = 3, tambah kamar baru | ditolak karena penuh | sesuai, muncul peringatan baris tidak dimuat |
| Batas | berkas belum ada | daftar kosong, tidak error | sesuai |
| Berkas | simpan lalu buka lagi | data masih ada | sesuai |

## 5. Yang belum selesai atau masih salah

- Tarif kamar yang sudah terdaftar belum bisa diubah.
- Riwayat pembayaran dan tunggakan penghuni yang sudah pindah tidak disimpan.
- Bulan sekarang diketik manual, tidak diambil dari jam komputer.

## 6. Deklarasi penggunaan AI

Saya menggunakan AI (Claude) untuk membuat rancangan, kode, data contoh, pengujian awal, dan draf
catatan ini. Prompt: meminta tugas besar dikerjakan sesuai modul dengan tema acak dan kode tidak
generik. Yang sudah saya periksa dan pahami sendiri: (isi dengan jujur).
