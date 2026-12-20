
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

// DATA LOKASI

vector<string> lokasi = {
    "Gerbang",
    "Perpustakaan",
    "Kantin",
    "Laboratorium",
    "Aula",
    "Parkiran"
};

string hurufKecil(string teks) {
    for (char &c : teks) {
        c = tolower(static_cast<unsigned char>(c));
    }
    return teks;
}

// 1. BFS - MENCARI RUTE TERPENDEK

void BFS() {
    vector<vector<int>> graph(6);

    graph[0] = {1, 2};
    graph[1] = {0, 3, 4};
    graph[2] = {0, 5};
    graph[3] = {1};
    graph[4] = {1};
    graph[5] = {2};

    cout << "\n===== DAFTAR LOKASI =====\n";

    for (int i = 0; i < lokasi.size(); i++) {
        cout << char('A' + i) << ". " << lokasi[i] << endl;
    }

    char awal, tujuan;

    cout << "\nMasukkan kode lokasi awal: ";
    cin >> awal;

    cout << "Masukkan kode lokasi tujuan: ";
    cin >> tujuan;

    awal = toupper(static_cast<unsigned char>(awal));
    tujuan = toupper(static_cast<unsigned char>(tujuan));

    if (awal < 'A' || awal > 'F' ||
        tujuan < 'A' || tujuan > 'F') {
        cout << "Kode lokasi tidak valid!\n";
        return;
    }

    int start = awal - 'A';
    int finish = tujuan - 'A';

    vector<bool> visited(6, false);
    vector<int> parent(6, -1);

    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int sekarang = q.front();
        q.pop();

        if (sekarang == finish) {
            break;
        }

        for (int tetangga : graph[sekarang]) {
            if (!visited[tetangga]) {
                visited[tetangga] = true;
                parent[tetangga] = sekarang;
                q.push(tetangga);
            }
        }
    }

    if (!visited[finish]) {
        cout << "Rute tidak ditemukan!\n";
        return;
    }

    vector<int> rute;

    for (int v = finish; v != -1; v = parent[v]) {
        rute.push_back(v);
    }

    reverse(rute.begin(), rute.end());

    cout << "\nRute terpendek:\n";

    for (int i = 0; i < rute.size(); i++) {
        cout << lokasi[rute[i]];

        if (i < rute.size() - 1) {
            cout << " -> ";
        }
    }

    cout << "\nJumlah sisi: " << rute.size() - 1 << endl;
}

// 2. LINEAR SEARCH

