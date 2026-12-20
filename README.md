# Sistem Navigasi Gedung Kampus (Kelompok 01)

Aplikasi CLI berbasis C++ untuk mencari lokasi gedung dan rute terpendek di lingkungan kampus dengan mengintegrasikan **Graph**, **Queue (Linked List)**, dan **Binary Search Tree (BST)**. Proyek ini disusun untuk UAS mata kuliah **Struktur Data (SI23110)**, Prodi S1 Sistem Informasi, Universitas Mega Buana Palopo.

## Identitas Kelompok
- Kelompok: Kelompok 01
- Mata Kuliah: Struktur Data (SI23110)

## Daftar Anggota dan Kontribusi
| Anggota | Tugas teknis dan hasil kerja | Tugas laporan/presentasi |
|---|---|---|
| **Verlita Tri Evelyn (SI2512015)** | Membuat repository dan struktur folder; mengundang anggota sebagai collaborator dengan izin Write; menyepakati format data dan antarmuka modul; membuat `src/main.cpp`, menu CLI, dan pemuatan data; mengintegrasikan modul serta memastikan aplikasi dapat dikompilasi. | Halaman awal dan Bab I; mengoordinasikan penggabungan hasil. |
| **Nurianti Sine (SI2512010)** | Mengimplementasikan Queue linked list sendiri di `include/queue.h` dan `src/queue.cpp`, termasuk `enqueue`, `dequeue`, `peek`, dan `isEmpty`; menangani kondisi Queue kosong dan menjelaskan kompleksitas operasinya. | Teori Queue/ADT, diagram Queue, dan penjelasan implementasinya. |
| **Muh Farid Alfarizi Hasby (SI2512002)** | Mengimplementasikan Graph adjacency list dan BST indeks ID; menangani operasi lokasi/jalur; memastikan indeks BST dan simpul Graph tetap sinkron saat lokasi ditambah atau dihapus; menetapkan antarmuka modul bersama Anggota 1 dan 4. | Teori Graph/BST, alasan pemilihan struktur data, dan diagram struktur. |
| **Jem’s Riches Fely (SI2512005)** | Mengimplementasikan BFS untuk rute terpendek dengan memakai Graph dan Queue; membuat Linear Search berdasarkan nama dan Merge Sort untuk daftar lokasi; menganalisis kompleksitas waktu/ruang dan membandingkan alternatif. | Teori searching/sorting, pseudocode, serta analisis kompleksitas dan perbandingan. |
| **Agung Andi Panguriseng (SI2512013)** | Membuat validasi input; menyiapkan dan menjalankan minimal 10 skenario uji, termasuk kondisi batas dan input tidak valid; mencatat hasil aktual dan bukti pengujian. | Bab IV bagian pengujian/evaluasi, Bab V, daftar pustaka, lampiran, dan penyusunan bahan presentasi. |

Setiap anggota menulis dan meninjau bagian laporan yang sesuai dengan modulnya. Semua anggota wajib memahami keseluruhan proyek, ikut presentasi dan tanya jawab, serta melaporkan penggunaan sumber eksternal atau AI secara transparan. Hasil pengujian hanya boleh diberi status lulus setelah benar-benar dijalankan.

## Alur Kontribusi GitHub
1. Pemilik repository mengundang semua anggota sebagai collaborator dengan izin **Write**. Repository public saja tidak otomatis memberi izin untuk push.
2. Setiap anggota mengatur nama/email Git sesuai akun GitHub sendiri, lalu mengerjakan tugas pada branch masing-masing.
3. Buat commit bermakna atas pekerjaan sendiri, push branch, lalu ajukan pull request ke `main`. Contoh:

   ```bash
   git switch -c feature/queue
   git add include/queue.h src/queue.cpp
   git commit -m "feat(queue): implement linked-list queue"
   git push -u origin feature/queue
   ```

