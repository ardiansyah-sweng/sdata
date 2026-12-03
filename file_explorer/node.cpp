#include <iostream>
#include <vector>
#include <string>

enum TipeNode { FILE_DATA, FOLDER };

struct Node {
    std::string nama;
    TipeNode tipe;
    int ukuran_byte;
    Node* parent; 
    std::vector<Node*> daftar_anak; 
};

void buatNode(Node* folderAktif, 
              std::string namaInput, 
              TipeNode tipeInput, 
              int ukuranInput = 0) 
{
    Node* newNode = new Node();
    newNode->nama = namaInput;
    newNode->tipe = tipeInput;
    newNode->ukuran_byte = (tipeInput == FILE_DATA) 
                            ? ukuranInput : 0;
    newNode->parent = folderAktif;

    folderAktif->daftar_anak.push_back(newNode);

    if (tipeInput == FOLDER) {
        std::cout << "[SUKSES] Folder '" << namaInput;
        std::cout << "' berhasil dibuat.\n";
    } else {
        std::cout << "[SUKSES] File '" << namaInput;
        std::cout << "' berhasil dibuat dengan ukuran ";
        std::cout << ukuranInput << " byte.\n";
    }
}

void cetakIsiFolderAktif(Node* folderAktif)
{
    std::cout << "\nIsi folder ";
    std::cout << folderAktif->nama << ":\n";
    
    if (folderAktif->daftar_anak.empty()){
        std::cout << "  (Folder kosong)\n";
        return;
    }

    for (Node* anak : folderAktif->daftar_anak){
        if (anak->tipe == FOLDER){
            std::cout << "  [Folder] ";
            std::cout << anak->nama << "\n";
        } else {
            std::cout << "  [File] ";
            std::cout << anak->nama;
            std::cout << " (" << anak->ukuran_byte;
            std::cout << " byte)\n";
        }
    }
    std::cout << std::endl;
}

void cetakSeluruhFolder(Node* folderAktif, 
                        int level = 0)
{
    if (folderAktif == nullptr)
        return;
 
    for (int i=0; i < level; i++){
        std::cout << "   ";
    }    

    if (folderAktif->tipe == FOLDER){
        std::cout << "|-- [FOLDER] ";
        std::cout << folderAktif->nama;
        std::cout << "\n";
    } else {
        std::cout << "|-- [FILE] ";
        std::cout << folderAktif->nama;
        std::cout << "\n";
    }

    for (Node* child : folderAktif->daftar_anak){
        cetakSeluruhFolder(child, level + 1);
    }
}

Node* toSubFolder(Node* folderAktif,
                  std::string namaSubFolder)
{
    for (Node* anak : folderAktif->daftar_anak){
        if (anak->nama == namaSubFolder)
            if (anak->tipe == FOLDER) {                
                std::cout << "[SUKSES] Berhasil masuk ke folder '";
                std::cout << namaSubFolder;
                std::cout << "\n\n";
                return anak;
            } else {
                std::cout << "[GAGAL] '";
                std::cout << namaSubFolder;
                std::cout << "' adalah File, bukan Folder.\n\n";
                return folderAktif;
        }
    }

    std::cout << "[ERROR] Folder '";
    std::cout << namaSubFolder;
    std::cout << "' tidak ditemukan.\n\n";
    return folderAktif;
}

int main()
{
    Node* currentDirectory = new Node{
        "C:", 
        FOLDER, 
        0, 
        nullptr
    };

    int pilihanMenu;
    std::string namaInput;
    int ukuranInput;

    while (true)
    {
        std::cout << "===============\n";
        std::cout << "Directory ";
        std::cout << currentDirectory->nama << "\n";
        std::cout << "===============\n";
        std::cout << "1. Lihat isi folder\n";
        std::cout << "2. Masuk ke subfolder\n";
        std::cout << "3. Kembali ke Folder atas\n";
        std::cout << "4. Buat Folder\n";
        std::cout << "5. Buat File\n";
        std::cout << "6. Lihat seluruh folder\n";
        std::cout << "0. Keluar\n";
        std::cout << "Pilih menu (1-6): ";
        std::cin >> pilihanMenu;

        if (pilihanMenu == 1){
            cetakIsiFolderAktif(currentDirectory);
        }

        if (pilihanMenu == 2){
            std::cout << "Ketik nama subfolder tujuan: ";
            std::cin >> namaInput;
            currentDirectory = toSubFolder(currentDirectory, namaInput);
        }

        if (pilihanMenu == 3){
            if (currentDirectory != nullptr){
                currentDirectory = currentDirectory->parent;
                std::cout << "[SUKSES] ke folder atas.\n\n";
            } else {
                std::cout << "[WARN] Sudah di ROOT\n\n";
            }
        }

        if (pilihanMenu == 4){
            std::cout << "Ketik nama Folder baru: ";
            std::cin >> namaInput;

            buatNode(
                currentDirectory,
                namaInput,
                FOLDER
            );

            std::cout << "[SUKSES] Folder dibuat di dalam ";
            std::cout << currentDirectory->nama;
            std::cout << "\n\n";
        }

        if (pilihanMenu == 5){
            std::cout << "Ketik nama File baru: ";
            std::cin >> namaInput;

            buatNode(
                currentDirectory,
                namaInput,
                FILE_DATA,
                125
            );
            
            std::cout << "[SUKSES] File dibuat di dalam ";
            std::cout << currentDirectory->nama;
            std::cout << "\n\n";
        }

        if (pilihanMenu == 6){
            cetakSeluruhFolder(currentDirectory);
        }

        if (pilihanMenu == 0){
            break;
        }
    }

    return 0;
}