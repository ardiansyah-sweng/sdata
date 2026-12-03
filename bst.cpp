#include <iostream>
#include <string>

using namespace std;

struct Buku {
    unsigned long kodeHash; // Menggantikan kode manual, dihasilkan dari hash judul
    string judul;
    string pengarang;
};

struct Node {
    Buku data;
    Node* left;
    Node* right;
};

// Fungsi Hash DJB2: Mengubah string (judul) menjadi angka unik secara acak
// Ini memastikan distribusi data di BST seimbang di dunia nyata
unsigned long hitungHash(string str) {
    unsigned long hash = 5381;
    for (char c : str) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash;
}

Node* buatNode(string judul, 
               string pengarang) {
    Node* nodeBaru = new Node();
    nodeBaru->data.kodeHash = hitungHash(judul);
    nodeBaru->data.judul = judul;
    nodeBaru->data.pengarang = pengarang;
    nodeBaru->left = nullptr;
    nodeBaru->right = nullptr;
    return nodeBaru;
}

// Proses insert kini otomatis menggunakan nilai hash dari judul sebagai kunci
Node* insert(Node* root, 
             string judul, 
             string pengarang) 
{
    
    unsigned long kodeHashBaru = hitungHash(judul);

    if (root == nullptr) {
        
        cout << "Buku \"" << judul;
        cout << "(" << kodeHashBaru << ")";
        cout << "\" berhasil dibuat sebagai node baru.\n";
        return buatNode(judul, pengarang);

    }

    if (kodeHashBaru < root->data.kodeHash) {

        root->left = insert(root->left, 
                            judul, 
                            pengarang);
        cout << "Buku \"" << judul;
        cout << "\" berhasil disisipkan di sebelah kiri ";
        cout << "node dengan Hash ID: ";
        cout << root->data.kodeHash;
        cout << " (" << root->data.judul << ")" << ".\n";

    } else if (kodeHashBaru > root->data.kodeHash) {

        root->right = insert(root->right, 
                            judul, 
                            pengarang);
        cout << "Buku \"" << judul;
        cout << "\" berhasil disisipkan di sebelah kanan ";
        cout << "node dengan Hash ID: ";
        cout << root->data.kodeHash;
        cout << " (" << root->data.judul << ")" << ".\n";

    } else {
        
        cout << "Buku \"" << judul;
        cout << "\" sudah ada dalam sistem ";
        cout << "(Hash bentrok/duplikat).\n";

    }

    return root;
}

// Pencarian buku berdasarkan judul (judul dicari hash-nya terlebih dahulu)
Node* cariBerdasarkanJudul(Node* root, string judul) {
    unsigned long hashCari = hitungHash(judul);

    if (root == nullptr || root->data.kodeHash == hashCari) {
        return root;
    }

    if (hashCari < root->data.kodeHash) {
        return cariBerdasarkanJudul(root->left, judul);
    }

    return cariBerdasarkanJudul(root->right, judul);
}

void inOrder(Node* root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << "Hash ID: " << root->data.kodeHash 
             << " | Judul: " << root->data.judul 
             << " | Pengarang: " << root->data.pengarang << "\n";
        inOrder(root->right);
    }
}

int main() {
    Node* root = nullptr;

    // Memasukkan data buku (Tanpa perlu menuliskan kode angka manual)
    root = insert(root, "Bumi Manusia", "Pramoedya Ananta Toer");
    root = insert(root, "Laskar Pelangi", "Andrea Hirata");
    root = insert(root, "Negeri 5 Menara", "A. Fuadi");
    root = insert(root, "Pulang", "Leila S. Chudori");

    // Menampilkan semua buku (Urut berdasarkan nilai Hash)
    cout << "=== DAFTAR BUKU DI PERPUSTAKAAN (Urut Berdasarkan Hash) ===\n";
    inOrder(root);
    cout << "\n";

    // Pencarian data buku langsung mengetikkan judulnya
    string judulDicari = "Negeri 5 Menara";
    cout << "=== PENCARIAN BUKU ===\n";
    cout << "Mencari buku: \"" << judulDicari << "\"\n";
    
    Node* hasilCari = cariBerdasarkanJudul(root, judulDicari);
    
    if (hasilCari != nullptr) {
        cout << "Buku Ditemukan!\n";
        cout << "ID Hash   : " << hasilCari->data.kodeHash << "\n";
        cout << "Pengarang : " << hasilCari->data.pengarang << "\n";
    } else {
        cout << "Buku \"" << judulDicari << "\" tidak ditemukan.\n";
    }

    return 0;
}
