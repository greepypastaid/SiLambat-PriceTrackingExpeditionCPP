// Include standard input-output streams
#include <iostream>  
// Include vector library for using dynamic array
#include <vector> // graf
// Include stack library for using stack data structure
#include <stack>  // simpan rutee
// Include iomanip library for manipulating input/output
#include <iomanip> 
// Include fstream for file handling
#include <fstream>   
// Include sstream for string stream operations
#include <sstream> 
// Include ctime for time functions
#include <ctime> 
// Include conio.h for console input/output
#include <conio.h>  
// Include cstdlib for general purpose functions
#include <cstdlib>   
// Include chrono for date/time functions
#include <chrono> 
// Include map for using map containers
#include <map> 
// Include set for using set containers
#include <set> 
// Include limits to use numeric limits
#include <limits> 

using namespace std;

// Definisi struktur untuk edge dalam graph
struct Edge {
    string to;       // Nama node tujuan
    float jarakKota; // Jarak ke node tujuan
};

// Definisi struktur untuk node dalam linked list
struct Node {
    string resi; // Nomor resi pengiriman
    string namaKirim, alamatKirim, hpKirim, namaTujuan, alamatTujuan, kotaTujuan, hpTujuan, namaBarang, jenisBarang, jenisJasa, statusKirim;
    float beratBarang, biayaKirim; 
    int itemID;              // ID item pengiriman
    time_t waktuKirim;       // Waktu kirim
    float estimasiKirim;     // Estimasi waktu kirim
    Node* next;              // Pointer ke node berikutnya
};

// Kelas untuk menyimpan graph
class Graph {
    map<string, vector<Edge>> adjList; // Adjacency list untuk menyimpan edges

public:
    // Menambahkan edge ke dalam graph
    void addEdge(const string& from, const string& to, float jarakKota) {
        adjList[from].push_back(Edge{to, jarakKota});  // Menambahkan edge dari node asal ke tujuan
        adjList[to].push_back(Edge{from, jarakKota}); // Menambahkan edge balik (bidirectional)
    }

    // Memuat graph dari file
    void loadGraphFromFile(const string& filename) {
        ifstream inFile(filename);
        string line;

        if (!inFile.is_open()) {
            cerr << "Gagal Membuka File" << filename << endl;
            return;
        }

        while (getline(inFile, line)) {
            stringstream ss(line);
            string from, to, dist;
            getline(ss, from, ',');
            getline(ss, to, ',');
            getline(ss, dist);
            float jarakKota = stof(dist);
            addEdge(from, to, jarakKota);
        }
        inFile.close();
    }

    // Algoritma Dijkstra untuk menemukan jarak terpendek
    float dijkstra(const string& source, const string& tujuan) {
        if (adjList.find(source) == adjList.end() || adjList.find(tujuan) == adjList.end()) {
            cout << "Kota tidak ditemukan!" << endl;
            return -1; // Error jika node tidak ditemukan
        }

        map<string, float> distances;      // Menyimpan jarak terpendek dari source
        map<string, string> predecessors;  // Menyimpan node predecessor untuk setiap node
        set<pair<float, string>> queue;    // Priority queue untuk node dengan jarak terpendek

        // Inisialisasi semua jarak dengan infinity
        for (const auto& node : adjList) {
            distances[node.first] = numeric_limits<float>::max();
        }

        // Set jarak source ke dirinya sendiri adalah 0
        distances[source] = 0;
        queue.insert({0, source});

        // Loop selama queue tidak kosong
        while (!queue.empty()) {
            string current = queue.begin()->second;
            queue.erase(queue.begin());

            // Loop untuk semua adjacency node dari current
            for (const auto& edge : adjList[current]) {
                float dist = distances[current] + edge.jarakKota;
                // Cek jika jarak melalui node current lebih pendek
                if (dist < distances[edge.to]) {
                    queue.erase({distances[edge.to], edge.to});
                    distances[edge.to] = dist;
                    predecessors[edge.to] = current;
                    queue.insert({dist, edge.to});
                }
            }
        }

        printRoute(predecessors, tujuan); // Cetak rute
        return distances[tujuan]; // Kembalikan jarak terpendek ke tujuan
    }

    // Mencetak rute dari source ke tujuan
    void printRoute(const map<string, string>& predecessors, const string& tujuan) {
        stack<string> path;
        string langkah = tujuan;

        if (predecessors.find(langkah) == predecessors.end()) {
            cout << "Tidak ditemukan rute!" << endl;
            return;
        }

        path.push(langkah);
        while (predecessors.find(langkah) != predecessors.end()) {
            langkah = predecessors.at(langkah);
            path.push(langkah);
        }

        cout << "Rute yang akan ditempuh" << tujuan << ": ";
        while (!path.empty()) {
            cout << path.top();
            path.pop();
            if (!path.empty()) cout << " -> ";
        }
        cout << endl;
    }
};

// Struktur single linked list untuk menyimpan data pengiriman
struct singleLinkedlist {
    Node* head = NULL; // Pointer ke node pertama
    Node* tail = NULL; // Pointer ke node terakhir

    Graph kota; // Objek Graph untuk menyimpan data kota

