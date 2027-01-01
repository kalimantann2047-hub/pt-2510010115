# Catatan Singkat Tugas Besar: Kasir Kedai Kopi

Nama / NPM: Daffie Najwa Ramadani / 2510010115
Tema: Kasir Kedai Kopi
Berkas: `kasir_kopi.cpp`, `menu.txt` (belum dibuat, Pertemuan 16)
Tautan GitHub (folder tugas_besar): https://github.com/kalimantann2047-hub/pt-2510010115/tugas_besar
Tautan video demo (YouTube, tidak publik): ...
Nomor kartu tantangan: 4

## 1. Apa yang dikerjakan program

Penjual di kedai kopi kecil sering salah menghitung total dan tidak tahu sisa stok serta menu yang paling laku. Program ini dipakai kasir untuk mencatat menu, melayani pembeli dengan struk, dan melihat rekap penjualan. Menu yang sudah ada: tambah menu, lihat menu, layani pembeli, rekap penjualan.

## 2. Cara kerja singkat

- Data: `struct Menu` dengan ruang `nama`, `harga`, `stok`, `terjual`, disimpan di `daftar[MAKS]`, jumlah terpakai `jumlah`.
- Alur: menu berulang sampai pilihan 0. Saat ini data hilang setelah program ditutup karena `muatDaftar` dan `simpanDaftar` masih stub.
- Fungsi inti (Pertemuan 15): `tambahMenu`, `lihatMenu`, `layaniPembeli`, `rekapPenjualan`.
- Fitur tambahan (Pertemuan 16): cari menu berdasarkan nama (belum dikerjakan).

## 3. Yang berubah dari Pertemuan 15 ke Pertemuan 16

Belum ada perubahan.

## 4. Uji yang dilakukan dan hasilnya

| Uji | Masukan | Hasil yang diharapkan | Hasil sebenarnya |
|---|---|---|---|
| Jalan normal | tambah Kopi Susu (12000, stok 10), jual 2, rekap | total Rp24000 | sesuai |
| Salah tipe | `abc` pada Harga | ditolak, ditanya ulang | sesuai |
| Batas | layani saat daftar kosong | muncul pesan | sesuai |
| Berkas | tutup lalu buka lagi | data masih ada | belum bisa diuji (masih stub) |

## 5. Yang belum selesai atau masih salah

Penyimpanan berkas, fitur tambahan, berkas data berisi minimal 5 catatan, dan video demo.

## 6. Deklarasi penggunaan AI

Saya menggunakan Claude untuk membantu menyusun rancangan top-down, menulis kode program, melakukan uji, dan menyusun draf catatan ini. Saya bertanggung jawab atas kode akhir dan akan memeriksa, menguji, serta memahami bagian yang dikumpulkan.
