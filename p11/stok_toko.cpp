// Stok Toko Kelontong (versi 2), Pertemuan 11: Perancangan Top-Down.
// Rancangan lengkap ada di rancangan.md. main hanya menu dan pemanggilan fungsi;
// detail ada di fungsi tingkat 1 dan pembantu tingkat 2 sesuai bagan hierarki.
#include <iomanip>
#include <iostream>
#include <string>

constexpr int KAPASITAS = 15;        // daya tampung larik
constexpr int BATAS_MENIPIS = 5;     // stok sampai batas ini dianggap hampir habis
constexpr int MAKS_SEKALI = 1000;    // jumlah maksimum sekali transaksi

// Tingkat 1: sub-masalah yang dipanggil main
void lihatStok(const std::string nama[], const int stok[], const int harga[], int n);
void barangMasuk(const std::string nama[], int stok[], const int harga[], int n);
void barangKeluar(const std::string nama[], int stok[], const int harga[], int n);
void daftarMenipis(const std::string nama[], const int stok[], const int harga[], int n);
// Tingkat 2: pembantu (bacaAngka juga dipakai main)
int bacaAngka(const std::string &prompt, int terkecil, int terbesar);
void cetakBaris(int nomor, const std::string &nama, int stok, int harga);
long long hitungNilai(const int stok[], const int harga[], int n);
bool apakahMenipis(int stok);

int main() {
    std::string nama[KAPASITAS] = {"Beras 5 kg", "Minyak Goreng 1 L", "Gula Pasir 1 kg",
                                   "Telur 1 kg", "Mi Instan", "Kopi Sachet"};
    int stok[KAPASITAS] = {12, 4, 20, 3, 60, 40};
    int harga[KAPASITAS] = {68000, 18000, 17000, 28000, 3500, 1500};
    int n = 6;

    while (true) {
        std::cout << "\n##### Stok Toko Kelontong #####\n"
                  << "1) Lihat stok\n"
                  << "2) Barang masuk\n"
                  << "3) Barang keluar\n"
                  << "4) Barang hampir habis\n"
                  << "0) Keluar\n";
        int pilih = bacaAngka("Pilih menu", 0, 4);

        if (pilih == 0) {
            std::cout << "Sampai jumpa.\n";
            break;
        } else if (pilih == 1) {
            lihatStok(nama, stok, harga, n);
        } else if (pilih == 2) {
            barangMasuk(nama, stok, harga, n);
        } else if (pilih == 3) {
            barangKeluar(nama, stok, harga, n);
        } else {
            daftarMenipis(nama, stok, harga, n);
        }
    }
    return 0;
}

// Mencetak seluruh barang bernomor beserta stok, harga, status, dan nilai persediaan.
void lihatStok(const std::string nama[], const int stok[], const int harga[], int n) {
    std::cout << "\n" << std::left << std::setw(4) << "No" << std::setw(20) << "Barang"
              << std::right << std::setw(6) << "Stok" << std::setw(9) << "Harga" << "  Status\n";
    for (int i = 0; i < n; ++i) {
        cetakBaris(i + 1, nama[i], stok[i], harga[i]);
    }
    std::cout << "Nilai persediaan: Rp" << hitungNilai(stok, harga, n) << "\n";
}

// Memilih satu barang lalu menambah stoknya sebesar jumlah yang diterima.
void barangMasuk(const std::string nama[], int stok[], const int harga[], int n) {
    lihatStok(nama, stok, harga, n);
    int nomor = bacaAngka("Nomor barang masuk (0 batal)", 0, n);
    if (nomor == 0) {
        std::cout << "Dibatalkan.\n";
        return;
    }
    int idx = nomor - 1;  // nomor 1..n, indeks 0..n-1
    int jumlah = bacaAngka("Jumlah diterima", 1, MAKS_SEKALI);
    stok[idx] += jumlah;
    std::cout << nama[idx] << " bertambah " << jumlah << ", stok sekarang " << stok[idx] << ".\n";
}

// Memilih satu barang lalu mengurangi stoknya; jumlah tidak boleh melebihi stok.
void barangKeluar(const std::string nama[], int stok[], const int harga[], int n) {
    lihatStok(nama, stok, harga, n);
    int nomor = bacaAngka("Nomor barang keluar (0 batal)", 0, n);
    if (nomor == 0) {
        std::cout << "Dibatalkan.\n";
        return;
    }
    int idx = nomor - 1;
    if (stok[idx] == 0) {
        std::cout << "Stok " << nama[idx] << " kosong.\n";
        return;
    }
    int jumlah = bacaAngka("Jumlah keluar (maks. sisa stok)", 1, stok[idx]);
    stok[idx] -= jumlah;
    std::cout << nama[idx] << " berkurang " << jumlah << ", sisa " << stok[idx] << ".\n";
}

// Mencetak hanya barang yang stoknya menipis atau habis.
void daftarMenipis(const std::string nama[], const int stok[], const int harga[], int n) {
    int ditemukan = 0;
    std::cout << "\nBarang hampir habis (stok <= " << BATAS_MENIPIS << "):\n";
    for (int i = 0; i < n; ++i) {
        if (apakahMenipis(stok[i])) {
            cetakBaris(i + 1, nama[i], stok[i], harga[i]);
            ++ditemukan;
        }
    }
    if (ditemukan == 0) {
        std::cout << "Semua stok masih aman.\n";
    }
}

// Pembacaan aman bilangan bulat dalam rentang terkecil..terbesar. Bila masukan habis (EOF),
// kembalikan terkecil supaya program tidak berputar tanpa akhir.
int bacaAngka(const std::string &prompt, int terkecil, int terbesar) {
    int nilai = 0;
    std::cout << prompt << ": ";
    while (!(std::cin >> nilai) || nilai < terkecil || nilai > terbesar) {
        if (std::cin.eof()) {
            return terkecil;
        }
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Masukkan angka " << terkecil << " sampai " << terbesar << ". " << prompt << ": ";
    }
    return nilai;
}

// Mencetak satu baris barang beserta statusnya (HABIS, MENIPIS, atau cukup).
void cetakBaris(int nomor, const std::string &nama, int stok, int harga) {
    const char *status = (stok == 0) ? "HABIS" : (apakahMenipis(stok) ? "MENIPIS" : "cukup");
    std::cout << std::left << std::setw(4) << nomor << std::setw(20) << nama << std::right
              << std::setw(6) << stok << std::setw(9) << harga << "  " << status << "\n";
}

// Menjumlahkan stok x harga seluruh barang.
long long hitungNilai(const int stok[], const int harga[], int n) {
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        total += static_cast<long long>(stok[i]) * harga[i];
    }
    return total;
}

// Benar bila stok sudah sampai batas hampir habis (termasuk kosong).
bool apakahMenipis(int stok) {
    return stok <= BATAS_MENIPIS;
}