    // Menambahkan data pengiriman
    void add(string nKirim, string alKirim, string newhpKirim, string nTuju, string alTuju, string kTuju, string hpTuju, string nBarang, string jenBarang, float brtBarang, string jenJasa, float jarak) {
        auto now = chrono::system_clock::now(); // Waktu saat ini

        Node* tmp = new Node(); // Membuat node baru
        tmp->waktuKirim = chrono::system_clock::to_time_t(now); // Set waktu kirim
        tmp->itemID = count(); // Set ID item
        tmp->resi = resiRandom(6); // Generate resi random
        tmp->namaKirim = nKirim; // Set nama pengirim
        tmp->alamatKirim = alKirim; // Set alamat pengirim
        tmp->hpKirim = newhpKirim; // Set HP pengirim
        tmp->namaTujuan = nTuju; // Set nama penerima
        tmp->alamatTujuan = alTuju; // Set alamat penerima
        tmp->kotaTujuan = kTuju; // Set kota tujuan
        tmp->hpTujuan = hpTuju; // Set HP penerima
        tmp->namaBarang = nBarang; // Set nama barang
        tmp->jenisBarang = jenBarang; // Set jenis barang
        tmp->beratBarang = brtBarang; // Set berat barang
        tmp->jenisJasa = jenJasa; // Set jenis jasa
        tmp->biayaKirim = hargaKirim(jenJasa, brtBarang, jarak); // Hitung biaya kirim
        tmp->estimasiKirim = estiKirim(jenJasa, jarak); // Hitung estimasi kirim
        tmp->next = NULL; // Set next node ke NULL

        if (head == NULL) {
            head = tmp; // Jika list kosong, set head dan tail ke node baru
            tail = tmp;
        } else {
            tail->next = tmp; // Jika tidak, tambahkan ke belakang
            tail = tail->next;
        }

        // Print rangkuman pengiriman
        cout << "\t\t\t============ Rangkuman Pengiriman ============" << endl;
        cout << "\n==========================================================" << endl;
        cout << "Item ID : " << tmp->itemID << endl;
        cout << "Nomor Resi : " << tmp->resi << endl;
        cout << "==========================================================" << endl;
        cout << "Nama Pengirim : " << tmp->namaKirim << endl;
        cout << "Alamat Pengirim : " << tmp->alamatKirim << endl;
        cout << "Nomor HP Pengirim : " << tmp->hpKirim << endl;
        cout << "==========================================================" << endl;
        cout << "Nama Tujuan : " << tmp->namaTujuan << endl;
        cout << "Kota Tujuan : " << tmp->kotaTujuan << endl;
        cout << "Nomor HP Tujuan : " << tmp->hpTujuan << endl;
        cout << "==========================================================" << endl;
        cout << "Nama Barang : " << tmp->namaBarang << endl;
        cout << "Berat Barang : " << tmp->beratBarang << endl;
        cout << "Jenis Jasa : " << tmp->jenisJasa << "\n";
        cout << "==========================================================" << endl;
        cout << "\n================== Rangkuman Pengiriman ==================" << endl;
        cout << "Biaya Pengiriman : " << tmp->biayaKirim << endl;
        cout << "Estimasi lama Kirim : " << tmp->estimasiKirim <<"-"<<tmp->estimasiKirim+1 <<" Hari" << endl;
        cout << "==========================================================\n" << endl;
    }

    // Menghitung estimasi waktu kirim berdasarkan jenis jasa dan jarak
    int estiKirim(string jenisJasa, float jarak){
        int esti;
        if (jarak < 100){
            if(jenisJasa == "Hemart"){
                esti=2;}  // Estimasi 2 hari untuk jasa Hemart jika jarak < 100 km
            else if(jenisJasa == "Kentjang"){
                esti=1;}  // Estimasi 1 hari untuk jasa Kentjang jika jarak < 100 km
            else if(jenisJasa == "Cebrut"){
                esti=0;}  // Estimasi segera untuk jasa Cebrut jika jarak < 100 km
        }
        else if (jarak < 500){
            if(jenisJasa == "Hemart"){
                esti=3;}  // Estimasi 3 hari untuk jasa Hemart jika jarak < 500 km
            else if(jenisJasa == "Kentjang"){
                esti=2;}  // Estimasi 2 hari untuk jasa Kentjang jika jarak < 500 km
            else if(jenisJasa == "Cebrut"){
                esti=1;}  // Estimasi 1 hari untuk jasa Cebrut jika jarak < 500 km
        }
        else if (jarak > 500){
            if(jenisJasa == "Hemart"){
                esti=5;}  // Estimasi 5 hari untuk jasa Hemart jika jarak > 500 km
            else if(jenisJasa == "Kentjang"){
                esti=3;}  // Estimasi 3 hari untuk jasa Kentjang jika jarak > 500 km
            else if(jenisJasa == "Cebrut"){
                esti=1;}  // Estimasi 1 hari untuk jasa Cebrut jika jarak > 500 km
        }
        return esti;
    }

    // Mengecek status pengiriman berdasarkan jenis jasa dan waktu kirim
    string statusPengiriman(const string& jenisJasa, const time_t waktuKirim) {
    auto now = chrono::system_clock::now(); // Waktu saat ini
    auto selisihWaktu = chrono::duration_cast<chrono::hours>(now - chrono::system_clock::from_time_t(waktuKirim)).count(); // Selisih waktu dalam jam

        if (jenisJasa == "Hemart") {
            if (selisihWaktu < 5) return "Barang sedang disiapkan"; // Status jika < 5 jam
            else if (selisihWaktu < 18) return "Barang sampai di Gudang Pusat"; // Status jika < 18 jam
            else if (selisihWaktu < 48) return "Barang sedang dikirim ke Gudang Kota Tujuan"; // Status jika < 48 jam
            else if (selisihWaktu < 72) return "Barang sudah sampai di Gudang Terdekat Tujuan"; // Status jika < 72 jam
            else if (selisihWaktu < 87) return "Barang sedang dikirim ke alamat"; // Status jika < 87 jam
            else if (selisihWaktu < 92) return "Barang telah sampai tujuan"; // Status jika < 92 jam
        } else if (jenisJasa == "Kentjang") {
            if (selisihWaktu < 5) return "Barang sedang disiapkan"; // Status jika < 5 jam
            else if (selisihWaktu < 10) return "Barang sampai di Gudang Pusat"; // Status jika < 10 jam
            else if (selisihWaktu < 48) return "Barang sedang dikirim ke Gudang Kota Tujuan"; // Status jika < 48 jam
            else if (selisihWaktu < 60) return "Barang sudah sampai di Gudang Terdekat Tujuan"; // Status jika < 60 jam
            else if (selisihWaktu < 70) return "Barang sedang dikirim ke alamat"; // Status jika < 70 jam
            else if (selisihWaktu < 72) return "Barang telah sampai tujuan"; // Status jika < 72 jam
        } else if (jenisJasa == "Cebrut (Cepat Brutal)") {
            if (selisihWaktu < 5) return "Barang sedang disiapkan"; // Status jika < 5 jam
            else if (selisihWaktu < 20) return "Barang sampai di Gudang Pusat"; // Status jika < 20 jam
            else if (selisihWaktu < 21) return "Barang sedang dikirim ke Gudang Kota Tujuan"; // Status jika < 21 jam
            else if (selisihWaktu < 24) return "Barang sudah sampai di Gudang Terdekat Tujuan"; // Status jika < 24 jam
            else if (selisihWaktu < 25) return "Barang sedang dikirim ke alamat"; // Status jika < 25 jam
            else if (selisihWaktu < 26) return "Barang telah sampai tujuan"; // Status jika < 26 jam
        } 
    return "Status pengiriman tidak diketahui"; // Status default jika kondisi lain tidak terpenuhi
    }

