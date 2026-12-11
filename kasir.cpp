#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <limits>

struct Barang {
    std::string nama;
    std::string kode;
    int jumlah;
    int harga;
};

struct itemkeranjang {
    int indeks;
    int Jumlah;
};

bool muatBarang(const std::string &namaFile, std::vector<Barang> &daftar) {
    std::ifstream file(namaFile);
    if (!file) return false;

    daftar.clear();
    std::string nama, kode, jumlah, harga;
    while (std::getline(file, nama) && std::getline(file, kode)
           && std::getline(file, jumlah) && std::getline(file, harga)) {
        try {
            daftar.push_back({nama, kode, std::stoi(jumlah), std::stoi(harga)});
        } catch (...) {
            return false;
        }
    }
    return true;
}

bool simpanBarang(const std::string &namaFile, const std::vector<Barang> &daftar) {
    std::ofstream file(namaFile, std::ios::trunc);
    if (!file) return false;

    for (const Barang &barang : daftar) {
        file << barang.nama << '\n'
             << barang.kode << '\n'
             << barang.jumlah << '\n'
             << barang.harga << '\n';
    }
    return static_cast<bool>(file);
}

// Mencari item di keranjang berdasarkan indeks barang. -1 jika belum ada
int cariDiKeranjang(const std::vector<itemkeranjang> &keranjang, int indeks) {
    for (size_t i = 0; i < keranjang.size(); i++) {
        if (keranjang[i].indeks == indeks) return static_cast<int>(i);
    }
    return -1;
}
// Menghapus sebagian/seluruh jumlah barang dari keranjang.
// Mengembalikan true jika berhasil.
bool hapusDariKeranjang(std::vector<itemkeranjang> &keranjang, int indeks, int jumlahHapus) {
    int pos = cariDiKeranjang(keranjang, indeks);
    if (pos == -1) return false;

    if (jumlahHapus >= keranjang[pos].Jumlah) {
        keranjang.erase(keranjang.begin() + pos);   // hapus seluruh item
    } else {
        keranjang[pos].Jumlah -= jumlahHapus;       // kurangi jumlahnya saja
    }
    return true;
}

void tampilkanDaftar(const std::vector<Barang> &daftar,
                     const std::string &pembeli) {
    std::cout << "========================================================================" << std::endl;
    std::cout << "                          UMSAMART                                        " << std::endl;
    std::cout << "========================================================================" << std::endl;
    std::cout << "Nama pembeli: " << pembeli << std::endl;
    std::cout << "------------------------------------------------------------------------" << std::endl;
    std::cout << "                          DAFTAR BARANG       " << std::endl;
    std::cout << "------------------------------------------------------------------------" << std::endl;

    for (const Barang &barang : daftar) {
        std::cout << "Nama_Barang: " << barang.nama << '\n';
        std::cout << "Kode_Barang: " << barang.kode << '\n';
        std::cout << "Jumlah_Barang: " << barang.jumlah << '\n';
        std::cout << "Harga_Barang: " << barang.harga << '\n';
        std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
    }
}

void tampilkanKeranjang(const std::vector<itemkeranjang> &keranjang,
                        const std::vector<Barang> &daftar) {
    std::cout << "------------------------------------------------------------------------" << std::endl;
    std::cout << "                          KERANJANG       " << std::endl;
    std::cout << "------------------------------------------------------------------------" << std::endl;

    for (const itemkeranjang &item : keranjang) {
        if (item.indeks >= 0 && item.indeks < static_cast<int>(daftar.size())) {
            const Barang &barang = daftar[item.indeks];
            std::cout << "Nama_Barang: " << barang.nama << '\n';
            std::cout << "Kode_Barang: " << barang.kode << '\n';
            std::cout << "Jumlah: " << item.Jumlah << '\n';
            std::cout << "Subtotal: Rp. "
                      << static_cast<long long>(barang.harga) * item.Jumlah << '\n';
            std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
        }
    }
}
long long hitungTotal(const std::vector<itemkeranjang> &keranjang,
                      const std::vector<Barang> &daftar) {
    long long total = 0;
    for (const itemkeranjang &item : keranjang)
        total += static_cast<long long>(daftar[item.indeks].harga) * item.Jumlah;
    return total;
}

