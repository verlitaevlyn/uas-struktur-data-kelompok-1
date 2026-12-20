#include "algoritma.h"
#include "campus_manager.h"
#include "data_loader.h"
#include "graph.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

namespace {

class TemporaryDataFile {
public:
    explicit TemporaryDataFile(const std::string& contents) {
        static unsigned long long counter = 0;
        const auto timestamp =
            std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = std::filesystem::temp_directory_path() /
            ("uas-struktur-data-test-" + std::to_string(timestamp) + "-" +
             std::to_string(++counter) + ".txt");

        std::ofstream output(path_);
        if (output) {
            output << contents;
            output.close();
            ready_ = !output.fail();
        }
    }

    ~TemporaryDataFile() {
        std::error_code error;
        std::filesystem::remove(path_, error);
        if (error) {
            std::cerr << "Gagal menghapus file tes sementara: "
                      << error.message() << '\n';
        }
    }

    bool ready() const {
        return ready_;
    }

    std::string path() const {
        return path_.string();
    }

private:
    std::filesystem::path path_;
    bool ready_ = false;
};

std::vector<Location> sampleLocations() {
    return {
        {101, "Gerbang Utama"},
        {102, "Rektorat"},
        {103, "Perpustakaan"},
        {104, "FIKOM"},
        {105, "Laboratorium Komputer"}
    };
}

bool rejectsLocationData(const std::string& contents) {
    TemporaryDataFile file(contents);
    if (!file.ready()) {
        return false;
    }

    std::vector<Location> locations;
    std::string errorMessage;
    return !loadLocations(file.path(), locations, errorMessage) &&
        !errorMessage.empty();
}

CampusGraph makeGraph() {
    CampusGraph graph;
    graph.buildFromLocations(sampleLocations());
    return graph;
}

bool testProjectLocationData() {
    std::vector<Location> locations;
    std::string errorMessage;
    if (!loadLocations("data/lokasi.txt", locations, errorMessage)) {
        return false;
    }

    return locations.size() == 5 &&
        locations[0].id == 101 &&
        locations[0].name == "Gerbang Utama" &&
        locations[4].id == 105 &&
        locations[4].name == "Laboratorium Komputer";
}

bool testTrimAndIgnoreComments() {
    TemporaryDataFile file(
        "# komentar\n\n 101 | Gerbang Utama \n 102 | Rektorat\n"
    );
    if (!file.ready()) {
        return false;
    }

    std::vector<Location> locations;
    std::string errorMessage;
    return loadLocations(file.path(), locations, errorMessage) &&
        locations.size() == 2 &&
        locations[0].id == 101 &&
        locations[0].name == "Gerbang Utama";
}

bool testRejectMissingSeparator() {
    return rejectsLocationData("101 Gerbang Utama\n");
}

bool testRejectExtraSeparator() {
    return rejectsLocationData("101|Gerbang|Utama\n");
}

bool testRejectZeroId() {
    return rejectsLocationData("0|Gerbang\n");
}

bool testRejectNegativeId() {
    return rejectsLocationData("-101|Gerbang\n");
}

bool testRejectDuplicateId() {
    return rejectsLocationData("101|Gerbang\n101|Rektorat\n");
}

bool testRejectEmptyName() {
    return rejectsLocationData("101|   \n");
}

bool testInvalidLoadPreservesPreviousData() {
    TemporaryDataFile file("invalid record\n");
    if (!file.ready()) {
        return false;
    }

    std::vector<Location> locations = {{999, "Data lama"}};
    std::string errorMessage;
    const bool loaded = loadLocations(file.path(), locations, errorMessage);
    return !loaded &&
        locations.size() == 1 &&
        locations[0].id == 999 &&
        locations[0].name == "Data lama" &&
        !errorMessage.empty();
}

bool testLinearSearchIgnoresCase() {
    const std::vector<Location> locations = sampleLocations();
    const Location* found =
        campus_algorithms::linearSearchByName(locations, "pErPuStAkAaN");
    return found != nullptr &&
        found->id == 103 &&
        found->name == "Perpustakaan";
}

bool testLinearSearchNotFound() {
    const std::vector<Location> locations = sampleLocations();
    return campus_algorithms::linearSearchByName(locations, "Kantin") == nullptr;
}

bool testMergeSortPreservesRecordsAndStability() {
    std::vector<Location> locations = {
        {4, "perpustakaan"},
        {2, "Aula"},
        {1, "aula"},
        {3, "Gerbang"}
    };

    campus_algorithms::mergeSortLocations(locations);
    return locations.size() == 4 &&
        locations[0].id == 2 &&
        locations[1].id == 1 &&
        locations[2].id == 3 &&
        locations[3].id == 4;
}

bool testMergeSortEmptyAndSingleItem() {
    std::vector<Location> empty;
    campus_algorithms::mergeSortLocations(empty);

    std::vector<Location> single = {{7, "Aula"}};
    campus_algorithms::mergeSortLocations(single);
    return empty.empty() &&
        single.size() == 1 &&
        single[0].id == 7 &&
        single[0].name == "Aula";
}

bool testBfsFindsShortestRoute() {
    CampusGraph graph = makeGraph();
    graph.addEdge(101, 102);
    graph.addEdge(102, 103);
    graph.addEdge(101, 104);
    graph.addEdge(104, 105);
    graph.addEdge(105, 103);

    std::vector<int> route;
    const auto result =
        campus_algorithms::findShortestRoute(graph, 101, 103, route);
    return result == campus_algorithms::RouteSearchResult::found &&
        route == std::vector<int>({101, 102, 103});
}

bool testBfsSameStartAndDestination() {
    CampusGraph graph = makeGraph();
    std::vector<int> route;
    const auto result =
        campus_algorithms::findShortestRoute(graph, 103, 103, route);
    return result == campus_algorithms::RouteSearchResult::found &&
        route == std::vector<int>({103});
}

bool testBfsDisconnectedLocations() {
    CampusGraph graph = makeGraph();
    graph.addEdge(101, 102);

    std::vector<int> route;
    const auto result =
        campus_algorithms::findShortestRoute(graph, 101, 103, route);
    return result == campus_algorithms::RouteSearchResult::noRoute &&
        route.empty();
}

bool testBfsRejectsUnknownLocation() {
    CampusGraph graph = makeGraph();
    std::vector<int> route;
    const auto result =
        campus_algorithms::findShortestRoute(graph, 101, 999, route);
    return result == campus_algorithms::RouteSearchResult::invalidLocation &&
        route.empty();
}

bool testCampusManagerAddsLocationToBothStructures() {
    CampusManager manager;
    manager.buildFromLocations(sampleLocations());

    const Location addedLocation{106, "Kantin"};
    return manager.addLocation(addedLocation) &&
        manager.findLocationById(106) != nullptr &&
        manager.findLocationById(106)->name == "Kantin" &&
        manager.graph().hasLocation(106);
}

bool testCampusManagerRejectsInvalidLocation() {
    CampusManager manager;
    manager.buildFromLocations(sampleLocations());

    return !manager.addLocation({0, "Lokasi tanpa ID"}) &&
        !manager.addLocation({-1, "Lokasi dengan ID negatif"}) &&
        !manager.addLocation({106, "   "}) &&
        !manager.graph().hasLocation(106) &&
        manager.findLocationById(106) == nullptr;
}

bool testCampusManagerRejectsDuplicateLocationId() {
    CampusManager manager;
    manager.buildFromLocations(sampleLocations());

    return !manager.addLocation({101, "Nama berbeda"}) &&
        manager.findLocationById(101) != nullptr &&
        manager.findLocationById(101)->name == "Gerbang Utama" &&
        !manager.graph().hasLocation(999);
}

void recordResult(
    const char* name,
    bool passed,
    int& passedCount,
    int& failedCount
) {
    if (passed) {
        ++passedCount;
        std::cout << "PASS: " << name << '\n';
    } else {
        ++failedCount;
        std::cout << "FAIL: " << name << '\n';
    }
}

}