    // Menghitung jumlah item dan menentukan ID item berikutnya
    int count() {
        Node* temp = head;  // Pointer ke node pertama
        int count = 0;
        while (temp != nullptr) {
            if (temp->itemID > count) 
            count = temp->itemID;  // Cari ID tertinggi
            temp = temp->next;  // Pindah ke node berikutnya
        }
        return count+1;  // Return ID baru
    }

    // Membuat resi pengiriman secara acak
    string resiRandom(int panjangResi) {
        const string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";  // Karakter yang digunakan
        string resi;
        srand(time(0));  // Inisialisasi seed
        resi = "SL";  // Awalan resi
        for (int i = 0; i < panjangResi; i++) {
            resi += chars[rand() % chars.length()];  // Tambahkan karakter acak
        }
        return resi;  // Return resi
    }

    // Menghitung biaya pengiriman berdasarkan jenis jasa, berat barang, dan jarak
    double hargaKirim(string jenisJasa, float beratBarang, float jarak) {
        double hargaKirim;  // Variable untuk menyimpan harga pengiriman
        if (beratBarang < 1) {  // Jika berat barang < 1 kg
            if (jenisJasa == "Hemart") {
                hargaKirim = 100 * jarak * (110 / 100);  // Hemart: harga dasar * jarak * koefisien
            } else if (jenisJasa == "Kentjang") {
                hargaKirim = 105 * jarak * (120 / 100);  // Kentjang: harga dasar * jarak * koefisien
            } else if (jenisJasa == "Cebrut (Cepat Brutal)") {
                hargaKirim = 110 * jarak * (160 / 100);  // Cebrut: harga dasar * jarak * koefisien
            }
        } else if (beratBarang >= 1 && beratBarang <= 3) {  // Jika berat barang antara 1-3 kg
            if (jenisJasa == "Hemart") {
                hargaKirim = 105 * jarak * (130 / 100);  // Hemart: harga dasar * jarak * koefisien
            } else if (jenisJasa == "Kentjang") {
                hargaKirim = 110 * jarak * (150 / 100);  // Kentjang: harga dasar * jarak * koefisien
            } else if (jenisJasa == "Cebrut (Cepat Brutal)") {
                hargaKirim = 115 * jarak * (170 / 100);  // Cebrut: harga dasar * jarak * koefisien
            }
        } else if (beratBarang > 5) {  // Jika berat barang > 5 kg
            if (jenisJasa == "Hemart") {
                hargaKirim = 110 * jarak * (110 / 100);  // Hemart: harga dasar * jarak * koefisien
            } else if (jenisJasa == "Kentjang") {
                hargaKirim = 125 * jarak * (120 / 100);  // Kentjang: harga dasar * jarak * koefisien
            } else if (jenisJasa == "Cebrut (Cepat Brutal)") {
                hargaKirim = 125 * jarak * (160 / 100);  // Cebrut: harga dasar * jarak * koefisien
            }
        }
        return hargaKirim;  // Return biaya pengiriman
    }

    // Fungsi untuk mengurutkan node dalam linked list berdasarkan kriteria tertentu
    void insertionSort(string sortBy) {
        if (head == NULL || head->next == NULL) return;  // Jika list kosong atau hanya satu elemen, tidak perlu sort
        Node* sorted = NULL;  // List baru untuk node yang sudah diurutkan
        Node* current = head;  // Node saat ini
        while (current != NULL) {
            Node* next = current->next;  // Simpan node berikutnya
            if (sorted == NULL || pilihSort(current, sorted, sortBy)) {  // Jika list sorted kosong atau current < sorted
                current->next = sorted;
                sorted = current;
            } else {
                Node* sortedCurrent = sorted;
                while (sortedCurrent->next != NULL && !pilihSort(current, sortedCurrent->next, sortBy)) {
                    sortedCurrent = sortedCurrent->next;  // Cari posisi yang tepat
                }
                current->next = sortedCurrent->next;
                sortedCurrent->next = current;  // Sisipkan current ke list sorted
            }
            current = next;  // Lanjut ke node berikutnya
        }
        head = sorted;  // Update head
    }

    // Fungsi pembantu untuk menentukan apakah node 'a' lebih kecil dari 'b' berdasarkan kriteria
    bool pilihSort(Node* a, Node* b, string sortBy) {
        if (sortBy == "kotaTujuan") {
            if (a->kotaTujuan == b->kotaTujuan) return a->waktuKirim > b->waktuKirim;  // Jika kota tujuan sama, bandingkan waktu kirim
            return a->kotaTujuan < b->kotaTujuan;  // Bandingkan kota tujuan
        } else if (sortBy == "jenisJasa") {
            if (a->jenisJasa == b->jenisJasa) return a->waktuKirim > b->waktuKirim;  // Jika jenis jasa sama, bandingkan waktu kirim
            return a->jenisJasa > b->jenisJasa;  // Bandingkan jenis jasa
        } else if (sortBy == "jenisBarang") {
            if (a->jenisBarang == b->jenisBarang) return a->waktuKirim > b->waktuKirim;  // Jika jenis barang sama, bandingkan waktu kirim
            return a->jenisBarang < b->jenisBarang;  // Bandingkan jenis barang
        } else if (sortBy == "itemID") {
            if (a->itemID == b->itemID) return a->waktuKirim > b->waktuKirim;  // Jika ID item sama, bandingkan waktu kirim
            return a->itemID < b->itemID;  // Bandingkan ID item
        }
        return false;  // Default: tidak ada perbandingan
    }