int main() {
    std::string pembeli;
    std::cout << "Masukkan nama pembeli: ";
    std::getline(std::cin, pembeli);

    do {
        std::vector<Barang> daftar;
        if (!muatBarang("barang.txt", daftar)) {
            std::cerr << "[error] Gagal membaca 'barang.txt'!\n";
            return 1;
        }

        std::vector<itemkeranjang> keranjang;
        bool selesai = false;

        while (!selesai) {
            tampilkanDaftar(daftar, pembeli);
            tampilkanKeranjang(keranjang, daftar);

            std::cout << "\n1. Tambah barang\n2. Hapus barang dari keranjang\n3. Bayar\n4. Batal\nPilih: ";
            int pilih;
            if (!(std::cin >> pilih)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            if (pilih == 1) {
                std::string kode;
                std::cout << "Kode barang: ";
                std::cin >> kode;

                int idx = -1;
                for (size_t i = 0; i < daftar.size(); ++i)
                    if (daftar[i].kode == kode) { idx = (int)i; break; }

                if (idx == -1) {
                    std::cout << "Kode barang tidak valid!\n";
                    continue;
                }

                int jml;
                std::cout << "Jumlah: ";
                if (!(std::cin >> jml) || jml <= 0) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Jumlah harus angka positif\n";
                    continue;
                }

                int pos = cariDiKeranjang(keranjang, idx);
                int sudahAda = (pos == -1) ? 0 : keranjang[pos].Jumlah;

                if (sudahAda + jml > daftar[idx].jumlah) {
                    std::cout << "Stok tidak cukup (tersisa "
                              << daftar[idx].jumlah - sudahAda << ")\n";
                } else if (pos == -1) {
                    keranjang.push_back({idx, jml});
                } else {
                    keranjang[pos].Jumlah += jml;
                }

            } else if (pilih == 2) {
                if (keranjang.empty()) {
                    std::cout << "Keranjang masih kosong!\n";
                    continue;
                }

                std::cout << "Barang dalam keranjang:\n";
                tampilkanKeranjang(keranjang, daftar);

                std::string kode;
                std::cout << "Masukkan kode barang yang ingin dihapus: ";
                std::cin >> kode;

                int indeks = -1;
                for (size_t i = 0; i < daftar.size(); ++i) {
                    if (daftar[i].kode == kode) {
                        indeks = (int)i;
                        break;
                    }
                }

                if (indeks == -1) {
                    std::cout << "Kode barang tidak valid!\n";
                    continue;
                }

                int pos = cariDiKeranjang(keranjang, indeks);
                if (pos == -1) {
                    std::cout << "Barang tidak ditemukan di keranjang!\n";
                    continue;
                }

                int jumlahHapus;
                std::cout << "Jumlah yang ingin dihapus: ";
                if (!(std::cin >> jumlahHapus) || jumlahHapus <= 0) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Jumlah harus angka positif\n";
                    continue;
                }

                if (!hapusDariKeranjang(keranjang, indeks, jumlahHapus)) {
                    std::cout << "Gagal menghapus barang dari keranjang!\n";
                }

            } else if (pilih == 3) {
                long long total = hitungTotal(keranjang, daftar);
                std::cout << "Total belanja: Rp. " << total << '\n';

                long long uang;
                while (true) {
                    std::cout << "Uang dibayarkan: Rp. ";
                    if (!(std::cin >> uang) || uang <= 0) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Jumlah uang tidak valid!\n";
                    } else if (uang < total) {
                        std::cout << "Uang kurang!\n";
                    } else break;
                }

                // Struk (tampilkanKeranjang bisa dipakai ulang di sini)
                for (const itemkeranjang &item : keranjang)
                    daftar[item.indeks].jumlah -= item.Jumlah;

                if (!simpanBarang("barang.txt", daftar))
                    std::cerr << "Gagal menyimpan stok!\n";

                tampilkanKeranjang(keranjang, daftar);
                std::cout << "Total      : Rp. " << total << '\n'
                          << "Uang bayar : Rp. " << uang << '\n'
                          << "Kembalian  : Rp. " << (uang - total) << '\n'
                          << "Terima kasih telah berbelanja di UMSAMART\n";
                selesai = true;

            } else if (pilih == 4) {
                selesai = true;
            }
        }

        std::cout << "Transaksi lagi? (y/n): ";
        std::string input;
        std::cin >> input;
        if (input != "y" && input != "Y") return 0;
    } while (true);
}
