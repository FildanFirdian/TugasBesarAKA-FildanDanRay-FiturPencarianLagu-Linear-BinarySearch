# Pencarian Lagu pada Dataset Spotify Menggunakan Algoritma Linear Search dan Binary Search

## Anggota Kelompok

| Nama Lengkap | NIM |
| ----- | ----- |
| Ray Prastyo Andhyka Putra | 103022530027 |
| Fildan Firdian Syahputra | 103022500051 |

## Deskripsi Studi Kasus

Studi kasus yang dipilih adalah fitur pencarian lagu pada aplikasi musik menggunakan dataset **Spotify Tracks** (`dataset.csv`). Aplikasi ini memungkinkan pengguna mencari lagu berdasarkan nama lagu (`track_name`) dari kumpulan data yang berisi **113.999 lagu** (sekitar 114.000 lagu).

Permasalahan yang diangkat adalah bagaimana pengguna dapat menemukan lagu yang ingin dicari secara cepat dan tepat di antara banyaknya data lagu yang tersedia. Apabila jumlah data lagu semakin besar, proses pencarian dapat membutuhkan waktu lebih lama, terutama jika aplikasi harus memeriksa data satu per satu.

Oleh karena itu, dibangun sebuah aplikasi desktop sederhana yang menyediakan dua metode pencarian, yaitu **Linear Search** dan **Binary Search**. Pengguna dapat memilih metode pencarian melalui aplikasi untuk mengetahui perbedaan waktu eksekusi (`µs`) dan jumlah perbandingan (langkah pencarian) dari masing-masing algoritma.

## Deskripsi Algoritma yang Dipilih

### A. Linear Search (Pencarian Linear)

Linear Search merupakan algoritma pencarian yang bekerja dengan memeriksa data satu per satu mulai dari elemen pertama hingga menemukan data yang sesuai dengan nilai yang dicari atau sampai seluruh data selesai diperiksa.

Pada aplikasi pencarian lagu Spotify, Linear Search digunakan untuk mencari nama lagu berdasarkan kolom `track_name`. Ketika pengguna memasukkan judul lagu, sistem akan membandingkan judul tersebut dengan setiap nama lagu yang terdapat dalam dataset sampai lagu yang sesuai ditemukan.

* **Relevansi dengan studi kasus:** Linear Search dapat digunakan langsung pada data tanpa harus melakukan pengurutan terlebih dahulu. Hal tersebut membuat Linear Search cocok sebagai algoritma pembanding maupun untuk pencarian sederhana ketika data belum terurut atau jumlah data relatif sedikit.

### B. Binary Search (Pencarian Biner)

Binary Search merupakan algoritma pencarian yang bekerja dengan membagi ruang pencarian menjadi dua bagian secara berulang. Algoritma ini membandingkan nilai yang dicari dengan elemen tengah data:

* Jika nilai yang dicari lebih kecil, pencarian dilanjutkan ke bagian kiri.
* Jika nilai yang dicari lebih besar, pencarian dilanjutkan ke bagian kanan.

Proses tersebut dilakukan sampai data ditemukan atau ruang pencarian sudah tidak tersedia. Pada aplikasi ini, sebelum Binary Search dijalankan, data lagu harus diurutkan terlebih dahulu berdasarkan `track_name` agar algoritma dapat bekerja dengan benar.

* **Relevansi dengan studi kasus:** Karena dataset Spotify memiliki jumlah data yang besar (~114.000 lagu), Binary Search membuat proses pencarian jauh lebih cepat karena tidak perlu memeriksa seluruh data satu per satu.

### C. Merge Sort (Algoritma Pendukung)

Merge Sort merupakan algoritma pengurutan berbasis pendekatan *Divide and Conquer*. Dalam proyek ini, Merge Sort digunakan untuk mengurutkan dataset Spotify berdasarkan atribut `track_name` sebelum Binary Search dijalankan (tanpa menggunakan fungsi *sorting* bawaan).

Cara kerjanya:

1. Dataset dibagi menjadi dua bagian.
2. Setiap bagian dibagi kembali sampai mencapai bagian terkecil (1 elemen).
3. Bagian-bagian tersebut diurutkan dan digabungkan kembali hingga menghasilkan dataset yang terurut.