    // Mengedit data berdasarkan resi yang diberikan
    void editData(const string& mark, const string& nKirim, const string& alKirim, const string& newhpKirim, const string& nTuju, const string& alTuju, const string& kTuju, const string& hpTuju, const string& nBarang, const string& jenBarang, float brtBarang, const string& jenJasa, float jarak) {
        Node* current = head;  // Mulai dari head
        bool found = false;  // Flag jika data ditemukan
        while (current != NULL) {
            if (current->resi == mark) {  // Jika resi cocok
                current->namaKirim = nKirim; // Update nama pengirim
                current->alamatKirim = alKirim; // Update alamat pengirim
                current->hpKirim = newhpKirim; // Update HP pengirim
                current->namaTujuan = nTuju; // Update nama tujuan
                current->alamatTujuan = alTuju; // Update alamat tujuan
                current->kotaTujuan = kTuju; // Update kota tujuan
                current->hpTujuan = hpTuju; // Update HP tujuan
                current->namaBarang = nBarang; // Update nama barang
                current->jenisBarang = jenBarang; // Update jenis barang
                current->beratBarang = brtBarang; // Update berat barang
                current->jenisJasa = jenJasa; // Update jenis jasa
                current->biayaKirim = hargaKirim(jenJasa, brtBarang, jarak); // Update biaya kirim
                current->estimasiKirim = estiKirim(jenJasa, jarak); // Update estimasi kirim
                found = true; // Set found true

                system("cls"); // Bersihkan layar
                cout << "\t\t\t============ Rangkuman Pengiriman ============" << endl;
                cout << "\n==========================================================" << endl;
                cout << "Item ID : " << current->itemID << endl;
                cout << "Nomor Resi : " << current->resi << endl;
                cout << "==========================================================" << endl;
                cout << "Nama Pengirim : " << current->namaKirim << endl;
                cout << "Alamat Pengirim : " << current->alamatKirim << endl;
                cout << "Nomor HP Pengirim : " << current->hpKirim << endl;
                cout << "==========================================================" << endl;
                cout << "Nama Tujuan : " << current->namaTujuan << endl;
                cout << "Kota Tujuan : " << current->kotaTujuan << endl;
                cout << "Nomor HP Tujuan : " << current->hpTujuan << endl;
                cout << "==========================================================" << endl;
                cout << "Nama Barang : " << current->namaBarang << endl;
                cout << "Berat Barang : " << current->beratBarang << endl;
                cout << "Jenis Jasa : " << current->jenisJasa << "\n";
                cout << "==========================================================" << endl;
                cout << "\n================== Rangkuman Pengiriman ==================" << endl;
                cout << "Biaya Pengiriman : " << current->biayaKirim << endl;
                cout << "Estimasi lama Kirim : " << current->estimasiKirim <<"-"<<current->estimasiKirim+1 <<" Hari" << endl;
                cout << "==========================================================\n" << endl;
                break;  // Keluar dari loop
            }
            current = current->next;  // Lanjut ke node berikutnya
        }
        if (!found) {  // Jika data tidak ditemukan
            cout << "Data tidak ditemukan dari resi yang diberikan." << endl;
        }
    }

    // Menghapus data berdasarkan resi yang diberikan
    void DeleteSpecified(string mark) {
        if (head == NULL) {  // Jika list kosong
            cout << "List Masih Kosong" << endl;
            return;
        }

        Node* current = head;  // Pointer ke node pertama
        Node* prev = NULL;  // Pointer ke node sebelumnya

        while (current != NULL && current->resi != mark) {  // Cari node dengan resi yang cocok
            prev = current;
            current = current->next;
        }

        if (current == NULL) {  // Jika tidak ditemukan
            cout << "Data Resi Tidak Ditemukan" << endl;
        } else {
            if (prev == NULL) {  // Jika node yang dihapus adalah head
                head = head->next;  // Pindahkan head ke node berikutnya
                if (head == NULL) {
                    tail = NULL;  // Jika list menjadi kosong, set tail ke NULL
                }
            } else {
                prev->next = current->next;  // Hubungkan node sebelumnya dengan node setelah current
                if (prev->next == NULL) {
                    tail = prev;  // Jika node yang dihapus adalah tail, update tail
                }
            }
            delete current;  // Hapus node
            cout << "Data berhasil dihapus!" << endl;
        }
    }

    // Mencari data berdasarkan kunci pencarian dan nilai yang dicari
    void search(string searchKey, string searchValue) {
        Node* current = head;  // Pointer ke node pertama
        bool found = false;  // Flag jika data ditemukan

        cout << "\nHasil Pencarianmu :" << endl;
        while (current != nullptr) {
            bool matchFound = false;  // Flag jika pencocokan ditemukan
            if (searchKey == "resi" && current->resi == searchValue) {  // Cari berdasarkan resi
                matchFound = true;
            } else if (searchKey == "itemID" && to_string(current->itemID) == searchValue) {  // Cari berdasarkan ID item
                matchFound = true;
            } else if (searchKey == "namaKirim" && current->namaKirim == searchValue) {  // Cari berdasarkan nama pengirim
                matchFound = true;
            } else if (searchKey == "namaTujuan" && current->namaTujuan == searchValue) {  // Cari berdasarkan nama tujuan
                matchFound = true;
            } else if (searchKey == "kotaTujuan" && current->kotaTujuan == searchValue) {  // Cari berdasarkan kota tujuan
                matchFound = true;
            } else if (searchKey == "namaBarang" && current->namaBarang == searchValue) {  // Cari berdasarkan nama barang
                matchFound = true;
            }

            // Cari status pengiriman
            string status = statusPengiriman(current->jenisJasa, current->waktuKirim);

            if (matchFound) {  // Jika ditemukan
                found = true;  // Set flag ditemukan
                cout << "==========================================================" << endl;
                cout << "Item ID : " << current->itemID << "\n";
                cout << "Nomor Resi : " << current->resi << "\n";
                cout << "Waktu Kirim : " << ctime(&(current->waktuKirim));
                cout << "\n==========================================================" << endl;
                cout << "Nama Pengirim : " << current->namaKirim << "\n";
                cout << "Alamat Pengirim : " << current->alamatKirim << "\n";
                cout << "Nomor HP Pengirim : " << current->hpKirim << "\n";
                cout << "==========================================================" << endl;
                cout << "Nama Tujuan : " << current->namaTujuan << "\n";
                cout << "Alamat Tujuan : " << current->alamatTujuan << "\n";
                cout << "Kota Tujuan : " << current->kotaTujuan << "\n";
                cout << "Nomor HP Tujuan : " << current->hpTujuan << "\n";
                cout << "==========================================================" << endl;
                cout << "Nama Barang : " << current->namaBarang << "\n";
                cout << "Jenis Barang : " << current->jenisBarang << "\n";
                cout << "Berat Barang : " << current->beratBarang << " kg\n";
                cout << "Jenis Jasa : " << current->jenisJasa << "\n";
                cout << "================== Rangkuman Pengiriman ==================" << endl;
                cout << "Biaya Pengiriman : " << current->biayaKirim << endl;
                cout << "Estimasi lama Kirim : " << current->estimasiKirim <<"-"<<current->estimasiKirim+1 <<" Hari" << endl;
                cout << "Status Pengiriman : " << status << endl;
                cout << "==========================================================\n" << endl;
            }
            current = current->next;  // Lanjut ke node berikutnya
        }
        if (!found) {  // Jika tidak ditemukan
            cout << "Data tidak ditemukan!" << endl;
        }
    }

