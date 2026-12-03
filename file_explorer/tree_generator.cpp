#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <random>

// Struktur data yang sama agar format JSON-nya cocok dengan aplikasi utama
struct NodeDummy {
    std::string nama;
    std::string tipe;
    int ukuran_byte;
    std::vector<NodeDummy*> daftar_anak;
};

// Fungsi rekursif untuk mengubah objek di RAM menjadi teks JSON
std::string konversiKeJSONString(NodeDummy* node, int indentasi = 2) {
    if (node == nullptr) return "";
    
    std::string indent(indentasi, ' ');
    std::string json = "{\n";
    json += indent + "  \"nama\": \"" + node->nama + "\",\n";
    json += indent + "  \"tipe\": \"" + node->tipe + "\",\n";
    json += indent + "  \"ukuran_byte\": " + std::to_string(node->ukuran_byte) + ",\n";
    json += indent + "  \"daftar_anak\": [";
    
    if (!node->daftar_anak.empty()) {
        json += "\n";
        for (size_t i = 0; i < node->daftar_anak.size(); ++i) {
            json += indent + "    " + konversiKeJSONString(node->daftar_anak[i], indentasi + 4);
            if (i < node->daftar_anak.size() - 1) json += ",\n";
        }
        json += "\n" + indent + "  ]\n";
    } else {
        json += "]\n";
    }
    json += indent + "}";
    return json;
}

int main() {
    std::cout << "=== MEMULAI GENERATOR STRUKTUR TREE ACAK ===\n";

    // 1. Setup Pembuat Angka Acak (Random Engine)
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Rentang ukuran file acak antara 500 byte hingga 2 Megabyte
    std::uniform_int_distribution<> disUkuran(500, 2000000); 
    
    // Daftar ekstensi file acak untuk variasi visual
    std::vector<std::string> ekstensi = {".txt", ".docx", ".pdf", ".xlsx", ".png", ".jpg", ".zip", ".mp4"};

    // 2. Buat Node Root Utama
    NodeDummy* root = new NodeDummy{"C:", "FOLDER", 0, {}};
    
    // Kolam (Pool) untuk menampung semua node berstatus FOLDER yang valid dijadikan orang tua
    std::vector<NodeDummy*> kolamFolder;
    kolamFolder.push_back(root);

    // 3. BANGKITKAN 100 FOLDER SECARA ACAK
    int totalFolderTarget = 100;
    for (int i = 1; i <= totalFolderTarget; ++i) {
        NodeDummy* folderBaru = new NodeDummy{"Folder_" + std::to_string(i), "FOLDER", 0, {}};
        
        // Pilih secara acak folder orang tua dari kolam folder yang sudah tercipta sebelumnya
        std::uniform_int_distribution<> disParent(0, kolamFolder.size() - 1);
        NodeDummy* parentTerpilih = kolamFolder[disParent(gen)];
        
        // Hubungkan silsilahnya
        parentTerpilih->daftar_anak.push_back(folderBaru);
        
        // Masukkan folder baru ini ke kolam agar dia juga bisa berkesempatan punya anak di putaran berikutnya
        kolamFolder.push_back(folderBaru);
    }

    // 4. BANGKITKAN 1.000 FILE SECARA ACAK
    int totalFileTarget = 1000;
    for (int i = 1; i <= totalFileTarget; ++i) {
        // Acak ekstensi filenya
        std::uniform_int_distribution<> disExt(0, ekstensi.size() - 1);
        std::string namaFile = "File_" + std::to_string(i) + ekstensi[disExt(gen)];
        
        NodeDummy* fileBaru = new NodeDummy{namaFile, "FILE_DATA", disUkuran(gen), {}};
        
        // Pilih secara acak folder mana yang akan menampung file ini
        std::uniform_int_distribution<> disParent(0, kolamFolder.size() - 1);
        NodeDummy* parentTerpilih = kolamFolder[disParent(gen)];
        
        // Hubungkan silsilahnya (File dipastikan menjadi Leaf Node karena daftar_anak-nya kosong)
        parentTerpilih->daftar_anak.push_back(fileBaru);
    }

    // 5. CETAK HASILNYA KE FILE TXT
    std::string namaFileOutput = "pohon_komputer.txt";
    std::ofstream fileTeks(namaFileOutput);
    
    if (fileTeks.is_open()) {
        fileTeks << konversiKeJSONString(root);
        fileTeks.close();
        std::cout << "[SUKSES] Berhasil membangkitkan data acak!\n";
        std::cout << "[DATA] Total: 1 Root, 100 Folder, dan 1000 File.\n";
        std::cout << "[DATABASE] Tersimpan aman di file: " << namaFileOutput << "\n";
    } else {
        std::cout << "[ERROR] Gagal menulis file database txt!\n";
    }

    return 0;
}