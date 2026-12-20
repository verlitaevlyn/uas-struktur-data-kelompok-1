#include "data_loader.h"

#include <charconv>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

namespace {

bool parseMenuChoice(const std::string& text, int& choice) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return false;
    }

    const std::size_t last = text.find_last_not_of(whitespace);
    const char* begin = text.data() + first;
    const char* end = text.data() + last + 1;
    const auto result = std::from_chars(begin, end, choice);
    return result.ec == std::errc{} && result.ptr == end;
}

bool isValidNonEmptyText(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    return text.find_first_not_of(whitespace) != std::string::npos;
}

bool parseIntInRange(const std::string& text, int minVal, int maxVal, int& value) {
    int parsed = 0;
    if (!parseMenuChoice(text, parsed)) {
        return false;
    }
    if (parsed < minVal || parsed > maxVal) {
        return false;
    }
    value = parsed;
    return true;
}

void printLocations(const std::vector<Location>& locations) {
    if (locations.empty()) {
        std::cout << "Belum ada data lokasi.\n";
        return;
    }

    for (const Location& location : locations) {
        std::cout << '[' << location.id << "] " << location.name << '\n';
    }
}

}  // namespace

int main() {
    std::vector<Location> locations;
    std::string errorMessage;
    if (!loadLocations("data/lokasi.txt", locations, errorMessage)) {
        std::cerr << "Gagal memuat data lokasi: " << errorMessage << '\n';
        return 1;
    }

    std::cout << "=== SISTEM NAVIGASI GEDUNG KAMPUS (KELOMPOK 01) ===\n";
    std::cout << locations.size() << " lokasi berhasil dimuat.\n";

    while (true) {
        std::cout << "\n1. Tampilkan data lokasi awal\n"
                  << "2. Cari lokasi berdasarkan ID (belum terintegrasi)\n"
                  << "3. Cari rute terpendek/BFS (belum terintegrasi)\n"
                  << "4. Tambah lokasi atau jalur (belum terintegrasi)\n"
                  << "0. Keluar\n"
                  << "Pilih menu: ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }

        int choice = -1;
        if (!parseIntInRange(input, 0, 4, choice)) {
            std::cout << "Masukkan angka menu antara 0 sampai 4.\n";
            continue;
        }

        switch (choice) {
            case 0:
                return 0;
            case 1:
                printLocations(locations);
                break;
            case 2:
            case 3:
            case 4:
                std::cout << "Fitur ini menunggu integrasi modul anggota terkait.\n";
                break;
            default:
                std::cout << "Pilihan menu tidak tersedia.\n";
                break;
        }
    }

    return 0;
}