    // Mencetak seluruh data pengiriman
    void print() {
        Node* current = head;  // Pointer ke node pertama

        cout << "\t\t\t============ Data Pengiriman ============" << endl;
        while (current != NULL) {
            // Cari status pengiriman
            string status = statusPengiriman(current->jenisJasa, current->waktuKirim);

            cout << "\n==========================================================" << endl;
            cout << "Item ID : " << current->itemID << endl;
            cout << "Nomor Resi : " << current->resi << endl;
            cout << "Waktu Kirim : " << ctime(&(current->waktuKirim));
            cout << "==========================================================" << endl;
            cout << "Nama Pengirim : " << current->namaKirim << endl;
            cout << "Alamat Pengirim : " << current->alamatKirim << endl;
            cout << "Nomor HP Pengirim : " << current->hpKirim << endl;
            cout << "==========================================================" << endl;
            cout << "Nama Tujuan : " << current->namaTujuan << endl;
            cout << "Alamat Tujuan : " << current->alamatTujuan << endl;
            cout << "Kota Tujuan : " << current->kotaTujuan << endl;
            cout << "Nomor HP Tujuan : " << current->hpTujuan << endl;
            cout << "==========================================================" << endl;
            cout << "Nama Barang : " << current->namaBarang << endl;
            cout << "Jenis Barang : " << current->jenisBarang << endl;
            cout << "Berat Barang : " << current->beratBarang << endl;
            cout << "Jenis Jasa : " << current->jenisJasa << "\n";
            cout << "==========================================================" << endl;
            cout << "\n================== Rangkuman Pengiriman ==================" << endl;
            cout << "Biaya Pengiriman : " << current->biayaKirim << endl;
            cout << "Estimasi lama Kirim : " << current->estimasiKirim <<"-"<<current->estimasiKirim+1 <<" Hari" << endl;
            cout << "Status Pengiriman : " << status << endl;
            cout << "==========================================================" << endl;
            current = current->next;  // Lanjut ke node berikutnya
        }
        cout << endl;
    }

    // Menyimpan data ke file
    void saveToFile() {
        ofstream outFile("database.txt", ios::out | ios::trunc);  // Membuka file untuk menulis
        if (!outFile.is_open()) {
            cerr << "Database tidak ditemukan" << endl;
            return;
        }
        Node* current = head;  // Pointer ke node pertama
        while (current != nullptr) {
            outFile << fixed << setprecision(2);  // Set presisi angka floating point
            outFile << current->itemID << ","
                    << current->resi << ","
                    << current->namaKirim << ","
                    << current->alamatKirim << ","
                    << current->hpKirim << ","
                    << current->namaTujuan << ","
                    << current->alamatTujuan << ","
                    << current->kotaTujuan << ","
                    << current->hpTujuan << ","
                    << current->namaBarang << ","
                    << current->jenisBarang << ","
                    << current->beratBarang << ","
                    << current->jenisJasa << ","
                    << current->biayaKirim << ","                
                    << current->estimasiKirim << ","
                    << current->waktuKirim << endl;
            if (outFile.fail()) {
                cerr << "Data tidak dapat disimpan" << endl;
                break;  // Keluar jika ada error
            }
            current = current->next;  // Lanjut ke node berikutnya
        }
        outFile.close();  // Tutup file
    }

    // Memuat data dari file
    void loadFromFile() {
        ifstream inFile("database.txt");  // Membuka file untuk membaca
        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string itemID, resi, namaKirim, alamatKirim, hpKirim, namaTujuan, alamatTujuan, kotaTujuan, hpTujuan, namaBarang, jenisBarang, beratBarang, jenisJasa, biayaKirim, estimasiKirim, waktuKirimStr;
            getline(ss, itemID, ',');
            getline(ss, resi, ',');
            getline(ss, namaKirim, ',');
            getline(ss, alamatKirim, ',');
            getline(ss, hpKirim, ',');
            getline(ss, namaTujuan, ',');
            getline(ss, alamatTujuan, ',');
            getline(ss, kotaTujuan, ',');
            getline(ss, hpTujuan, ',');
            getline(ss, namaBarang, ',');
            getline(ss, jenisBarang, ',');
            getline(ss, beratBarang, ',');
            getline(ss, jenisJasa, ',');
            getline(ss, biayaKirim, ',');
            getline(ss, estimasiKirim, ',');
            getline(ss, waktuKirimStr);

            if (head == nullptr) {
                head = new Node();  // Membuat node baru jika head kosong
                tail = head;
            } else {
                tail->next = new Node();  // Menambahkan node baru di belakang
                tail = tail->next;
            }
            tail->itemID = stof(itemID);
            tail->resi = resi;
            tail->namaKirim = namaKirim;
            tail->alamatKirim = alamatKirim;
            tail->hpKirim = hpKirim;
            tail->namaTujuan = namaTujuan;
            tail->alamatTujuan = alamatTujuan;
            tail->kotaTujuan = kotaTujuan;
            tail->hpTujuan = hpTujuan;
            tail->namaBarang = namaBarang;
            tail->jenisBarang = jenisBarang;
            tail->beratBarang = stof(beratBarang);
            tail->jenisJasa = jenisJasa;
            tail->biayaKirim = stof(biayaKirim);
            tail->estimasiKirim = stoi(estimasiKirim);
            tail->waktuKirim = static_cast<time_t>(stoll(waktuKirimStr));
            tail->next = nullptr;  // Set next ke NULL
        }
        // Tutup file setelah selesai membaca
        inFile.close();
    }
};

