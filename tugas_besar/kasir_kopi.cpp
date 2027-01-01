// kasir_kopi.cpp: Tugas Besar Pemrograman Terstruktur, tema Kasir Kedai Kopi.
// Pertemuan 15: rancangan dan fitur inti. Berkas dikerjakan pada Pertemuan 16.
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 100;
const string BERKAS = "menu.txt";

struct Menu {
    string nama;
    int harga;
    int stok;
    int terjual;
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
int cariMenu(const Menu daftar[], int jumlah, string nama);
void tambahMenu(Menu daftar[], int& jumlah);
void lihatMenu(const Menu daftar[], int jumlah);
void layaniPembeli(Menu daftar[], int jumlah);
void rekapPenjualan(const Menu daftar[], int jumlah);
int muatDaftar(Menu daftar[], string nama_berkas);
bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas);

int main() {
    Menu daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    int pilihan = 0;
    cout << "=== Kasir Kedai Kopi ===\n";

    do {
        cout << "\n1. Tambah menu\n";
        cout << "2. Lihat menu\n";
        cout << "3. Layani pembeli\n";
        cout << "4. Rekap penjualan\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tambahMenu(daftar, jumlah);
                break;
            case 2:
                lihatMenu(daftar, jumlah);
                break;
            case 3:
                layaniPembeli(daftar, jumlah);
                break;
            case 4:
                rekapPenjualan(daftar, jumlah);
                break;
            default:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Data tersimpan.\n";
                } else {
                    cout << "Penyimpanan berkas dikerjakan pada Pertemuan 16.\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

string bacaTeks(string label) {
    string teks;
    do {
        cout << label << ": ";
        if (!getline(cin, teks)) {
            exit(0);
        }
    } while (teks.find_first_not_of(" \t") == string::npos);
    return teks;
}

int cariMenu(const Menu daftar[], int jumlah, string nama) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nama == nama) {
            return i;
        }
    }
    return -1;
}

void tambahMenu(Menu daftar[], int& jumlah) {
    if (jumlah == MAKS) {
        cout << "Daftar menu penuh.\n";
        return;
    }
    string nama = bacaTeks("Nama menu");
    if (cariMenu(daftar, jumlah, nama) != -1) {
        cout << "Menu itu sudah ada.\n";
        return;
    }
    daftar[jumlah].nama = nama;
    daftar[jumlah].harga = bacaBulat("Harga", 500, 1000000);
    daftar[jumlah].stok = bacaBulat("Stok", 0, 1000);
    daftar[jumlah].terjual = 0;
    jumlah++;
    cout << "Menu ditambahkan.\n";
}

void lihatMenu(const Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada menu.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << daftar[i].nama << " | Rp" << daftar[i].harga
             << " | stok " << daftar[i].stok << "\n";
    }
}

void layaniPembeli(Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada menu.\n";
        return;
    }
    lihatMenu(daftar, jumlah);
    int i = bacaBulat("Nomor menu", 1, jumlah) - 1;
    if (daftar[i].stok == 0) {
        cout << "Stok habis.\n";
        return;
    }
    int porsi = bacaBulat("Jumlah porsi", 1, daftar[i].stok);
    long long total = static_cast<long long>(porsi) * daftar[i].harga;
    daftar[i].stok -= porsi;
    daftar[i].terjual += porsi;
    cout << "\n--- STRUK ---\n" << daftar[i].nama << " x " << porsi
         << " @ Rp" << daftar[i].harga << "\nTotal: Rp" << total << "\n";
}

void rekapPenjualan(const Menu daftar[], int jumlah) {
    long long pendapatan = 0;
    int terlaris = -1;
    for (int i = 0; i < jumlah; i++) {
        pendapatan += static_cast<long long>(daftar[i].terjual) * daftar[i].harga;
        if (daftar[i].terjual > 0 &&
            (terlaris == -1 || daftar[i].terjual > daftar[terlaris].terjual)) {
            terlaris = i;
        }
    }
    cout << "Total pendapatan: Rp" << pendapatan << "\n";
    if (terlaris == -1) {
        cout << "Belum ada penjualan.\n";
    } else {
        cout << "Terlaris: " << daftar[terlaris].nama << " (" << daftar[terlaris].terjual << " porsi)\n";
    }
}

// Stub Pertemuan 16 (nama parameter ditulis saat dirinci)
int muatDaftar(Menu[], string) {
    return 0;
}

bool simpanDaftar(const Menu[], int, string) {
    return false;
}
