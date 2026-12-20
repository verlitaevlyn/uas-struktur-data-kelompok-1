#include <algorithm>      // Menyediakan std::find dan std::reverse
#include <cctype>         // Menyediakan std::isspace, std::isdigit, std::tolower
#include <filesystem>     // Mengelola path file dan folder (C++17 std::filesystem)
#include <fstream>        // Membaca dan menulis file teks (std::ifstream / std::ofstream)
#include <iostream>       // Input/output standar di terminal (std::cin / std::cout)
#include <queue>          // Struktur data antrean (FIFO) untuk algoritma BFS
#include <string>         // Tipe data string dan manipulasi teks
#include <unordered_map>  // Hash map untuk akses cepat berdasarkan ID & adjacency list graph
#include <unordered_set>  // Himpunan unik untuk melacak simpul yang sudah dikunjungi (visited)
#include <vector>         // Array dinamis untuk daftar lokasi dan daftar tetangga simpul

namespace fs = std::filesystem;

// Merepresentasikan satu entitas gedung/lokasi kampus
struct Lokasi {
    int id;               // ID unik lokasi (bilangan bulat positif)
    std::string nama;     // Nama gedung/lokasi
};

// Kelas utama yang mengelola data lokasi, file penyimpanan, graf, dan algoritma
class TugasLokasiRute {
private:
    std::string filePath;                                // Lokasi file penyimpanan (misal: "data/lokasi.txt")
    std::vector<Lokasi> lokasiList;                      // Menyimpan daftar lokasi secara berurutan di memori
    std::unordered_map<int, Lokasi> lokasiById;          // Pencarian cepat objek Lokasi berdasarkan ID
    std::unordered_map<int, std::vector<int>> graph;     // Graph tak berarah (adjacency list): ID -> daftar ID tetangga

    // Menghapus spasi/whitespace berlebih di awal dan akhir string
    static std::string trim(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
            ++start;
        }
        size_t end = s.size();
        while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
            --end;
        }
        return s.substr(start, end - start);
    }

    // Mengubah seluruh karakter string menjadi huruf kecil agar perbandingan tidak case-sensitive
    static std::string toLower(const std::string& s) {
        std::string res = s;
        for (char& c : res) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return res;
    }

    // Memvalidasi bahwa string berisi angka bulat positif (> 0 dan muat di tipe int)
    static bool parsePositiveInt(const std::string& s, int& outVal) {
        if (s.empty()) return false;
        for (char c : s) {
            if (!std::isdigit(static_cast<unsigned char>(c))) return false;
        }
        try {
            long long val = std::stoll(s);
            if (val <= 0 || val > 2147483647LL) return false;
            outVal = static_cast<int>(val);
            return true;
        } catch (...) {
            return false;
        }
    }

    // Memasukkan lokasi baru ke vector, map ID, dan mendaftarkan simpulnya di graph
    void tambahLokasiInternal(int idVal, const std::string& namaVal) {
        Lokasi item{idVal, namaVal};
        lokasiList.push_back(item);
        lokasiById[idVal] = item;
        if (graph.find(idVal) == graph.end()) {
            graph[idVal] = {}; // Inisialisasi daftar tetangga kosong untuk simpul baru
        }
    }

    // Tahap Merge (penggabungan) pada Merge Sort: menggabungkan dua subarray terurut
    std::vector<Lokasi> merge(
        const std::vector<Lokasi>& kiri,
        const std::vector<Lokasi>& kanan,
        const std::string& kriteria
    ) const {
        std::vector<Lokasi> hasil;
        hasil.reserve(kiri.size() + kanan.size());

        size_t i = 0, j = 0;
        // Bandingkan elemen terdepan dari kiri dan kanan sesuai kriteria ("id" atau "nama")
        while (i < kiri.size() && j < kanan.size()) {
            bool ambilKiri = (kriteria == "id")
                                 ? (kiri[i].id <= kanan[j].id)
                                 : (toLower(kiri[i].nama) <= toLower(kanan[j].nama));
            if (ambilKiri) {
                hasil.push_back(kiri[i++]);
            } else {
                hasil.push_back(kanan[j++]);
            }
        }

        // Salin sisa elemen jika salah satu bagian sudah habis
        while (i < kiri.size()) hasil.push_back(kiri[i++]);
        while (j < kanan.size()) hasil.push_back(kanan[j++]);
        return hasil;
    }