// Fungsi utama program
int main() {
    singleLinkedlist ls;  // Membuat objek linked list
    Graph kota;  // Membuat objek graph

    // Definisi variabel untuk menyimpan data input
    string namaKirim, alamatKirim, hpKirim, namaTujuan, alamatTujuan, kotaTujuan, hpTujuan, namaBarang, jenisBarang, jenisJasa, ID;
    float beratBarang, jarak;

    // Menu aplikasi untuk pengguna
    vector<string> menu_app = {
        "\t\t1. Login Admin",
        "\t\t2. Lihat Data",
        "\t\t3. Cari Data",
        "\t\t4. Keluar"
    };

    // Menu admin setelah login
    vector<string> menu_ADM = {
        "\t\tHalo Admin, silahkan pilih Menu !",
        "\t\t1. Tambah Data",
        "\t\t2. Lihat Data",
        "\t\t3. Cari Data",
        "\t\t4. Ubah Data",
        "\t\t5. Hapus Data",
        "\t\t6. Keluar"
    };

    // Opsi setelah menambah data
    vector<string> menu_tambah = {
        "1. Tambah lagi",
        "2. Exit"
    };

    // Pilihan jenis jasa pengiriman
    vector<string> menu_jasa = {
        "\t\t1. Hemart",
        "\t\t2. Kentjang",
        "\t\t3. Cebrut (Cepat Brutal)"
    };

    // Variabel kontrol loop utama aplikasi
    bool app_run = true;
    bool ADM_run = false;
    bool jasa_run = false;
    string username = "admin", password = "admin", in_user, in_pass;
    int i, pilih_app, pilih_admin, pilih_jasa;

    // Memuat data dari file teks
    ls.loadFromFile();
    kota.loadGraphFromFile("databaseKota.txt");

    // Loop utama aplikasi
    while (app_run) {
        system("cls");  // Membersihkan layar
        cout << "\n\n\t\t\tSI LAMBAT LOGISTICS" << endl;
        cout << "\t\tHalo, Silahkan pilih menu dibawah ini!" << endl;

        // Menampilkan menu aplikasi
        for (i = 0; i < menu_app.size(); i++) {
            cout << menu_app[i] << endl;
        }
        cout << "\t\tOpsi Kamu : ";
        cin >> pilih_app;

        system("cls");  // Membersihkan layar
        switch (pilih_app) {
            case 1: {  // Login Admin
                cout << "\n\n\t\t\tLogin Admin" << endl;
                cout << "\t\tMasukan Username: ";
                cin >> in_user;
                cout << "\n\t\tMasukan Password: ";
                cin >> in_pass;
                if (in_user == username && in_pass == password) {
                    app_run = false;  // Menghentikan loop aplikasi utama
                    ADM_run = true;  // Memulai loop menu admin

                    while (ADM_run) {
                        system("cls");  // Membersihkan layar
                        // Menampilkan menu admin
                        for (i = 0; i < menu_ADM.size(); i++) {
                            cout << menu_ADM[i] << endl;
                        }
                        cout << "\t\tInput : ";
                        cin >> pilih_admin;

                        system("cls");  // Membersihkan layar
                        switch (pilih_admin) {
                            case 1: {  // Tambah data
                                bool run_tambah = true;

                                while (run_tambah == true) {
                                    system("cls");
                                    cout << "=========== PENGISIAN DATA PENGIRIM ===========" << endl;
                                    cout << "Masukan Nama Pengirim : ";
                                    cin.ignore();  // Membersihkan buffer input
                                    getline(cin, namaKirim);
                                    cout << "Masukan Nomor HP Pengirim : ";
                                    cin >> hpKirim;
                                    cout << "Masukan Alamat Pengirim (Opsional) : ";
                                    cin.ignore();  // Membersihkan buffer input
                                    getline(cin, alamatKirim);

                                    cout << "\n=========== PENGISIAN DATA TUJUAN ===========" << endl;
                                    cout << "Masukan Nama Tujuan : ";
                                    getline(cin, namaTujuan);
                                    cout << "Masukan Nomor HP Tujuan : ";
                                    cin >> hpTujuan;
                                    cout << "Masukan Alamat Tujuan : ";
                                    cin.ignore();  // Membersihkan buffer input
                                    getline(cin, alamatTujuan);
                                    cout << "Masukan Kota Tujuan : ";
                                    getline(cin, kotaTujuan);

                                    // Menghitung jarak dari Semarang ke kota tujuan
                                    jarak = kota.dijkstra("Semarang", kotaTujuan);

                                    cout << "\n=========== PENGISIAN DATA BARANG ===========" << endl;
                                    cout << "Masukan Nama Barang : ";
                                    getline(cin, namaBarang);
                                    cout << "Masukan Jenis Barang (1. Pecah Belah; 2. Biasa) : ";
                                    cin >> jenisBarang;

                                    if (jenisBarang == "1") {
                                        jenisBarang = "Pecah Belah";
                                    } else if (jenisBarang == "2") {
                                        jenisBarang = "Biasa";
                                    }
                                    cout << "Masukan Berat Barang : ";
                                    cin >> beratBarang;

                                    cout << "Pilih Jenis Jasa : " << endl;
                                    cout << "A. Hemart (Estimasi 4 Hari) " << endl;
                                    cout << "B. Kentjang (Estimasi 2-3 Hari)" << endl;
                                    cout << "C. Cebrut (Cepat Brutal) (Estimasi 1-2 Hari)" << endl;
                                    cout << "Input : ";
                                    cin >> jenisJasa;

                                    if (jenisJasa == "A") {
                                        jenisJasa = "Hemart";
                                    } else if (jenisJasa == "B") {
                                        jenisJasa = "Kentjang";
                                    } else if (jenisJasa == "C") {
                                        jenisJasa = "Cebrut (Cepat Brutal)";
                                    } else {
                                        cout << "Input Salah" << endl;
                                    }

                                    // Menambahkan data pengiriman baru ke linked list
                                    ls.add(namaKirim, alamatKirim, hpKirim, namaTujuan, alamatTujuan, kotaTujuan, hpTujuan, namaBarang, jenisBarang, beratBarang, jenisJasa, jarak);
                                    ls.saveToFile();  // Menyimpan data ke file
                                    run_tambah = false;  // Menghentikan loop penambahan

                                    bool tambah_run = true;  // Loop untuk pilihan tambah lagi atau keluar
                                    int pilih_tambah;
                                    cout << "Tambah data lagi??" << endl;
                                    while (tambah_run) {
                                        for (int j = 0; j < menu_tambah.size(); j++) {
                                            cout << menu_tambah[j] << endl;
                                        }
                                        cout << "Input : ";
                                        cin >> pilih_tambah;

                                        if (pilih_tambah == 1) {
                                            tambah_run = false;  // Lanjutkan menambah data
                                            run_tambah = true;
                                        } else if (pilih_tambah == 2) {
                                            tambah_run = false;  // Keluar dari loop penambahan
                                            run_tambah = false;
                                            system("cls");
                                            ADM_run = true;  // Kembali ke menu admin
                                        }
                                    }
                                }
                                break;
                            }

                            case 2: {  // Lihat data
                                int count = 2;
                                char next;

                                system("cls");
                                cin.ignore();  // Membersihkan buffer input
                                ls.insertionSort("ID");  // Mengurutkan data berdasarkan ID
                                ls.print();  // Mencetak data

                                do {
                                    cout << "Ketik O untuk Sorting data dari Jenis Jasa, Item ID, Kota Tujuan, Jenis Barang" << endl;
                                    next = getch();  // Menunggu input dari pengguna

                                    if (count == 1) {
                                        system("cls");
                                        cout << "\t\t\t\t   Sort By ItemID " << endl;
                                        ls.insertionSort("ID");  // Mengurutkan data berdasarkan ID
                                        ls.print();  // Mencetak data
                                    } else if (count == 2) {
                                        system("cls");
                                        cout << "\t\t\t\t   Sort By Jenis Jasa" << endl;
                                        ls.insertionSort("jenisJasa");  // Mengurutkan data berdasarkan jenis jasa
                                        ls.print();  // Mencetak data
                                    } else if (count == 3) {
                                        system("cls");
                                        cout << "\t\t\t\t   Sort By Kota Tujuan" << endl;
                                        ls.insertionSort("kotaTujuan");  // Mengurutkan data berdasarkan kota tujuan
                                                                               ls.print();  // Mencetak data
                                    } else if (count == 4) {
                                        count = 1;
                                        system("cls");
                                        cout << "\t\t\t\t   Sort By Jenis Barang" << endl;
                                        ls.insertionSort("jenisBarang");  // Mengurutkan data berdasarkan jenis barang
                                        ls.print();  // Mencetak data
                                    }
                                    count++;
                                } while (next == 'O' || next == 'o');  // Loop hingga input bukan 'O' atau 'o'
                                break;
                            }

                            case 3: {  // Cari data
                                int inKey;
                                string searchKey, searchValue;
                                cout << "Cari data berdasarkan\n";
                                cout << "1. Resi\n";
                                cout << "2. ItemID\n";
                                cout << "3. Nama Pengirim\n";
                                cout << "4. Nama Tujuan\n";
                                cout << "5. Kota Tujuan\n";
                                cout << "6. Nama Barang\n";
                                cout << "Masukan Variabel Yang Ingin Anda Cari: ";
                                cin >> inKey;

                                if (inKey == 1) {
                                    searchKey = "resi";
                                } else if (inKey == 2) {
                                    searchKey = "itemID";
                                } else if (inKey == 3) {
                                    searchKey = "namaKirim";
                                } else if (inKey == 4) {
                                    searchKey = "namaTujuan";
                                } else if (inKey == 5) {
                                    searchKey = "kotaTujuan";
                                } else if (inKey == 6) {
                                    searchKey = "namaBarang";
                                }
                                cout << "Masukan Kata Kunci Yang Ingin Anda Cari: " << endl;
                                cout << "Masukkan " << searchKey << ": ";
                                cin.ignore();  // Membersihkan buffer input
                                getline(cin, searchValue);
                                system("cls");
                                cout << "Kamu mencari : " << searchValue << endl;
                                ls.search(searchKey, searchValue);  // Cari data berdasarkan kunci pencarian
                                cout << "Ketik Apapun Untuk Kembali ke Menu";
                                cin.ignore();  // Menunggu input dari pengguna untuk kembali ke menu
                                break;
                            }

                            case 4: {  // Ubah data
                                bool run_ganti = true;
                                string mark;
                                cout << "Masukan Resi Dari Data Yang Ingin Diedit : ";
                                cin >> mark;

                                while (run_ganti == true) {
                                    system("cls");
                                    cout << "=========== PENGISIAN DATA PENGIRIM ===========" << endl;
                                    cout << "Masukan Nama Pengirim : ";
                                    cin.ignore();  // Membersihkan buffer input
                                    getline(cin, namaKirim);
                                    cout << "Masukan Nomor HP Pengirim : ";
                                    cin >> hpKirim;
                                    cout << "Masukan Alamat Pengirim (Opsional) : ";
                                    cin.ignore();  // Membersihkan buffer input
                                    getline(cin, alamatKirim);

                                    cout << "\n=========== PENGISIAN DATA TUJUAN ===========" << endl;
                                    cout << "Masukan Nama Tujuan : ";
                                    getline(cin, namaTujuan);
                                    cout << "Masukan Nomor HP Tujuan : ";
                                    cin >> hpTujuan;
                                    cout << "Masukan Alamat Tujuan : ";
                                    cin.ignore();  // Membersihkan buffer input
                                    getline(cin, alamatTujuan);
                                    cout << "Masukan Kota Tujuan : ";
                                    getline(cin, kotaTujuan);

                                    // Menghitung jarak dari Semarang ke kota tujuan
                                    jarak = kota.dijkstra("Semarang", kotaTujuan);

                                    cout << "\n=========== PENGISIAN DATA BARANG ===========" << endl;
                                    cout << "Masukan Nama Barang : ";
                                    getline(cin, namaBarang);
                                    cout << "Masukan Jenis Barang (1. Pecah Belah; 2. Biasa) : ";
                                    cin >> jenisBarang;

                                    if (jenisBarang == "1") {
                                        jenisBarang = "Pecah Belah";
                                    } else if (jenisBarang == "2") {
                                        jenisBarang = "Biasa";
                                    }
                                    cout << "Masukan Berat Barang : ";
                                    cin >> beratBarang;

                                    cout << "Pilih Jenis Jasa : " << endl;
                                    cout << "A. Hemart (Estimasi 4 Hari) " << endl;
                                    cout << "B. Kentjang (Estimasi 2-3 Hari)" << endl;
                                    cout << "C. Cebrut (Cepat Brutal) (Estimasi 1-2 Hari)" << endl;
                                    cout << "Input : ";
                                    cin >> jenisJasa;

                                    if (jenisJasa == "A") {
                                        jenisJasa = "Hemart";
                                    } else if (jenisJasa == "B") {
                                        jenisJasa = "Kentjang";
                                    } else if (jenisJasa == "C") {
                                        jenisJasa = "Cebrut (Cepat Brutal)";
                                    } else {
                                        cout << "Input Salah" << endl;
                                    }

                                    // Mengedit data pengiriman
                                    ls.editData(mark, namaKirim, alamatKirim, hpKirim, namaTujuan, alamatTujuan, kotaTujuan, hpTujuan, namaBarang, jenisBarang, beratBarang, jenisJasa, jarak);
                                    cin.ignore();  // Membersihkan buffer input
                                    ls.saveToFile();  // Menyimpan perubahan ke file

                                    run_ganti = false;  // Menghentikan loop edit
                                }
                                break;
                            }

                            case 5: {  // Hapus data
                                string mark;
                                cout << "Masukan Resi Dari Data Yang Ingin Dihapus: ";
                                cin >> mark;
                                ls.DeleteSpecified(mark);  // Hapus data berdasarkan resi
                                ls.saveToFile();  // Menyimpan perubahan ke file
                                cin.ignore();  // Membersihkan buffer input

                                cout << "Tekan apapun untuk kembali ke menu awal!" << endl;
                                cin.ignore();  // Menunggu input dari pengguna untuk kembali ke menu
                                break;
                            }

                            case 6: {  // Keluar dari menu admin
                                ADM_run = false;  // Menghentikan loop menu admin
                                app_run = true;  // Memulai loop aplikasi utama
                                break;
                            }
                        }
                    }
                }
                break;
            }

            case 2: {  // Lihat data
                system("cls");  // Membersihkan layar
                cin.ignore();  // Membersihkan buffer input
                ls.print();  // Mencetak semua data
                cout << "Ketik Apapun Untuk Kembali ke Menu! ";
                cin.ignore();  // Menunggu input dari pengguna untuk kembali ke menu
                break;
            }

            case 3: {  // Cari data
                system("cls");  // Membersihkan layar
                string searchKey = "resi";  // Default kunci pencarian adalah resi
                string searchValue;
                cout << "Masukan Resi Barang Yang Ingin Anda Cari: ";
                cin >> searchValue;
                ls.search(searchKey, searchValue);  // Cari data berdasarkan resi
                cout << "Ketik Apapun Untuk Kembali ke Menu";
                cin.ignore();  // Menunggu input dari pengguna untuk kembali ke menu
                cin.ignore();  // Menunggu input dari pengguna untuk kembali ke menu
                break;
            }

            case 4: {  // Keluar dari aplikasi
                app_run = false;  // Menghentikan loop aplikasi utama
                break;
            }
        }
    }
    return 0;  // Mengakhiri program
}

