// Stok Toko Kelontong (versi 2), Pertemuan 11: Perancangan Top-Down.
// KERANGKA STUB: main sudah final, semua fungsi masih berupa stub
// (hanya mencetak penanda pemanggilan dan mengembalikan nilai sementara).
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

// ===== Stub tingkat 1 =====

// STUB: nanti mencetak seluruh barang bernomor beserta stok, harga, status, dan nilai persediaan.
void lihatStok(const std::string[], const int[], const int[], int) {
    std::cout << "[STUB] lihatStok dipanggil\n";
}

// STUB: nanti memilih satu barang lalu menambah stoknya.
void barangMasuk(const std::string[], int[], const int[], int) {
    std::cout << "[STUB] barangMasuk dipanggil\n";
}

// STUB: nanti memilih satu barang lalu mengurangi stoknya (tidak boleh melebihi stok).
void barangKeluar(const std::string[], int[], const int[], int) {
    std::cout << "[STUB] barangKeluar dipanggil\n";
}

// STUB: nanti mencetak hanya barang yang stoknya menipis atau habis.
void daftarMenipis(const std::string[], const int[], const int[], int) {
    std::cout << "[STUB] daftarMenipis dipanggil\n";
}

// ===== Stub tingkat 2 =====

// STUB: nanti membaca bilangan bulat dengan validasi rentang terkecil..terbesar.
// Sementara hanya membaca satu angka apa adanya (0 bila gagal/EOF) supaya menu bisa diuji.
int bacaAngka(const std::string &prompt, int, int) {
    int nilai = 0;
    std::cout << "[STUB] bacaAngka dipanggil\n" << prompt << ": ";
    std::cin >> nilai;
    return nilai;
}

// STUB: nanti mencetak satu baris barang beserta statusnya.
void cetakBaris(int, const std::string &, int, int) {
    std::cout << "[STUB] cetakBaris dipanggil\n";
}

// STUB: nanti menjumlahkan stok x harga seluruh barang.
long long hitungNilai(const int[], const int[], int) {
    std::cout << "[STUB] hitungNilai dipanggil\n";
    return 0;
}

// STUB: nanti benar bila stok <= BATAS_MENIPIS.
bool apakahMenipis(int) {
    std::cout << "[STUB] apakahMenipis dipanggil\n";
    return false;
}