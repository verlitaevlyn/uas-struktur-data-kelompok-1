#include "algoritma.h"
#include "campus_manager.h"
#include "data_loader.h"

#include <charconv>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>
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

bool readPositiveId(const std::string& prompt, int& id) {
    std::cout << prompt;
    std::string input;
    if (!std::getline(std::cin, input)) {
        return false;
    }

    if (!parseMenuChoice(input, id) || id <= 0) {
        std::cout << "ID harus berupa bilangan bulat positif.\n";
        return false;
    }
    return true;
}

std::string trimWhitespace(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

void searchLocationById(const CampusManager& manager) {
    int id = 0;
    if (!readPositiveId("Masukkan ID lokasi: ", id)) {
        return;
    }

    const Location* location = manager.findLocationById(id);
    if (location == nullptr) {
        std::cout << "Lokasi dengan ID tersebut tidak ditemukan.\n";
        return;
    }
    std::cout << '[' << location->id << "] " << location->name << '\n';
}

void searchLocationByName(const std::vector<Location>& locations) {
    std::cout << "Masukkan nama lokasi: ";
    std::string name;
    if (!std::getline(std::cin, name)) {
        return;
    }

    const Location* location =
        campus_algorithms::linearSearchByName(locations, name);
    if (location == nullptr) {
        std::cout << "Lokasi tidak ditemukan.\n";
        return;
    }
    std::cout << '[' << location->id << "] " << location->name << '\n';
}

void findAndPrintRoute(const CampusManager& manager) {
    int startId = 0;
    int destinationId = 0;
    if (!readPositiveId("Masukkan ID lokasi awal: ", startId) ||
        !readPositiveId("Masukkan ID lokasi tujuan: ", destinationId)) {
        return;
    }

    std::vector<int> route;
    const campus_algorithms::RouteSearchResult result =
        campus_algorithms::findShortestRoute(
            manager.graph(),
            startId,
            destinationId,
            route
        );

    if (result == campus_algorithms::RouteSearchResult::invalidLocation) {
        std::cout << "ID awal atau tujuan tidak terdaftar.\n";
        return;
    }
    if (result == campus_algorithms::RouteSearchResult::noRoute) {
        std::cout << "Rute tidak ditemukan. Tambahkan jalur terlebih dahulu.\n";
        return;
    }
    if (result == campus_algorithms::RouteSearchResult::queueFailure) {
        std::cerr << "Queue gagal memproses pencarian rute.\n";
        return;
    }
    if (result == campus_algorithms::RouteSearchResult::inconsistentGraph) {
        std::cerr << "Data Graph tidak konsisten dengan daftar lokasi.\n";
        return;
    }

    std::cout << "Rute terpendek: ";
    for (std::size_t index = 0; index < route.size(); ++index) {
        const Location* location = manager.findLocationById(route[index]);
        if (location == nullptr) {
            std::cerr << "\nData lokasi untuk rute tidak ditemukan.\n";
            return;
        }
        if (index > 0) {
            std::cout << " -> ";
        }
        std::cout << location->name;
    }
    std::cout << "\nJumlah sisi: " << route.size() - 1 << '\n';
}

void printLocationsSorted(const std::vector<Location>& locations) {
    std::vector<Location> sortedLocations = locations;
    campus_algorithms::mergeSortLocations(sortedLocations);
    printLocations(sortedLocations);
}

void addPath(CampusManager& manager) {
    int firstId = 0;
    int secondId = 0;
    if (!readPositiveId("Masukkan ID lokasi pertama: ", firstId) ||
        !readPositiveId("Masukkan ID lokasi kedua: ", secondId)) {
        return;
    }

    if (manager.findLocationById(firstId) == nullptr ||
        manager.findLocationById(secondId) == nullptr) {
        std::cout << "Kedua ID harus terdaftar sebagai lokasi.\n";
        return;
    }
    if (firstId == secondId) {
        std::cout << "Jalur harus menghubungkan dua lokasi berbeda.\n";
        return;
    }
    if (!manager.addPath(firstId, secondId)) {
        std::cout << "Jalur tersebut sudah ada atau tidak valid.\n";
        return;
    }
    std::cout << "Jalur berhasil ditambahkan untuk sesi ini.\n";
}

void addLocation(
    CampusManager& manager,
    std::vector<Location>& locations
) {
    int id = 0;
    if (!readPositiveId("Masukkan ID lokasi baru: ", id)) {
        return;
    }

    std::cout << "Masukkan nama lokasi baru: ";
    std::string name;
    if (!std::getline(std::cin, name)) {
        return;
    }
    name = trimWhitespace(name);
    if (name.empty()) {
        std::cout << "Nama lokasi tidak boleh kosong.\n";
        return;
    }
    if (name.find('|') != std::string::npos) {
        std::cout << "Nama lokasi tidak boleh mengandung karakter '|'.\n";
        return;
    }

    locations.reserve(locations.size() + 1);
    if (!manager.addLocation({id, name})) {
        std::cout << "Lokasi tidak valid atau ID tersebut sudah digunakan.\n";
        return;
    }
    locations.push_back({id, std::move(name)});
    std::cout << "Lokasi berhasil ditambahkan untuk sesi ini.\n";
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
    CampusManager manager;
    manager.buildFromLocations(locations);

    std::cout << "=== SISTEM NAVIGASI GEDUNG KAMPUS (KELOMPOK 01) ===\n";
    std::cout << locations.size() << " lokasi berhasil dimuat.\n";

    while (true) {
        std::cout << "\n1. Tampilkan data lokasi\n"
                  << "2. Cari lokasi berdasarkan ID\n"
                  << "3. Cari lokasi berdasarkan nama\n"
                  << "4. Cari rute terpendek (BFS)\n"
                  << "5. Urutkan lokasi berdasarkan nama (Merge Sort)\n"
                  << "6. Tambah jalur antar lokasi\n"
                  << "7. Tambah lokasi baru\n"
                  << "0. Keluar\n"
                  << "Pilih menu: ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }

        int choice = -1;
        if (!parseIntInRange(input, 0, 6, choice)) {
            std::cout << "Masukkan angka menu antara 0 sampai 6.\n";
            continue;
        }

        switch (choice) {
            case 0:
                return 0;
            case 1:
                printLocations(locations);
                break;
            case 2:
                searchLocationById(manager);
                break;
            case 3:
                searchLocationByName(locations);
                break;
            case 4:
                findAndPrintRoute(manager);
                break;
            case 5:
                printLocationsSorted(locations);
                break;
            case 6:
                addPath(manager);
                break;
            case 7:
                addLocation(manager, locations);
                break;
            default:
                std::cout << "Pilihan menu tidak tersedia.\n";
                break;
        }
    }

    return 0;
}
