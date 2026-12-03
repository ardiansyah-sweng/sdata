#include <iostream>
// #include <algorithm>

using namespace std;

// Struktur Data untuk Simpul (Node) AVL Tree
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;
};

// Fungsi pembantu untuk membuat simpul baru
Node* createNode(int key) {
    Node* node = new Node();
    node->key = key;
    node->left = nullptr;
    node->right = nullptr;
    node->height = 1; // Simpul baru awalnya ditambahkan di daun (height = 1)
    return node;
}

// Fungsi untuk mendapatkan tinggi pohon
int getHeight(Node* node) {
    if (node == nullptr) return 0;
    return node->height;
}

// Fungsi untuk mendapatkan Balance Factor dari simpul
int getBalanceFactor(Node* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Operasi Rotasi Kanan (Right Rotate)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Lakukan rotasi
    x->right = y;
    y->left = T2;

    // Perbarui tinggi simpul y dan x
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    // Kembalikan root baru
    return x;
}

// Operasi Rotasi Kiri (Left Rotate)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    // Lakukan rotasi
    y->left = x;
    x->right = T2;

    // Perbarui tinggi simpul x dan y
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    // Kembalikan root baru
    return y;
}

// Fungsi Rekursif untuk Menyisipkan (Insert) Simpul Baru
Node* insertNode(Node* node, int key) {
    // 1. Lakukan penyisipan BST standar
    if (node == nullptr) return createNode(key);

    if (key < node->key) {
        node->left = insertNode(node->left, key);
    } else if (key > node->key) {
        node->right = insertNode(node->right, key);
    } else {
        return node; // Nilai duplikat tidak diizinkan dalam BST standar
    }

    // 2. Perbarui tinggi simpul leluhur ini
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // 3. Ambil Balance Factor untuk memeriksa apakah pohon menjadi tidak seimbang
    int balance = getBalanceFactor(node);

    // 4. Jika tidak seimbang, tangani dengan 4 Kasus Rotasi:

    // Kasus Left Left (LL)
    if (balance > 1 && key < node->left->key) {
        return rightRotate(node);
    }

    // Kasus Right Right (RR)
    if (balance < -1 && key > node->right->key) {
        return leftRotate(node);
    }

    // Kasus Left Right (LR)
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Kasus Right Left (RL)
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Kembalikan pointer simpul yang tidak berubah
    return node;
}

// Fungsi untuk mencetak pohon secara In-Order (Kiri, Root, Kanan)
void inOrder(Node* root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->key << " ";
        inOrder(root->right);
    }
}

// Program Utama
int main() {
    Node* root = nullptr;

    // Menyisipkan data ke dalam AVL Tree
    // root = insertNode(root, 10);
    // root = insertNode(root, 20);
    // root = insertNode(root, 30);
    // root = insertNode(root, 40);
    // root = insertNode(root, 50);
    // root = insertNode(root, 25);

    /* Pohon AVL yang terbentuk secara otomatis akan seimbang:
             30
            /  \
           20   40
          /  \    \
         10  25   50
    */

    // cout << "Hasil pengurutan data (In-Order Traversal):" << endl;
    // inOrder(root);
    // cout << endl;

    return 0;
}
