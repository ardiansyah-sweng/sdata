#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

enum TipeNode { FILE_DATA, FOLDER };

struct NodeKomputer {
    std::string nama;
    TipeNode tipe;
    int ukuran_byte;
    NodeKomputer* parent;
    std::vector<NodeKomputer*> daftar_anak;
};

// --- FUNGSI 1: Pembantu Konversi Enum ke Teks ---
std::string tipeKeString(TipeNode tipe) {
    return (tipe == FOLDER) ? "FOLDER" : "FILE_DATA";
}
TipeNode stringKeTipe(const std::string& str) {
    return (str == "FOLDER") ? FOLDER : FILE_DATA;
}

// --- FUNGSI 2: Rekursif Mengubah Struktur Tree di RAM Menjadi Format JSON String ---
std::string simpanTreeKeFormatTeks(NodeKomputer* node, int indentasi = 2) {
    if (node == nullptr) return "";
    
    std::string indent(indentasi, ' ');
    std::string json = "{\n";
    json += indent + "  \"nama\": \"" + node->nama + "\",\n";
    json += indent + "  \"tipe\": \"" + tipeKeString(node->tipe) + "\",\n";
    json += indent + "  \"ukuran_byte\": " + std::to_string(node->ukuran_byte) + ",\n";
    json += indent + "  \"daftar_anak\": [";
    
    if (!node->daftar_anak.empty()) {
        json += "\n";
        for (size_t i = 0; i < node->daftar_anak.size(); ++i) {
            json += indent + "    " + simpanTreeKeFormatTeks(node->daftar_anak[i], indentasi + 4);
            if (i < node->daftar_anak.size() - 1) json += ",\n";
        }
        json += "\n" + indent + "  ]\n";
    } else {
        json += "]\n";
    }
    json += indent + "}";
    return json;
}

// Fungsi pembantu untuk menulis string JSON di atas ke file fisik .txt
void perbaruiFileDatabase(NodeKomputer* root) {
    std::ofstream file("pohon_komputer.txt");
    if (file.is_open()) {
        file << simpanTreeKeFormatTeks(root);
        file.close();
    }
}

// --- FUNGSI 3: Mengintip Drive C: Asli Pengguna dan Membuat Data Awal ---
NodeKomputer* importDataAwalDariOS(const fs::path& pathAsli, NodeKomputer* parentNode = nullptr) {
    NodeKomputer* nodeBaru = new NodeKomputer();
    nodeBaru->nama = pathAsli.filename().string();
    if (nodeBaru->nama.empty()) nodeBaru->nama = "C:"; // Mengatasi nama root drive
    nodeBaru->tipe = fs::is_directory(pathAsli) ? FOLDER : FILE_DATA;
    nodeBaru->ukuran_byte = (nodeBaru->tipe == FILE_DATA) ? (int)fs::file_size(pathAsli) : 0;
    nodeBaru->parent = parentNode;

    // Untuk pembacaan awal dari C:, kita batasi hanya membaca isi folder tingkat 1 (Supaya aman & cepat)
    if (nodeBaru->tipe == FOLDER && parentNode == nullptr) {
        try {
            for (const auto& entry : fs::directory_iterator(pathAsli)) {
                // Lewati folder sistem tersembunyi/dilewati agar tidak permission denied
                if (entry.path().filename().string()[0] == '$' || entry.path().filename().string() == "System Volume Information") continue;
                
                NodeKomputer* anakNode = new NodeKomputer();
                anakNode->nama = entry.path().filename().string();
                anakNode->tipe = fs::is_directory(entry.path()) ? FOLDER : FILE_DATA;
                anakNode->ukuran_byte = (anakNode->tipe == FILE_DATA) ? (int)fs::file_size(entry.path()) : 0;
                anakNode->parent = nodeBaru;
                
                nodeBaru->daftar_anak.push_back(anakNode);
            }
        } catch (...) {}
    }
    return nodeBaru;
}

// --- FUNGSI 4: Parsing JSON Manual Sederhana Untuk Membaca Kembali txt Menjadi Tree di RAM ---
// (Fungsi parsing dibuat sederhana untuk kebutuhan edukasi struktur data)
NodeKomputer* muatTreeDariFileText(std::ifstream& file, NodeKomputer* parentNode = nullptr) {
    std::string line;
    NodeKomputer* node = nullptr;
    
    while (std::getline(file, line)) {
        if (line.find("{") != std::string::npos) {
            node = new NodeKomputer();
            node->parent = parentNode;
        }
        else if (line.find("\"nama\":") != std::string::npos) {
            size_t start = line.find(": \"") + 3;
            size_t end = line.find("\",");
            node->nama = line.substr(start, end - start);
        }
        else if (line.find("\"tipe\":") != std::string::npos) {
            size_t start = line.find(": \"") + 3;
            size_t end = line.find("\",");
            node->tipe = stringKeTipe(line.substr(start, end - start));
        }
        else if (line.find("\"ukuran_byte\":") != std::string::npos) {
            size_t start = line.find(": ") + 2;
            size_t end = line.find(",");
            node->ukuran_byte = std::stoi(line.substr(start, end - start));
        }
        else if (line.find("\"daftar_anak\": [") != std::string::npos) {
            // Jika ada anak, lakukan pemanggilan rekursif ke bawah
            while (true) {
                std::streampos pos = file.tellg();
                std::string checkLine;
                std::getline(file, checkLine);
                if (checkLine.find("]") != std::string::npos) break; // Anak habis
                file.seekg(pos); // Kembalikan pointer file jika masih ada anak
                
                NodeKomputer* anak = muatTreeDariFileText(file, node);
                if (anak != nullptr) node->daftar_anak.push_back(anak);
            }
            return node;
        }
        if (line.find("}") != std::string::npos || line.find("},") != std::string::npos) {
            return node;
        }
    }
    return node;
}