public:
    // Konstruktor: menyimpan path file lalu langsung memuat data awal saat objek dibuat
    explicit TugasLokasiRute(const std::string& path = "data/lokasi.txt") : filePath(path) {
        muatLokasiAwal();
    }

    // Membaca data lokasi dari file teks dengan format "ID|Nama" dan memvalidasi tiap baris
    void muatLokasiAwal() {
        if (!fs::exists(filePath)) {
            std::cout << "Peringatan: File '" << filePath << "' tidak ditemukan. Memulai dengan daftar kosong.\n";
            return;
        }

        std::ifstream file(filePath);
        if (!file.is_open()) {
            std::cout << "Peringatan: Gagal membuka '" << filePath << "'.\n";
            return;
        }

        std::string baris;
        int noBaris = 0;
        while (std::getline(file, baris)) {
            ++noBaris;
            std::string teks = trim(baris);
            if (teks.empty()) continue; // Lewati baris kosong

            // Pastikan format tepat satu pemisah '|' (ID|Nama)
            size_t delim = teks.find('|');
            if (delim == std::string::npos || teks.find('|', delim + 1) != std::string::npos) {
                std::cout << "Baris " << noBaris << " dilewati (format harus ID|Nama): " << teks << "\n";
                continue;
            }

            std::string idStr = trim(teks.substr(0, delim));
            std::string namaStr = trim(teks.substr(delim + 1));

            int idVal = 0;
            if (!parsePositiveInt(idStr, idVal)) {
                std::cout << "Baris " << noBaris << " dilewati (ID harus bilangan bulat positif): " << teks << "\n";
                continue;
            }
            if (lokasiById.find(idVal) != lokasiById.end()) {
                std::cout << "Baris " << noBaris << " dilewati (ID duplikat " << idVal << "): " << teks << "\n";
                continue;
            }
            if (namaStr.empty()) {
                std::cout << "Baris " << noBaris << " dilewati (nama tidak boleh kosong): " << teks << "\n";
                continue;
            }

            tambahLokasiInternal(idVal, namaStr);
        }
    }

    // Menyimpan seluruh daftar lokasi saat ini ke file teks (format "ID|Nama")
    bool simpanLokasiKeFile(std::string& pesan) const {
        fs::path p(filePath);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path()); // Buat folder tujuan jika belum ada
        }
        std::ofstream out(filePath);
        if (!out.is_open()) {
            pesan = "Gagal menyimpan ke '" + filePath + "'.";
            return false;
        }
        for (const auto& lok : lokasiList) {
            out << lok.id << "|" << lok.nama << "\n";
        }
        pesan = "Daftar lokasi tersimpan ke '" + filePath + "'.";
        return true;
    }

    // Mengembalikan referensi daftar lokasi yang tersimpan di memori
    const std::vector<Lokasi>& getDaftarLokasi() const {
        return lokasiList;
    }

    // Merge Sort (Divide and Conquer) untuk mengurutkan daftar lokasi berdasarkan "nama" atau "id"
    std::vector<Lokasi> mergeSortLokasi(const std::vector<Lokasi>& items, const std::string& kriteria = "nama") const {
        if (items.size() <= 1) return items; // Base case: 0 atau 1 elemen sudah terurut
        size_t tengah = items.size() / 2;
        // Bagi data menjadi bagian kiri dan kanan
        std::vector<Lokasi> kiri(items.begin(), items.begin() + static_cast<long>(tengah));
        std::vector<Lokasi> kanan(items.begin() + static_cast<long>(tengah), items.end());
        // Urutkan masing-masing bagian secara rekursif lalu gabungkan
        return merge(mergeSortLokasi(kiri, kriteria), mergeSortLokasi(kanan, kriteria), kriteria);
    }

    // Linear Search: memeriksa lokasi satu per satu untuk mencocokkan kata kunci (case-insensitive & substring)
    std::vector<Lokasi> linearSearchByName(const std::string& kataKunci, std::string& pesan) const {
        if (lokasiList.empty()) {
            pesan = "Daftar lokasi kosong.";
            return {};
        }

        std::string query = toLower(trim(kataKunci));
        if (query.empty()) {
            pesan = "Kata kunci nama tidak boleh kosong.";
            return {};
        }

        std::vector<Lokasi> hasil;
        for (const auto& lok : lokasiList) {
            // Cek apakah kata kunci muncul sebagai bagian dari nama lokasi
            if (toLower(lok.nama).find(query) != std::string::npos) {
                hasil.push_back(lok);
            }
        }

        if (hasil.empty()) {
            pesan = "Tidak ada lokasi dengan nama mengandung '" + trim(kataKunci) + "'.";
            return {};
        }

        pesan = "Ditemukan " + std::to_string(hasil.size()) + " lokasi.";
        return hasil;
    }

    // Tambah lokasi baru setelah melewati validasi ID positif, keunikan ID, dan nama tidak kosong
    bool tambahLokasi(const std::string& idInput, const std::string& namaInput, std::string& pesan) {
        std::string idBersih = trim(idInput);
        std::string namaBersih = trim(namaInput);

        int idVal = 0;
        if (!parsePositiveInt(idBersih, idVal)) {
            pesan = "Gagal: ID harus berupa bilangan bulat positif (> 0).";
            return false;
        }
        if (lokasiById.find(idVal) != lokasiById.end()) {
            pesan = "Gagal: ID " + std::to_string(idVal) + " sudah digunakan.";
            return false;
        }
        if (namaBersih.empty()) {
            pesan = "Gagal: Nama lokasi tidak boleh kosong.";
            return false;
        }

        tambahLokasiInternal(idVal, namaBersih);
        pesan = "Lokasi ditambahkan: [" + std::to_string(idVal) + "] " + namaBersih;
        return true;
    }

    // Tambah jalur dua arah (undirected edge) antar dua gedung pada Graph
    bool tambahJalur(const std::string& idAsalInput, const std::string& idTujuanInput, std::string& pesan) {
        int asal = 0, tujuan = 0;
        if (!parsePositiveInt(trim(idAsalInput), asal) || !parsePositiveInt(trim(idTujuanInput), tujuan)) {
            pesan = "Gagal: ID asal dan tujuan harus berupa bilangan bulat positif.";
            return false;
        }
        if (lokasiById.find(asal) == lokasiById.end() || lokasiById.find(tujuan) == lokasiById.end()) {
            pesan = "Gagal: ID lokasi asal atau tujuan belum terdaftar.";
            return false;
        }
        if (asal == tujuan) {
            pesan = "Gagal: Jalur tidak boleh menuju lokasi yang sama (self-loop).";
            return false;
        }

        // Hubungkan asal -> tujuan dan tujuan -> asal (hindari duplikasi sisi)
        auto& adjAsal = graph[asal];
        if (std::find(adjAsal.begin(), adjAsal.end(), tujuan) == adjAsal.end()) {
            adjAsal.push_back(tujuan);
        }
        auto& adjTujuan = graph[tujuan];
        if (std::find(adjTujuan.begin(), adjTujuan.end(), asal) == adjTujuan.end()) {
            adjTujuan.push_back(asal);
        }

        pesan = "Jalur ditambahkan: [" + std::to_string(asal) + "] " + lokasiById[asal].nama +
                " <-> [" + std::to_string(tujuan) + "] " + lokasiById[tujuan].nama;
        return true;
    }

    // BFS (Breadth-First Search) + Queue untuk mencari rute dengan jumlah langkah paling sedikit
    bool bfsRuteTerpendek(
        const std::string& idAsalInput,
        const std::string& idTujuanInput,
        std::vector<Lokasi>& outRute,
        std::string& pesan
    ) const {
        outRute.clear();
        int asal = 0, tujuan = 0;
        if (!parsePositiveInt(trim(idAsalInput), asal) || !parsePositiveInt(trim(idTujuanInput), tujuan)) {
            pesan = "Gagal: ID asal dan tujuan harus berupa bilangan bulat positif.";
            return false;
        }
        if (lokasiById.find(asal) == lokasiById.end() || lokasiById.find(tujuan) == lokasiById.end()) {
            pesan = "Gagal: ID lokasi asal atau tujuan tidak ditemukan.";
            return false;
        }
        if (asal == tujuan) {
            outRute.push_back(lokasiById.at(asal));
            pesan = "Lokasi asal sama dengan tujuan (0 langkah).";
            return true;
        }

        std::unordered_set<int> visited;  // Menandai simpul yang sudah masuk antrean/dikunjungi
        std::unordered_map<int, int> parent; // Menyimpan simpul sebelumnya untuk merekonstruksi jalur
        std::queue<int> q;                // Antrean traversal BFS level demi level

        visited.insert(asal);
        parent[asal] = -1;
        q.push(asal);
        bool ketemu = false;

        while (!q.empty()) {
            int sekarang = q.front();
            q.pop();

            if (sekarang == tujuan) {
                ketemu = true;
                break; // Jalur pertama yang mencapai tujuan pada graf tak berbobot adalah yang terpendek
            }

            auto it = graph.find(sekarang);
            if (it != graph.end()) {
                for (int tetangga : it->second) {
                    if (visited.find(tetangga) == visited.end()) {
                        visited.insert(tetangga);
                        parent[tetangga] = sekarang;
                        q.push(tetangga);
                    }
                }
            }
        }

        if (!ketemu) {
            pesan = "Tidak ada rute yang menghubungkan lokasi asal ke tujuan.";
            return false;
        }

        // Susun ulang rute dari simpul tujuan mundur ke simpul asal, lalu balik urutannya
        std::vector<int> jalurId;
        for (int curr = tujuan; curr != -1; curr = parent[curr]) {
            jalurId.push_back(curr);
        }
        std::reverse(jalurId.begin(), jalurId.end());

        for (int id : jalurId) {
            outRute.push_back(lokasiById.at(id));
        }

        pesan = "Rute terpendek ditemukan (" + std::to_string(outRute.size() - 1) + " langkah).";
        return true;
    }
};

