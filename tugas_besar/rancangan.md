# Rancangan Top-Down: Kasir Kedai Kopi

Nama / NPM: ... / ...
Tema: Kasir Kedai Kopi

## 1. Masalah dan pengguna

Penjual di kedai kopi kecil sering salah menghitung total dan tidak tahu sisa stok serta menu yang paling laku. Program ini dipakai kasir untuk mencatat menu, melayani pembeli dengan struk, dan melihat rekap penjualan. Program selesai jika empat menu utama berjalan, stok berkurang saat terjual, dan (Pertemuan 16) data tersimpan di berkas.

## 2. Data yang disimpan

Satu `struct Menu` per catatan, disimpan dalam larik `daftar[MAKS]` (MAKS = 100) dengan `jumlah` terpakai.

| Ruang struct | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama` | `string` | nama menu, unik | tidak |
| `harga` | `int` | harga per porsi (Rp) | tidak |
| `stok` | `int` | sisa porsi | ya |
| `terjual` | `int` | porsi terjual | ya |

Format satu baris di `menu.txt` (ruang berspasi paling akhir): `harga stok terjual nama`
Contoh: `12000 20 5 Kopi Susu Aren`

## 3. Bagan hierarki

```
main
 |- bacaBulat            (pembantu, dipakai menu dan fungsi input)
 |- tambahMenu
 |    |- cariMenu
 |    |- bacaBulat
 |    |- bacaTeks
 |- lihatMenu
 |- layaniPembeli
 |    |- bacaBulat
 |    |- lihatMenu
 |- rekapPenjualan
 |- muatDaftar           (Pertemuan 16)
 |- simpanDaftar         (Pertemuan 16)
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu berulang; tiap pilihan memanggil satu fungsi | - | `int` (0) | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah | nilai | `int` | 1 |
| `bacaTeks` | Membaca teks yang tidak kosong | nilai | `string` | 2 |
| `cariMenu` | Mencari nomor indeks menu berdasarkan nama, -1 bila tidak ada | `const` larik | `int` | 2 |
| `tambahMenu` | Menambah menu baru ke larik | larik, `jumlah` referensi | `void` | 2 |
| `lihatMenu` | Menampilkan semua menu beserta harga dan stok | `const` larik | `void` | 2 |
| `layaniPembeli` | Menjual satu menu, mengurangi stok, dan mencetak struk | larik (diubah) | `void` | 2 |
| `rekapPenjualan` | Menghitung pendapatan dan mencari menu terlaris | `const` larik | `void` | 2 |
| `muatDaftar` | Memuat data dari berkas | larik (diubah) | `int` | 3 |
| `simpanDaftar` | Menyimpan data ke berkas | `const` larik | `bool` | 3 |

## 5. Rencana tahap

1. Tahap 1 (Pertemuan 15, kerangka): `main` bermenu lengkap, semua fungsi stub.
2. Tahap 2 (Pertemuan 15, fitur inti): `tambahMenu`, `lihatMenu`, `layaniPembeli`, `rekapPenjualan` beserta fungsi pembantunya.
3. Tahap 3 (Pertemuan 16): `muatDaftar`, `simpanDaftar`, dan fitur tambahan: cari menu berdasarkan nama (ditambahkan ke bagan dan tabel saat dikerjakan).

## 6. Uji yang direncanakan

- Jalan normal: tambah Kopi Susu (12000, stok 10), jual 2 porsi: total Rp24000, stok jadi 8.
- Masukan salah tipe: ketik `abc` pada Harga: ditolak dan ditanya ulang.
- Batas: layani pembeli saat daftar kosong atau stok 0: muncul pesan, program tidak berhenti; data ke-101 ditolak karena larik penuh.
- Berkas (Pertemuan 16): tutup program lalu buka lagi, data masih ada.