// --- FUNGSI OPERASI UTAMA TREE ---
void buatNodeDinamis(NodeKomputer* folderAktif, std::string namaInput, TipeNode tipeInput, int ukuranInput = 0) {
    NodeKomputer* nodeBaru = new NodeKomputer{namaInput, tipeInput, (tipeInput == FILE_DATA) ? ukuranInput : 0, folderAktif, {}};
    folderAktif->daftar_anak.push_back(nodeBaru);
}

void cetakIsiFolderAktif(NodeKomputer* folderAktif) {
    std::cout << "\nIsi dari direktori " << folderAktif->nama << " :\n";
    if (folderAktif->daftar_anak.empty()) {
        std::cout << "  (Folder ini kosong)\n";
        return;
    }
    for (NodeKomputer* anak : folderAktif->daftar_anak) {
        std::cout << (anak->tipe == FOLDER ? "  [FOLDER] " : "  [FILE]   ") 
                  << anak->nama << " (" << anak->ukuran_byte << " bytes)\n";
    }
    std::cout << "\n";
}

NodeKomputer* masukKeSubfolder(NodeKomputer* folderAktif, std::string namaTarget) {
    for (NodeKomputer* anak : folderAktif->daftar_anak) {
        if (anak->nama == namaTarget && anak->tipe == FOLDER) {
            std::cout << "[SUKSES] Masuk ke folder: " << namaTarget << "\n\n";
            return anak;
        }
    }
    std::cout << "[ERROR] Folder tidak ditemukan!\n\n";
    return folderAktif;
}

int main() {
    NodeKomputer* root = nullptr;
    std::string namaFileDatabase = "pohon_komputer.txt";

    // --- PROSES PENGECEKAN AWAL (SINKRONISASI DATABASE TXT) ---
    if (fs::exists(namaFileDatabase)) {
        std::cout << "[INFO] File database ditemukan. Memuat struktur tree dari txt...\n";
        std::ifstream fileInput(namaFileDatabase);
        root = muatTreeDariFileText(fileInput);
        fileInput.close();
    } else {
        std::cout << "[INFO] File database TIDAK ditemukan.\n";
        std::cout << "[OS DETECT] Mengimport data awal langsung dari Drive C:\\ Anda saat ini...\n";
        root = importDataAwalDariOS("C:\\");
        perbaruiFileDatabase(root); // Tulis hasil intip pertama ke file txt
        std::cout << "[SUKSES] Struktur awal Drive C Anda berhasil disimpan di pohon_komputer.txt!\n";
    }

    NodeKomputer* currentDirectory = root;
    int pilihanMenu; std::string namaInput; int ukuranInput;

    while (true) {
        std::cout << "========================================\n";
        std::cout << "DIREKTORI AKTIF SAAT INI: " << currentDirectory->nama << "\n";
        std::cout << "========================================\n";
        std::cout << "1. Lihat Isi Folder (Traversal)\n";
        std::cout << "2. Masuk ke Subfolder (cd)\n";
        std::cout << "3. Kembali ke Folder Atas (cd ..)\n";
        std::cout << "4. Buat Folder Baru di Sini\n";
        std::cout << "5. Buat File Baru di Sini\n";
        std::cout << "6. Keluar Aplikasi\n";
        std::cout << "Pilih menu (1-6): "; std::cin >> pilihanMenu;

        if (pilihanMenu == 1) {
            cetakIsiFolderAktif(currentDirectory);
        } 
        else if (pilihanMenu == 2) {
            std::cout << "Ketik nama subfolder tujuan: "; std::cin >> namaInput;
            currentDirectory = masukKeSubfolder(currentDirectory, namaInput);
        } 
        else if (pilihanMenu == 3) {
            if (currentDirectory->parent != nullptr) {
                currentDirectory = currentDirectory->parent;
                std::cout << "[SUKSES] Kembali ke folder atas.\n\n";
            } else {
                std::cout << "[WARN] Anda sudah di ROOT teratas.\n\n";
            }
        }
        else if (pilihanMenu == 4) {
            std::cout << "Masukkan nama folder baru: "; std::cin >> namaInput;
            buatNodeDinamis(currentDirectory, namaInput, FOLDER);
            perbaruiFileDatabase(root); // Menulis ulang file txt secara realtime
            std::cout << "[SUKSES] Database txt diperbarui.\n\n";
        } 
        else if (pilihanMenu == 5) {
            std::cout << "Masukkan nama file baru: "; std::cin >> namaInput;
            std::cout << "Masukkan ukuran file (bytes): "; std::cin >> ukuranInput;
            buatNodeDinamis(currentDirectory, namaInput, FILE_DATA, ukuranInput);
            perbaruiFileDatabase(root); // Menulis ulang file txt secara realtime
            std::cout << "[SUKSES] Database txt diperbarui.\n\n";
        } 
        else if (pilihanMenu == 6) {
            std::cout << "Aplikasi ditutup. Seluruh struktur tree tersimpan aman di txt.\n";
            break;
        }
    }
    return 0;
}