4. Tinjau dan gabungkan pull request dengan tetap menjaga atribusi. Jika tidak mendapat akses Write, gunakan fork dan pull request. Jangan berbagi akun atau membuat commit atas nama orang lain.

## Fitur Aplikasi
- Menampilkan daftar lokasi kampus
- Mencari lokasi berdasarkan ID (BST) atau nama
- Mencari rute terpendek antar gedung (BFS)
- Mengurutkan lokasi berdasarkan nama (Merge Sort)
- Menambah lokasi baru dan jalur penghubung
- Validasi input tidak valid dan kondisi batas

Status saat ini: CLI memuat dan menampilkan data lokasi, mencari lokasi berdasarkan ID (BST) atau nama (Linear Search), mencari rute terpendek pada Graph tidak berbobot menggunakan Queue, mengurutkan lokasi berdasarkan nama (Merge Sort), serta menambahkan lokasi dan jalur dari menu. Lokasi dan jalur yang ditambahkan hanya berlaku selama sesi berjalan dan belum disimpan ke file. Penghapusan lokasi belum tersedia melalui menu.

Data awal disimpan di `data/lokasi.txt`, satu lokasi per baris dengan format `ID|Nama`, misalnya `101|Gerbang Utama`. ID harus positif dan unik, nama tidak boleh kosong, dan karakter `|` tidak boleh digunakan dalam nama.

## Struktur Data & Algoritma
- **Struktur Data:** Queue (Linked List), Graph (Adjacency List), Binary Search Tree (BST)
- **Algoritma:** BFS untuk rute, pencarian ID menggunakan BST, Linear Search untuk nama, dan Merge Sort untuk pengurutan.

### Analisis Kompleksitas

Misalkan `V` adalah jumlah lokasi, `E` jumlah jalur, dan `n` jumlah lokasi yang dicari atau diurutkan. Analisis string menganggap panjang nama dibatasi.

| Algoritma | Waktu terbaik | Waktu rata-rata | Waktu terburuk | Ruang tambahan |
|---|---:|---:|---:|---:|
| BFS pada adjacency list | O(1) untuk lokasi awal sama dengan tujuan | O(V + E) | O(V + E) | O(V) |
| Linear Search nama | O(1) | O(n) | O(n) | O(1), di luar string sementara |
| Merge Sort lokasi | O(n log n) | O(n log n) | O(n log n) | O(n) |

BFS menggunakan `visited`, `parent`, dan Queue untuk mencatat simpul yang telah ditemukan dan membangun kembali rute. Penyimpanan Graph sendiri membutuhkan O(V + E), terpisah dari ruang tambahan BFS. Linear Search membandingkan nama satu per satu; pada implementasi ini perbandingan tidak membedakan huruf besar/kecil. Merge Sort memakai buffer tambahan dan mempertahankan ID pada setiap `Location` saat mengurutkan berdasarkan nama.

### Perbandingan Alternatif

- **BFS dan Dijkstra:** BFS menemukan rute dengan jumlah sisi paling sedikit pada Graph tidak berbobot. Jika jalur memiliki bobot atau biaya, gunakan Dijkstra (untuk bobot nonnegatif).
- **Linear Search dan Binary Search:** Linear Search tidak mensyaratkan data terurut dan cocok untuk daftar kecil atau pencarian sesekali. Binary Search membutuhkan data terurut; pencariannya O(log n), tetapi mengurutkan daftar terlebih dahulu membutuhkan O(n log n).
- **Merge Sort dan Insertion Sort:** Merge Sort memberikan waktu O(n log n) pada semua kasus dengan ruang tambahan O(n). Insertion Sort menggunakan ruang O(1), sederhana untuk daftar kecil atau hampir terurut, tetapi waktu rata-rata dan terburuknya O(n²).

## Skenario dan Hasil Pengujian