* **Alasan Pemilihan:** Kedua algoritma pencarian memiliki karakteristik yang berbeda sehingga cocok untuk dibandingkan. Linear Search bekerja langsung tanpa *sorting*, Binary Search melakukan pencarian dengan lebih sedikit perbandingan setelah data terurut, dan Merge Sort dipilih untuk menyiapkan data bagi Binary Search karena memiliki kompleksitas waktu yang konsisten.

## Instalasi dan Cara Menjalankan Aplikasi

### Persyaratan Sistem

* Windows 10 atau Windows 11
* Visual Studio Code atau Terminal (Command Prompt / PowerShell)
* CMake
* Ninja Build
* Qt 6.12.1
* MinGW 15.1.0 (dari Qt)
* Dataset dalam format CSV (`dataset.csv`)

### Struktur Direktori

```text
project/
├── dataset/
│   └── dataset.csv
├── results/
│   └── benchmark.csv
├── src/
│   ├── Benchmark.cpp / .h
│   ├── BinarySearch.cpp / .h
│   ├── Dataset.cpp / .h
│   ├── LinearSearch.cpp / .h
│   ├── Mergesort.cpp / .h
│   ├── SearchStrategy.h
│   ├── Song.cpp / .h
│   └── main.cpp
├── tampilan/
│   ├── build/
│   ├── build-gui.bat
│   ├── main.cpp
│   ├── MainWindow.cpp / .h
│   └── RuntimeChart.cpp / .h
├── CMakeLists.txt
└── README.md
```

### Menyiapkan Dataset

