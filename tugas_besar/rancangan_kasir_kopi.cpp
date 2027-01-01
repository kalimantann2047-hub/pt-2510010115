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

int cariMenu(const Menu[], int, string) {
    cout << "[belum dirinci] cariMenu\n";
    return -1;
}

void tambahMenu(Menu[], int&) {
    cout << "[belum dirinci] tambahMenu\n";
}

void lihatMenu(const Menu[], int) {
    cout << "[belum dirinci] lihatMenu\n";
}

void layaniPembeli(Menu[], int) {
    cout << "[belum dirinci] layaniPembeli\n";
}

void rekapPenjualan(const Menu[], int) {
    cout << "[belum dirinci] rekapPenjualan\n";
}

int muatDaftar(Menu[], string) {
    return 0;
}

bool simpanDaftar(const Menu[], int, string) {
    return false;
}
