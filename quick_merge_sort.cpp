#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

// =========================================================================
// 1. IMPLEMENTASI MERGE SORT MURNI
// =========================================================================
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) { arr[k] = L[i]; i++; }
        else { arr[k] = R[j]; j++; }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// =========================================================================
// 2. IMPLEMENTASI QUICK SORT MURNI
// =========================================================================
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// =========================================================================
// MAIN PROGRAM - BENCHMARK + EKSPOR DATA
// =========================================================================
int main() {
    string fileInputNama = "data_acak.txt";
    string fileOutputNama = "data_terurut.txt";
    vector<int> dataAwal;
    int temp;

    // Membaca file data acak
    ifstream fileInput(fileInputNama);
    if (!fileInput.is_open()) {
        cerr << "Gagal membuka file '" << fileInputNama << "'!" << endl;
        cerr << "Pastikan file generator data sudah dijalankan sebelumnya." << endl;
        return 1;
    }

    while (fileInput >> temp) {
        dataAwal.push_back(temp);
    }
    fileInput.close();

    cout << "=== BENCHMARK PERFORMA MURNI CPU ===" << endl;
    cout << "Total Data Dimuat: " << dataAwal.size() << " baris data acak." << endl;
    cout << "------------------------------------------------" << endl;
    cout << "Sedang memproses pengurutan, mohon tunggu..." << endl;

    // Duplikasi data agar uji coba adil pada set data yang sama
    vector<int> dataMerge = dataAwal;
    vector<int> dataQuick = dataAwal;

    // 1. Mengukur Waktu Murni Merge Sort
    auto mulaiMerge = high_resolution_clock::now();
    mergeSort(dataMerge, 0, dataMerge.size() - 1);
    auto selesaiMerge = high_resolution_clock::now();
    auto durasiMergeMicro = duration_cast<microseconds>(selesaiMerge - mulaiMerge);

    // 2. Mengukur Waktu Murni Quick Sort
    auto mulaiQuick = high_resolution_clock::now();
    quickSort(dataQuick, 0, dataQuick.size() - 1);
    auto selesaiQuick = high_resolution_clock::now();
    auto durasiQuickMicro = duration_cast<microseconds>(selesaiQuick - mulaiQuick);

    // Konversi ke Milidetik
    double mergeMili = durasiMergeMicro.count() / 1000.0;
    double quickMili = durasiQuickMicro.count() / 1000.0;

    // Tampilkan Hasil Analisis Waktu
    cout << "\n================================================" << endl;
    cout << "          HASIL KINERJA MURNI ALGORITMA         " << endl;
    cout << "================================================" << endl;
    cout << "1. MERGE SORT : " << mergeMili << " milidetik (" << durasiMergeMicro.count() << " mikrodetik)" << endl;
    cout << "2. QUICK SORT : " << quickMili << " milidetik (" << durasiQuickMicro.count() << " mikrodetik)" << endl;
    cout << "================================================" << endl;

    // =========================================================================
    // 3. PROSES EKSPOR DATA YANG SUDAH TERURUT KE FILE TXT
    // =========================================================================
    cout << "\nSedang menyimpan data hasil pengurutan ke file..." << endl;
    
    ofstream fileOutput(fileOutputNama);
    if (!fileOutput.is_open()) {
        cerr << "Error: Gagal membuat file output '" << fileOutputNama << "'" << endl;
        return 1;
    }

    // Menulis data terurut baris demi baris menggunakan \n demi kecepatan I/O
    for (int i = 0; i < dataQuick.size(); i++) {
        fileOutput << dataQuick[i] << "\n";
    }
    fileOutput.close();

    cout << "Sukses! Data terurut disimpan di '" << fileOutputNama << "'" << endl;
    cout << "Silakan periksa folder Anda untuk memverifikasi hasilnya." << endl;

    return 0;
}
