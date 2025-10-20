#include <iostream>
#include <cctype>
using namespace std;

struct Node {
    string nama;
    string noHP;
    Node* left;
    Node* right;
    Node(string n, string hp) : nama(n), noHP(hp), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, string nama, string noHP) {
    if (!root) return new Node(nama, noHP);
    if (nama < root->nama)
        root->left = insertNode(root->left, nama, noHP);
    else if (nama > root->nama)
        root->right = insertNode(root->right, nama, noHP);
    return root;
}

bool searchNode(Node* root, string nama) {
    if (!root) return false;
    if (root->nama == nama) return true;
    if (nama < root->nama)
        return searchNode(root->left, nama);
    return searchNode(root->right, nama);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->nama << " - " << root->noHP << endl;
    inorder(root->right);
}

string findMin(Node* root) {
    if (!root) return "-";
    while (root->left) root = root->left;
    return root->nama;
}

string findMax(Node* root) {
    if (!root) return "-";
    while (root->right) root = root->right;
    return root->nama;
}

int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int sumPhoneDigits(Node* root) {
    if (!root) return 0;
    int sum = 0;
    for (char c : root->noHP)
        if (isdigit(c)) sum += c - '0';
    return sum + sumPhoneDigits(root->left) + sumPhoneDigits(root->right);
}

int main() {
    Node* root = nullptr;
    root = insertNode(root, "Jeje", "081234567890");
    root = insertNode(root, "Reva", "081223344556");
    root = insertNode(root, "Wulan", "081399988877");
    root = insertNode(root, "Ledi", "081578945612");
    root = insertNode(root, "Kadek", "081234112233");

    int pilih;
    string nama;

    do {
        cout << "\n=== BUKU KONTAK HARIAN ===\n";
        cout << "1. Tambah Kontak (otomatis)\n";
        cout << "2. Cari Kontak\n";
        cout << "3. Tampilkan Semua (A-Z)\n";
        cout << "4. Kontak Pertama (Min)\n";
        cout << "5. Kontak Terakhir (Max)\n";
        cout << "6. Jumlah Kontak\n";
        cout << "7. Total Digit Nomor HP\n";
        cout << "8. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Kontak sudah diisi otomatis.\n";
        } 
        else if (pilih == 2) {
            cout << "Masukkan nama kontak yang dicari: ";
            cin >> nama;
            cout << (searchNode(root, nama) ? "Kontak ditemukan\n" : "Kontak tidak ditemukan\n");
        } 
        else if (pilih == 3) {
            cout << "\n-- Daftar Kontak (A-Z) --\n";
            inorder(root);
        } 
        else if (pilih == 4) {
            cout << "Kontak pertama (A-Z): " << findMin(root) << endl;
        } 
        else if (pilih == 5) {
            cout << "Kontak terakhir (Z-A): " << findMax(root) << endl;
        } 
        else if (pilih == 6) {
            cout << "Jumlah kontak: " << countNodes(root) << endl;
        } 
        else if (pilih == 7) {
            cout << "Total digit dari semua nomor HP: " << sumPhoneDigits(root) << endl;
        }

    } while (pilih != 8);

    return 0;
} 