void linearSearch() {
    string cari;
    bool ditemukan = false;

    cout << "\n===== LINEAR SEARCH =====\n";
    cout << "Masukkan nama lokasi: ";
    getline(cin, cari);

    for (int i = 0; i < lokasi.size(); i++) {
        if (hurufKecil(lokasi[i]) == hurufKecil(cari)) {
            cout << "\nLokasi ditemukan!\n";
            cout << "Nama: " << lokasi[i] << endl;
            cout << "Indeks: " << i << endl;
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        cout << "Lokasi tidak ditemukan!\n";
    }
}

// 3. BINARY SEARCH

void binarySearch() {
    vector<string> data = lokasi;

    sort(data.begin(), data.end(),
        [](string a, string b) {
            return hurufKecil(a) < hurufKecil(b);
        });

    string cari;

    cout << "\n===== BINARY SEARCH =====\n";
    cout << "Masukkan nama lokasi: ";
    getline(cin, cari);

    int kiri = 0;
    int kanan = data.size() - 1;
    int hasil = -1;

    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;

        string nilai = hurufKecil(data[tengah]);
        string target = hurufKecil(cari);

        if (nilai == target) {
            hasil = tengah;
            break;
        } else if (nilai < target) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    if (hasil != -1) {
        cout << "Lokasi ditemukan: " << data[hasil] << endl;
        cout << "Indeks data terurut: " << hasil << endl;
    } else {
        cout << "Lokasi tidak ditemukan!\n";
    }
}

// 4. MERGE SORT

void merge(vector<string>& data, int kiri,
           int tengah, int kanan) {

    vector<string> L, R;

    for (int i = kiri; i <= tengah; i++) {
        L.push_back(data[i]);
    }

    for (int i = tengah + 1; i <= kanan; i++) {
        R.push_back(data[i]);
    }

    int i = 0, j = 0, k = kiri;

    while (i < L.size() && j < R.size()) {
        if (hurufKecil(L[i]) <= hurufKecil(R[j])) {
            data[k++] = L[i++];
        } else {
            data[k++] = R[j++];
        }
    }

    while (i < L.size()) {
        data[k++] = L[i++];
    }

    while (j < R.size()) {
        data[k++] = R[j++];
    }
}

void mergeSort(vector<string>& data, int kiri, int kanan) {
    if (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;

        mergeSort(data, kiri, tengah);
        mergeSort(data, tengah + 1, kanan);

        merge(data, kiri, tengah, kanan);
    }
}

void jalankanMergeSort() {
    vector<string> data = lokasi;

    cout << "\n===== MERGE SORT =====\n";

    cout << "Sebelum diurutkan:\n";

    for (string nama : data) {
        cout << nama << endl;
    }

    mergeSort(data, 0, data.size() - 1);

    cout << "\nSetelah diurutkan A-Z:\n";

    for (string nama : data) {
        cout << nama << endl;
    }
}

// 5. INSERTION SORT

void insertionSort(vector<string>& data) {
    for (int i = 1; i < data.size(); i++) {
        string key = data[i];
        int j = i - 1;

        while (j >= 0 &&
            hurufKecil(data[j]) > hurufKecil(key)) {
            data[j + 1] = data[j];
            j--;
        }

        data[j + 1] = key;
    }
}

void jalankanInsertionSort() {
    vector<string> data = lokasi;

    insertionSort(data);

    cout << "\n===== INSERTION SORT =====\n";

    for (string nama : data) {
        cout << nama << endl;
    }
}

// 6. ANALISIS BIG-O

void analisisBigO() {
    cout << "\n========== ANALISIS BIG-O ==========\n";

    cout << "\n1. BFS";
    cout << "\nWaktu : O(V + E)";
    cout << "\nRuang tambahan : O(V)";
    cout << "\nPenyimpanan Graph : O(V + E)\n";

    cout << "\n2. Linear Search";
    cout << "\nBest : O(1)";
    cout << "\nAverage : O(n)";
    cout << "\nWorst : O(n)";
    cout << "\nRuang : O(1)\n";

    cout << "\n3. Binary Search";
    cout << "\nBest : O(1)";
    cout << "\nAverage : O(log n)";
    cout << "\nWorst : O(log n)";
    cout << "\nRuang : O(1)";
    cout << "\nCatatan: data harus terurut.\n";

    cout << "\n4. Merge Sort";
    cout << "\nBest : O(n log n)";
    cout << "\nAverage : O(n log n)";
    cout << "\nWorst : O(n log n)";
    cout << "\nRuang : O(n)\n";

    cout << "\n5. Insertion Sort";
    cout << "\nBest : O(n)";
    cout << "\nAverage : O(n^2)";
    cout << "\nWorst : O(n^2)";
    cout << "\nRuang : O(1)\n";

    cout << "\n========== PERBANDINGAN ==========\n";

    cout << "\nBFS:";
    cout << "\nMencari rute terpendek pada graf tidak berbobot.\n";

    cout << "\nLinear Search:";
    cout << "\nMencari nama satu per satu tanpa mengurutkan data.\n";

    cout << "\nBinary Search:";
    cout << "\nLebih cepat, tetapi data harus terurut.\n";

    cout << "\nMerge Sort:";
    cout << "\nEfisien untuk mengurutkan data besar.\n";

    cout << "\nInsertion Sort:";
    cout << "\nSederhana dan cocok untuk data kecil.\n";

    cout << "\nAlternatif BFS:";
    cout << "\nDijkstra digunakan untuk graf berbobot.\n";
}

// PROGRAM UTAMA

int main() {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "       PROGRAM ALGORITMA C++\n";
        cout << "====================================\n";

        cout << "1. BFS - Rute Terpendek\n";
        cout << "2. Linear Search - Cari Lokasi\n";
        cout << "3. Binary Search - Cari Lokasi\n";
        cout << "4. Merge Sort - Urutkan Lokasi\n";
        cout << "5. Insertion Sort - Urutkan Lokasi\n";
        cout << "6. Analisis Big-O dan Perbandingan\n";
        cout << "0. Keluar\n";

        cout << "====================================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cout << "Input harus berupa angka!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1:
                BFS();
                break;

            case 2:
                linearSearch();
                break;

            case 3:
                binarySearch();
                break;

            case 4:
                jalankanMergeSort();
                break;

            case 5:
                jalankanInsertionSort();
                break;

            case 6:
                analisisBigO();
                break;

            case 0:
                cout << "Program selesai. Terima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    return 0;
}
