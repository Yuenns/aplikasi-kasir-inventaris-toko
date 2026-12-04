#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

const std::string NAMA_FILE = "barang.txt";

struct Barang {
    std::string nama_barang, kode_barang, jumlah_barang, harga_barang;
};

// Membaca semua barang dari file (format: 4 baris per barang)
std::vector<Barang> bacaSemua() {
    std::vector<Barang> daftar;
    std::ifstream in(NAMA_FILE);
    Barang b;
    while (std::getline(in, b.nama_barang) &&
           std::getline(in, b.kode_barang) &&
           std::getline(in, b.jumlah_barang) &&
           std::getline(in, b.harga_barang)) {
        daftar.push_back(b);
    }
    return daftar;
}

// Menulis ulang seluruh daftar barang ke file
bool simpanSemua(const std::vector<Barang>& daftar) {
    std::ofstream out(NAMA_FILE, std::ios::trunc);
    if (!out) return false;
    for (const auto& b : daftar) {
        out << b.nama_barang << '\n' << b.kode_barang << '\n' << b.jumlah_barang << '\n' << b.harga_barang << '\n';
    }
    return true;
}

void tambahBarang() {
    Barang b;
    std::cout << "\n============================ Input Data Barang ============================\n\n";

    std::cout << "Masukkan nama barang  : ";
    std::getline(std::cin, b.nama_barang);
    std::cout << "Masukkan kode barang  : ";
    std::getline(std::cin, b.kode_barang);

    // Cek kode duplikat
    for (const auto& x : bacaSemua()) {
        if (x.kode_barang == b.kode_barang) {
            std::cout << "\n[error] Kode barang '" << b.kode_barang << "' sudah ada!\n";
            return;
        }
    }

    std::cout << "Masukkan jumlah barang: ";
    std::getline(std::cin, b.jumlah_barang);
    std::cout << "Masukkan harga barang : ";
    std::getline(std::cin, b.harga_barang);

    std::ofstream out(NAMA_FILE, std::ios::app);
    if (!out) {
        std::cerr << "\n[error] Gagal membuka/membuat file '" << NAMA_FILE << "'!\n";
        return;
    }
    out << b.nama_barang << '\n' << b.kode_barang << '\n' << b.jumlah_barang << '\n' << b.harga_barang << '\n';
    std::cout << "\nData berhasil ditambahkan ke '" << NAMA_FILE << "'.\n";
}

void tampilkanBarang() {
    std::vector<Barang> daftar = bacaSemua();

    std::cout << "\n============================= Daftar Barang ==============================\n\n";
    if (daftar.empty()) {
        std::cout << "Belum ada data barang.\n";
        return;
    }
    std::cout << "nama_barang               kode_barang     jumlah_barang harga_barang\n";

    for (size_t i = 0; i < daftar.size(); ++i) {
        std::cout << std::left
                  << std::setw(5)  << i + 1
                  << std::setw(25) << daftar[i].nama_barang
                  << std::setw(15) << daftar[i].kode_barang
                  << std::setw(10) << daftar[i].jumlah_barang
                  << std::setw(15) << daftar[i].harga_barang << '\n';
    }
    std::cout << std::string(70, '-') << '\n';
    std::cout << "Total: " << daftar.size() << " barang\n";
}

void hapusBarang() {
    std::vector<Barang> daftar = bacaSemua();

    if (daftar.empty()) {
        std::cout << "\nBelum ada data barang untuk dihapus.\n";
        return;
    }

    tampilkanBarang();

    std::string kode;
    std::cout << "\nMasukkan kode barang yang ingin dihapus: ";
    std::getline(std::cin, kode);

    for (size_t i = 0; i < daftar.size(); ++i) {
        if (daftar[i].kode_barang == kode) {
            std::cout << "Yakin menghapus '" << daftar[i].nama_barang  << "'? (y/n): ";
            char yakin;
            std::cin >> yakin;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (yakin == 'y' || yakin == 'Y') {
                daftar.erase(daftar.begin() + i);
                if (simpanSemua(daftar))
                    std::cout << "\nBarang berhasil dihapus.\n";
                else
                    std::cerr << "\n[error] Gagal menyimpan perubahan ke file!\n";
            } else {
                std::cout << "\nPenghapusan dibatalkan.\n";
            }
            return;
        }
    }
    std::cout << "\n[error] Barang dengan kode '" << kode << "' tidak ditemukan.\n";
}

int main() {
    int pilihan;
    do {
        std::cout << "\n=============== MENU DATA BARANG ===============\n";
        std::cout << "1. Tambah barang\n";
        std::cout << "2. Lihat daftar barang\n";
        std::cout << "3. Hapus barang\n";
        std::cout << "0. Keluar\n";
        std::cout << "Pilih menu: ";

        if (!(std::cin >> pilihan)) {
            std::cin.clear();
            pilihan = -1;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: tambahBarang();    break;
            case 2: tampilkanBarang(); break;
            case 3: hapusBarang();     break;
            case 0: std::cout << "\nTerima kasih!\n"; break;
            default: std::cout << "\nPilihan tidak valid!\n";
        }
    } while (pilihan != 0);

    return 0;
}