// Definisi struktur untuk edge dalam graph
struct Edge {
    string to;       // Nama node tujuan
    float jarakKota; // Jarak ke node tujuan
};

// // Kelas untuk menyimpan graph
// class Graph {
//     map<string, vector<Edge>> adjList; // Adjacency list untuk menyimpan edges

// public:
//     // Menambahkan edge ke dalam graph
//     void addEdge(const string& from, const string& to, float jarakKota) {
//         adjList[from].push_back(Edge{to, jarakKota});  // Menambahkan edge dari node asal ke tujuan
//         adjList[to].push_back(Edge{from, jarakKota}); // Menambahkan edge balik (bidirectional)
//     }

//     // Memuat graph dari file
//     void loadGraphFromFile(const string& filename) {
//         ifstream inFile(filename);
//         string line;

//         if (!inFile.is_open()) {
//             cerr << "Gagal Membuka File" << filename << endl;
//             return;
//         }

//         while (getline(inFile, line)) {
//             stringstream ss(line);
//             string from, to, dist;
//             getline(ss, from, ',');
//             getline(ss, to, ',');
//             getline(ss, dist);
//             float jarakKota = stof(dist);
//             addEdge(from, to, jarakKota);
//         }
//         inFile.close();
//     }

//     // Algoritma Dijkstra untuk menemukan jarak terpendek
//     float dijkstra(const string& source, const string& tujuan) {
//         if (adjList.find(source) == adjList.end() || adjList.find(tujuan) == adjList.end()) {
//             cout << "Kota tidak ditemukan!" << endl;
//             return -1; // Error jika node tidak ditemukan
//         }