1. Unduh dataset dari [Kaggle - Spotify Tracks Dataset](https://www.kaggle.com/datasets/maharshipandya/-spotify-tracks-dataset).
2. Pastikan file dataset diberi nama `dataset.csv`.
3. Letakkan file tersebut ke dalam folder `dataset/`.

### Menjalankan Aplikasi secara Lokal

Buka terminal pada folder proyek, lalu jalankan perintah berikut:

1. **Atur PATH** agar aplikasi dapat menemukan library Qt dan MinGW:

   ```bat
   set "PATH=C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;%PATH%"
   ```

2. **Jalankan aplikasi:**

   ```bat
   tampilan\build\SpotifyTrackSearchGUI.exe
   ```

### Panduan Penggunaan Aplikasi

* **Fitur Pencarian Lagu:**
  1. Pastikan status dataset menunjukkan bahwa dataset berhasil dimuat (`113999 lagu dimuat • dataset.csv`).
  2. Masukkan judul lagu pada kolom pencarian.
  3. Pilih algoritma **Linear Search** atau **Binary Search**.
  4. Klik tombol **Cari Lagu**.
  5. Aplikasi akan menampilkan informasi lagu (judul, album, artis), jumlah perbandingan, waktu pencarian, dan waktu *sorting*.

* **Fitur Benchmark dan Grafik:**
  1. Buka tab **Benchmark & Grafik**.
  2. Pilih pengujian seluruh ukuran standar atau ukuran input khusus.
  3. Klik **Jalankan Benchmark**.
  4. Hasil pengujian akan ditampilkan pada tabel dan divisualisasikan pada bagian grafik.
  5. Hasil benchmark otomatis disimpan di `results/benchmark.csv`, dan grafik dapat diekspor dalam format PNG.

## Screenshot Aplikasi

### 1. Tampilan Pencarian Lagu

![Tampilan Pencarian Lagu](./images/Screenshot%202026-12-25%20184848.png)

*(Pastikan path di atas sesuai dengan lokasi file gambar di repositorimu)*

Tampilan utama aplikasi menyediakan fitur pencarian lagu, tempat pengguna dapat memasukkan judul lagu dan memilih algoritma pencarian. Status di bagian atas menunjukkan apakah file CSV berhasil dimuat. Hasil pencarian menampilkan informasi judul lagu, album, artis, jumlah perbandingan, serta waktu eksekusi algoritma (contoh pada gambar: mencari lagu `"Moon"` dengan Linear Search membutuhkan `23.411` perbandingan dan waktu `878.200 µs`).

### 2. Tampilan Benchmark & Grafik

![Tampilan Benchmark dan Grafik](./images/Screenshot%202026-12-25%20185724.png)

*(Pastikan path di atas sesuai dengan lokasi file gambar di repositorimu)*

Halaman benchmark digunakan untuk menguji performa Linear Search dan Binary Search pada beberapa ukuran dataset. Hasil pengujian ditampilkan dalam bentuk tabel yang mencakup jumlah perbandingan, waktu *sorting*, waktu pencarian, serta total waktu (*sorting* + 1 kali pencarian).

## Grafik Perbandingan Running Time

*(Pastikan ketiga gambar grafik hasil ekspor PNG sudah diletakkan di folder yang sesuai)*

### Best Case

![Grafik Running Time - Best Case](./images/grafik_best_case.png)

### Average Case

![Grafik Running Time - Average Case](./images/grafik_average_case.png)

### Worst Case

![Grafik Running Time - Worst Case](./images/grafik_worst_case.png)

## Tabel Kelas Kompleksitas Algoritma

| Algoritma | Best Case | Average Case | Worst Case | Space Complexity | Prasyarat Data |
| ----- | ----- | ----- | ----- | ----- | ----- |
| **Linear Search** | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ | Tidak perlu terurut |
| **Binary Search** | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ *(iteratif)* | Harus terurut |
| **Merge Sort** *(pendukung)* | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | — |

## Analisis Perbandingan Algoritma

1. **Kesesuaian Hasil Empiris dengan Teori**
   * **Linear Search ($O(n)$):** Pada skenario *Average Case* dan *Worst Case*, waktu eksekusi dan jumlah perbandingan meningkat secara proporsional mengikuti pertumbuhan ukuran dataset ($n$). Saat $n$ bertambah besar hingga $114.000$ lagu, waktu pencarian melonjak signifikan dibanding ukuran dataset kecil ($100$–$10.000$). Contoh pada pengujian $n = 10.000$, *Average Case* membutuhkan rata-rata `4924.53` perbandingan (`90.167 µs`), sedangkan *Worst Case* membutuhkan `10000.00` perbandingan (`180.398 µs`).
   * **Binary Search ($O(\log n)$):** Pertumbuhan waktu eksekusi dan jumlah perbandingan sangat lambat meskipun ukuran dataset naik ratusan kali lipat (pada $n = 5.000$, *Worst Case* hanya membutuhkan `24.00` perbandingan dengan waktu `1.975 µs`). Secara visual pada grafik gabungan, garis Binary Search terlihat hampir mendatar di dekat nol karena selisih waktu yang sangat kecil dibandingkan Linear Search.
   * **Best Case ($O(1)$):** Pada skenario terbaik, baik Linear Search maupun Binary Search sama-sama menemukan data dalam `1.00` perbandingan, sehingga waktu eksekusinya berada di rentang sub-mikrodetik (di bawah $0.5\text{ µs}$).

2. **Trade-off Waktu Sorting (Merge Sort)**
   * Meskipun waktu pencarian Binary Search jauh lebih cepat, proses persiapan datanya menggunakan Merge Sort membutuhkan waktu tambahan yang cukup besar (dari tabel pengujian terlihat waktu *sorting* sebesar `25402.200 µs` untuk $n = 5.000$ dan `57383.100 µs` untuk $n = 10.000$).
   * Oleh karena itu, **Linear Search** lebih efisien jika hanya dilakukan **satu kali pencarian** pada data yang belum terurut. Sebaliknya, **Binary Search** jauh lebih unggul untuk aplikasi musik di dunia nyata karena proses *sorting* cukup dilakukan sekali di awal, sementara pencarian lagu akan dilakukan berulang kali oleh pengguna.

## Referensi

1. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to Algorithms* (4th ed.). MIT Press.
2. Pandya, M. *Spotify Tracks Dataset*. Kaggle. Diakses dari https://www.kaggle.com/datasets/maharshipandya/-spotify-tracks-dataset
3. Qt Documentation. *Qt 6.12 Reference Documentation*. Diakses dari https://doc.qt.io/