int main() {
    int passedCount = 0;
    int failedCount = 0;

    recordResult(
        "data proyek berhasil dimuat",
        testProjectLocationData(),
        passedCount,
        failedCount
    );
    recordResult(
        "spasi, baris kosong, dan komentar ditangani",
        testTrimAndIgnoreComments(),
        passedCount,
        failedCount
    );
    recordResult(
        "format tanpa pemisah ditolak",
        testRejectMissingSeparator(),
        passedCount,
        failedCount
    );
    recordResult(
        "format dengan pemisah berlebih ditolak",
        testRejectExtraSeparator(),
        passedCount,
        failedCount
    );
    recordResult(
        "ID nol ditolak",
        testRejectZeroId(),
        passedCount,
        failedCount
    );
    recordResult(
        "ID negatif ditolak",
        testRejectNegativeId(),
        passedCount,
        failedCount
    );
    recordResult(
        "ID duplikat ditolak",
        testRejectDuplicateId(),
        passedCount,
        failedCount
    );
    recordResult(
        "nama kosong ditolak",
        testRejectEmptyName(),
        passedCount,
        failedCount
    );
    recordResult(
        "data lama tetap utuh setelah pemuatan gagal",
        testInvalidLoadPreservesPreviousData(),
        passedCount,
        failedCount
    );
    recordResult(
        "Linear Search tidak membedakan kapital",
        testLinearSearchIgnoresCase(),
        passedCount,
        failedCount
    );
    recordResult(
        "Linear Search menangani nama yang tidak ditemukan",
        testLinearSearchNotFound(),
        passedCount,
        failedCount
    );
    recordResult(
        "Merge Sort menjaga ID dan urutan stabil",
        testMergeSortPreservesRecordsAndStability(),
        passedCount,
        failedCount
    );
    recordResult(
        "Merge Sort menangani daftar kosong dan satu elemen",
        testMergeSortEmptyAndSingleItem(),
        passedCount,
        failedCount
    );
    recordResult(
        "BFS memilih rute terpendek",
        testBfsFindsShortestRoute(),
        passedCount,
        failedCount
    );
    recordResult(
        "BFS menangani lokasi awal dan tujuan yang sama",
        testBfsSameStartAndDestination(),
        passedCount,
        failedCount
    );
    recordResult(
        "BFS menangani lokasi yang tidak terhubung",
        testBfsDisconnectedLocations(),
        passedCount,
        failedCount
    );
    recordResult(
        "BFS menolak ID lokasi yang tidak dikenal",
        testBfsRejectsUnknownLocation(),
        passedCount,
        failedCount
    );
    recordResult(
        "lokasi baru ditambahkan ke BST dan Graph",
        testCampusManagerAddsLocationToBothStructures(),
        passedCount,
        failedCount
    );
    recordResult(
        "lokasi dengan ID atau nama tidak valid ditolak",
        testCampusManagerRejectsInvalidLocation(),
        passedCount,
        failedCount
    );
    recordResult(
        "ID lokasi duplikat ditolak tanpa mengubah data",
        testCampusManagerRejectsDuplicateLocationId(),
        passedCount,
        failedCount
    );

    std::cout << "Hasil: " << passedCount << " lulus, "
              << failedCount << " gagal.\n";
    return failedCount == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}