Jalankan skenario otomatis dari direktori utama repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/test_scenarios.cpp src/algoritma.cpp src/data_loader.cpp src/graph.cpp src/queue.cpp src/bst.cpp src/campus_manager.cpp -o scenario-tests
./scenario-tests
```

Di PowerShell Windows, jalankan hasil kompilasi dengan `.\scenario-tests.exe`. Jangan masukkan executable hasil tes ke commit.

| No. | Skenario | Hasil aktual |
|---:|---|---|
| 1 | Memuat data lokasi proyek | Lulus |
| 2 | Menangani spasi, baris kosong, dan komentar | Lulus |
| 3 | Menolak record tanpa pemisah `|` | Lulus |
| 4 | Menolak record dengan pemisah `|` berlebih | Lulus |
| 5 | Menolak ID nol | Lulus |
| 6 | Menolak ID negatif | Lulus |
| 7 | Menolak ID duplikat | Lulus |
| 8 | Menolak nama lokasi kosong | Lulus |
| 9 | Mempertahankan data lama jika pemuatan gagal | Lulus |
| 10 | Linear Search tidak membedakan kapital | Lulus |
| 11 | Linear Search menangani nama yang tidak ditemukan | Lulus |
| 12 | Merge Sort menjaga ID dan kestabilan urutan | Lulus |
| 13 | Merge Sort menangani daftar kosong dan satu elemen | Lulus |
| 14 | BFS memilih rute terpendek | Lulus |
| 15 | BFS menangani lokasi awal sama dengan tujuan | Lulus |
| 16 | BFS menangani lokasi yang tidak terhubung | Lulus |
| 17 | BFS menolak ID lokasi yang tidak dikenal | Lulus |
| 18 | Lokasi baru ditambahkan ke BST dan Graph | Lulus |
| 19 | Lokasi dengan ID atau nama tidak valid ditolak | Lulus |
| 20 | ID lokasi duplikat ditolak tanpa mengubah data | Lulus |

Hasil eksekusi otomatis: **20 lulus, 0 gagal**. Smoke test CLI tambahan juga mencakup input menu nonangka/tidak tersedia, ID nol/tidak dikenal, nama tidak ditemukan, jalur ke lokasi yang sama/tidak dikenal, jalur duplikat, serta rute BFS setelah jalur valid ditambahkan. Jalankan kembali tes setelah perubahan kode; hasil pada tabel ini harus sesuai dengan hasil aktual.

## Persyaratan Perangkat Lunak
- Compiler C++ (misalnya `g++` / MinGW / MSYS2 UCRT64)
- Git

## Cara Kompilasi dan Menjalankan
Jalankan perintah dari direktori utama repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/algoritma.cpp src/data_loader.cpp src/graph.cpp src/queue.cpp src/bst.cpp src/campus_manager.cpp -o navigasi_kampus
./navigasi_kampus
```

Di PowerShell Windows, gunakan path dan executable berikut:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src\main.cpp src\algoritma.cpp src\data_loader.cpp src\graph.cpp src\queue.cpp src\bst.cpp src\campus_manager.cpp -o navigasi_kampus.exe
.\navigasi_kampus.exe
```

## Dokumen Pengumpulan

Draf laporan Word yang masih perlu ditinjau tersedia di [docs/Laporan_Proyek.docx](docs/Laporan_Proyek.docx). Isi bagian bertanda `[ISI]`, tambahkan screenshot asli, verifikasi kontribusi dan referensi, lalu ekspor versi final ke PDF sesuai modul. Bahan presentasi dan screenshot aplikasi belum disertakan dalam repository ini.
Di VS Code, pilih konfigurasi **Run Navigasi Kampus** pada menu **Run and Debug**, lalu tekan `F5`. Gunakan `Ctrl+Shift+B` jika hanya ingin mengompilasi. Konfigurasi ini memakai compiler MSYS2 UCRT64 di `C:\msys64\ucrt64\bin`.

Di PowerShell Windows, jalankan hasil kompilasi dengan:

```powershell
.\navigasi_kampus.exe
```