//         map<string, float> distances;      // Menyimpan jarak terpendek dari source
//         map<string, string> predecessors;  // Menyimpan node predecessor untuk setiap node
//         set<pair<float, string>> queue;    // Priority queue untuk node dengan jarak terpendek

//         // Inisialisasi semua jarak dengan infinity
//         for (const auto& node : adjList) {
//             distances[node.first] = numeric_limits<float>::max();
//         }

//         // Set jarak source ke dirinya sendiri adalah 0
//         distances[source] = 0;
//         queue.insert({0, source});

//         // Loop selama queue tidak kosong
//         while (!queue.empty()) {
//             string current = queue.begin()->second;
//             queue.erase(queue.begin());

//             // Loop untuk semua adjacency node dari current
//             for (const auto& edge : adjList[current]) {
//                 float dist = distances[current] + edge.jarakKota;
//                 // Cek jika jarak melalui node current lebih pendek
//                 if (dist < distances[edge.to]) {
//                     queue.erase({distances[edge.to], edge.to});
//                     distances[edge.to] = dist;
//                     predecessors[edge.to] = current;
//                     queue.insert({dist, edge.to});
//                 }
//             }
//         }

//         printRoute(predecessors, tujuan); // Cetak rute
//         return distances[tujuan]; // Kembalikan jarak terpendek ke tujuan
//     }

//     // Fungsi untuk menambahkan kota ke dalam graf
//     void tambahKota(const string& kota) {
//         if (adjList.find(kota) == adjList.end()) {
//             adjList[kota] = vector<Edge>(); // Buat kota baru dengan adjacency list kosong
//         } else {
//             cout << "Kota sudah ada dalam graf." << endl;
//         }
//     }

//     // Fungsi untuk mencetak rute dari source ke tujuan
//     void printRoute(const map<string, string>& predecessors, const string& tujuan) {
//         vector<string> rute;
//         string current = tujuan;
//         while (predecessors.find(current) != predecessors.end()) {
//             rute.push_back(current);
//             current = predecessors.at(current);
//         }
//         rute.push_back(current);

//         cout << "Rute dari source ke " << tujuan << " adalah: ";
//         for (auto it = rute.rbegin(); it != rute.rend(); ++it) {
//             cout << *it;
//             if (it != rute.rend() - 1) {
//                 cout << " -> ";
//             }
//         }
//         cout << endl;
//     }
// };

// int main() {
//     Graph graf;
//     graf.tambahKota("Jakarta");
//     graf.tambahKota("Bandung");
//     graf.tambahKota("Surabaya");
//     graf.tambahKota("Yogyakarta");

//     // Tes tambahan
//     graf.addEdge("Jakarta", "Bandung", 150);
//     graf.addEdge("Jakarta", "Surabaya", 300);
//     graf.addEdge("Surabaya", "Yogyakarta", 200);
//     graf.addEdge("Bandung", "Yogyakarta", 250);

//     // Contoh penggunaan
//     graf.dijkstra("Jakarta", "Yogyakarta");

//     return 0;
// }