// Loop menu interaktif di terminal untuk menjalankan fitur-fitur aplikasi
void menuUtama(TugasLokasiRute& app) {
    while (true) {
        std::cout << "\n=== TUGAS JEM'S RICHES FELY (SI2512005) ===\n"
                  << "1. Tampilkan daftar lokasi terurut (Merge Sort)\n"
                  << "2. Cari lokasi berdasarkan nama (Linear Search)\n"
                  << "3. Tambah lokasi baru\n"
                  << "4. Tambah jalur penghubung (Graph)\n"
                  << "5. Cari rute terpendek antar gedung (BFS + Queue)\n"
                  << "6. Simpan daftar lokasi ke data/lokasi.txt\n"
                  << "0. Keluar\n"
                  << "Pilih menu: ";

        std::string pilih;
        if (!std::getline(std::cin, pilih)) break;

        std::string pesan;
        if (pilih == "1") {
            // Menu 1: Urutkan lokasi berdasarkan 'nama' (default) atau 'id' dengan Merge Sort
            std::cout << "Kriteria urut ('nama' / 'id'): ";
            std::string kriteria;
            std::getline(std::cin, kriteria);
            if (kriteria != "id") kriteria = "nama";

            auto terurut = app.mergeSortLokasi(app.getDaftarLokasi(), kriteria);
            if (terurut.empty()) {
                std::cout << "Daftar lokasi kosong.\n";
            } else {
                for (const auto& lok : terurut) {
                    std::cout << " - [" << lok.id << "] " << lok.nama << "\n";
                }
            }
        } else if (pilih == "2") {
            // Menu 2: Cari lokasi berdasarkan nama/kata kunci menggunakan Linear Search
            std::cout << "Masukkan nama/kata kunci lokasi: ";
            std::string nama;
            std::getline(std::cin, nama);
            auto hasil = app.linearSearchByName(nama, pesan);
            std::cout << pesan << "\n";
            for (const auto& lok : hasil) {
                std::cout << " - [" << lok.id << "] " << lok.nama << "\n";
            }
        } else if (pilih == "3") {
            // Menu 3: Tambah lokasi baru ke daftar dan graph
            std::cout << "Masukkan ID lokasi (> 0): ";
            std::string idStr, namaStr;
            std::getline(std::cin, idStr);
            std::cout << "Masukkan nama lokasi: ";
            std::getline(std::cin, namaStr);
            app.tambahLokasi(idStr, namaStr, pesan);
            std::cout << pesan << "\n";
        } else if (pilih == "4") {
            // Menu 4: Tambah jalur penghubung antar gedung pada graph
            std::cout << "Masukkan ID lokasi asal: ";
            std::string asalStr, tujuanStr;
            std::getline(std::cin, asalStr);
            std::cout << "Masukkan ID lokasi tujuan: ";
            std::getline(std::cin, tujuanStr);
            app.tambahJalur(asalStr, tujuanStr, pesan);
            std::cout << pesan << "\n";
        } else if (pilih == "5") {
            // Menu 5: Cari rute terpendek menggunakan BFS + Queue
            std::cout << "Masukkan ID gedung asal: ";
            std::string asalStr, tujuanStr;
            std::getline(std::cin, asalStr);
            std::cout << "Masukkan ID gedung tujuan: ";
            std::getline(std::cin, tujuanStr);
            std::vector<Lokasi> rute;
            if (app.bfsRuteTerpendek(asalStr, tujuanStr, rute, pesan)) {
                std::cout << pesan << "\n";
                for (size_t i = 0; i < rute.size(); ++i) {
                    std::cout << rute[i].nama << " (" << rute[i].id << ")";
                    if (i + 1 < rute.size()) std::cout << " -> ";
                }
                std::cout << "\n";
            } else {
                std::cout << pesan << "\n";
            }
        } else if (pilih == "6") {
            // Menu 6: Simpan daftar lokasi ke file
            app.simpanLokasiKeFile(pesan);
            std::cout << pesan << "\n";
        } else if (pilih == "0") {
            // Menu 0: Keluar dari program
            std::cout << "Keluar.\n";
            break;
        } else {
            std::cout << "Pilihan tidak valid.\n";
        }
    }
}

// Titik masuk program: menyiapkan folder/file awal lalu menjalankan aplikasi
int main() {
    fs::create_directories("data");
    std::string pathFile = "data/lokasi.txt";

    // Buat data awal (seed) jika file lokasi.txt belum tersedia
    if (!fs::exists(pathFile)) {
        std::ofstream seed(pathFile);
        seed << "101|Gerbang Utama\n"
             << "102|Rektorat\n"
             << "103|Perpustakaan\n"
             << "104|FIKOM\n"
             << "105|Laboratorium Komputer\n";
    }

    TugasLokasiRute app(pathFile);
    menuUtama(app);
    return 0;
}