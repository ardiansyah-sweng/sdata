#include <iostream>
#include <fstream>
#include <random>
#include <string>

using namespace std;

// =========================================================================
// 1. FUNGSI UNTUK GENERATE ANGKA ACAK BERDASARKAN RENTANG
// =========================================================================
int hitungAngkaAcak(int min, int max) {
    // static memastikan generator hanya di-inisialisasi 1 kali di memori
    static random_device rd; 
    static mt19937 gen(rd()); 
    uniform_int_distribution<int> distrib(min, max);
    
    return distrib(gen);
}

// =========================================================================
// 2. FUNGSI UNTUK MEMBUAT FILE TXT DAN MENGISI DATA ACAK
// =========================================================================
void buatFileAngkaAcak(const string& namaFile, int jumlahData, int min, int max) {
    // Membuka stream untuk menulis ke file (Output File Stream)
    ofstream fileOutput(namaFile);
    
    // Validasi apakah file berhasil dibuat/dibuka
    if (!fileOutput.is_open()) {
        cerr << "Error: Gagal membuat atau membuka file " << namaFile << endl;
        return;
    }
    
    cout << "Sedang membangkitkan data acak..." << endl;
    
    // Looping untuk generate data dan langsung menulis ke file
    for (int i = 0; i < jumlahData; i++) {
        int angka = hitungAngkaAcak(min, max);
        fileOutput << angka << "\n"; // Menulis angka diikuti baris baru
    }
    
    // Menutup file setelah selesai digunakan
    fileOutput.close();
    
    cout << "Sukses! " << jumlahData << " data acak berhasil disimpan di '" << namaFile << "'" << endl;
}

// =========================================================================
// MAIN PROGRAM
// =========================================================================
int main() {
    // Konfigurasi parameter sesuai kebutuhan simulasi Anda
    string namaFile = "data_acak_mahasiswa.txt";
    int totalData = 10000000;
    int batasBawah = 10000;
    int batasAtas = 900000;
    
    cout << "=== PROGRAM PEMBANGKIT DATA ACAK SIMULASI ===" << endl;
    cout << "Rentang Nilai : " << batasBawah << " sampai " << batasAtas << endl;
    cout << "Jumlah Data   : " << totalData << " baris" << endl;
    cout << "-----------------------------------------------" << endl;
    
    // Jalankan fungsi ekspor data
    buatFileAngkaAcak(namaFile, totalData, batasBawah, batasAtas);
    
    return 0;
}
