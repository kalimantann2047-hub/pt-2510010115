# Rancangan Top-Down: Stok Toko Kelontong

Rancangan ini ditulis SEBELUM `stok_toko.cpp` dibuat; kode hanya mengikuti apa yang sudah
diputuskan di sini (Format Rancangan Top-Down, enam bagian).

## 1. Masalah dan pengguna

Pemilik toko kelontong ingin tahu sisa barang di rak tanpa menghitung manual. Ia perlu melihat
daftar barang dengan stok, harga, dan nilai persediaan; mencatat barang yang baru datang dan barang
yang keluar (terjual); serta melihat barang mana yang hampir habis supaya bisa segera dibeli ulang.
Pengguna: satu pemilik toko, di satu komputer, lewat terminal. Selesai berarti: stok tidak pernah
negatif, jumlah yang dicatat selalu masuk akal, dan masukan salah tidak merusak program.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu barang)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama[KAPASITAS]` | `string` | nama barang | tidak |
| `stok[KAPASITAS]` | `int` | sisa jumlah di toko | ya, bertambah saat masuk dan berkurang saat keluar |
| `harga[KAPASITAS]` | `int` | harga satuan (rupiah) | tidak |
| `n` | `int` | banyaknya barang terpakai (6 dari `KAPASITAS` = 15) | tidak |

Konstanta: `KAPASITAS = 15`, `BATAS_MENIPIS = 5` (stok sampai 5 dianggap hampir habis),
`MAKS_SEKALI = 1000` (jumlah barang masuk maksimum sekali catat). Tanpa variabel global.
Nomor barang di layar = indeks + 1.

## 3. Bagan hierarki

```
main
 |- bacaAngka               (tingkat 2, juga dipakai tiap fungsi tingkat 1 yang membaca nomor/jumlah)
 |- lihatStok               (tingkat 1)
 |    |- cetakBaris         (tingkat 2)
 |    |    |- apakahMenipis (tingkat 2, dipakai cetakBaris dan daftarMenipis)
 |    |- hitungNilai        (tingkat 2)
 |- barangMasuk             (tingkat 1)
 |    |- lihatStok
 |    |- bacaAngka
 |- barangKeluar            (tingkat 1)
 |    |- lihatStok
 |    |- bacaAngka
 |- daftarMenipis           (tingkat 1)
      |- apakahMenipis
      |- cetakBaris
```

`apakahMenipis` dipanggil `cetakBaris` dan `daftarMenipis`; ia pembantu paling dasar dan tidak
memanggil fungsi lain.

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: lihat, masuk, keluar, hampir habis, keluar program | - | 0 | 1 |
| `bacaAngka(prompt, terkecil, terbesar)` | Membaca bilangan bulat dalam rentang sampai sah | teks prompt, batas bawah, batas atas | `int` yang sah | 2 |
| `apakahMenipis(stok)` | Menentukan apakah stok sudah sampai batas hampir habis | satu `int` | `bool` | 2 |
| `cetakBaris(nomor, nama, stok, harga)` | Mencetak satu barang beserta statusnya | nilai satu barang | `void` | 2 |
| `hitungNilai(stok, harga, n)` | Menjumlahkan stok x harga seluruh barang | `stok`, `harga` `const` | `long long` | 2 |
| `lihatStok(nama, stok, harga, n)` | Mencetak seluruh barang bernomor dan nilai persediaan | semua `const` | `void` | 2 |
| `barangMasuk(nama, stok, harga, n)` | Memilih satu barang lalu menambah stoknya | `stok` diubah (tanpa `const`); `nama`, `harga` `const` | `void` | 3 |
| `barangKeluar(nama, stok, harga, n)` | Memilih satu barang lalu mengurangi stoknya | `stok` diubah (tanpa `const`); `nama`, `harga` `const` | `void` | 3 |
| `daftarMenipis(nama, stok, harga, n)` | Mencetak hanya barang yang stoknya menipis atau habis | semua `const` | `void` | 4 |

Pemeriksaan B.5: tiap tugas satu kalimat tanpa "dan" sebagai dua pekerjaan; semua nama kata kerja
atau pertanyaan (`apakahMenipis`); `main` hanya menu dan pemanggilan; data lewat parameter.

## 5. Rencana tahap

1. **Tahap 1 (kerangka):** konstanta, semua prototipe sesuai tabel, `main` lengkap, sembilan fungsi
   berupa stub. Dibangun dan dijalankan; titik awal 25 warning *unused parameter*.
2. **Tahap 2:** `bacaAngka`, `apakahMenipis`, `cetakBaris`, `hitungNilai`, lalu `lihatStok`.
   Menu 1 sudah benar dan masukan salah sudah ditolak.
3. **Tahap 3:** `barangMasuk` lalu `barangKeluar`. Menu 2 dan 3 bekerja.
4. **Tahap 4:** `daftarMenipis`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

Satu fungsi sekali jalan: bangun, jalankan, coba menunya, baru lanjut.

## 6. Uji yang direncanakan

1. **Barang masuk:** terima 10 Telur (stok awal 3): stok menjadi 13, status berubah dari
   MENIPIS ke cukup, nilai persediaan naik dari Rp1.582.000 menjadi Rp1.862.000.
2. **Barang keluar:** keluarkan 5 Minyak Goreng saat stok 4: ditolak; keluarkan 4: stok 0 dengan
   status HABIS; pilih Minyak Goreng lagi: pesan "kosong", tidak ada stok negatif.
3. **Masukan salah:** ketik `abc`, `-3`, dan `99` pada nomor barang: ditolak dan diminta ulang,
   tidak ada perulangan tanpa akhir; ketik `0` membatalkan.
4. **Hampir habis:** awalnya tampil Minyak Goreng dan Telur; setelah uji 1 dan 2 hanya Minyak
   Goreng (status HABIS) yang tampil.

Keempat uji dijalankan sekaligus dengan `./stok_toko < contoh_masukan.txt`.
