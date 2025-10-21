#include <iostream>
#include <string>
using namespace std;

struct Mahasiswa {
    int npm;
    string nama;
    Mahasiswa* left;
    Mahasiswa* right;
    Mahasiswa(int n, string nm) : npm(n), nama(nm), left(nullptr), right(nullptr) {}
};

Mahasiswa* insertNode(Mahasiswa* root, int npm, string nama) {
    if (!root) return new Mahasiswa(npm, nama);
    if (npm < root->npm) root->left = insertNode(root->left, npm, nama);
    else if (npm > root->npm) root->right = insertNode(root->right, npm, nama);
    return root;
}

Mahasiswa* findMinNode(Mahasiswa* root) {
    while (root && root->left) root = root->left;
    return root;
}

Mahasiswa* deleteNode(Mahasiswa* root, int npm) {
    if (!root) return nullptr;
    if (npm < root->npm) root->left = deleteNode(root->left, npm);
    else if (npm > root->npm) root->right = deleteNode(root->right, npm);
    else {
        if (!root->left && !root->right) { delete root; return nullptr; }
        else if (!root->left) { Mahasiswa* temp = root->right; delete root; return temp; }
        else if (!root->right) { Mahasiswa* temp = root->left; delete root; return temp; }
        else {
            Mahasiswa* succ = findMinNode(root->right);
            root->npm = succ->npm;
            root->nama = succ->nama;
            root->right = deleteNode(root->right, succ->npm);
        }
    }
    return root;
}

int countMahasiswa(Mahasiswa* root) {
    if (!root) return 0;
    return 1 + countMahasiswa(root->left) + countMahasiswa(root->right);
}

int main() {
    Mahasiswa* root = nullptr;
    int pilih;
    
    do {
        cout << "\n=== SISTEM DATA MAHASISWA (BST) ===\n";
        cout << "1. Tambah Data Mahasiswa\n";
        cout << "2. Hapus Data Mahasiswa\n";
        cout << "3. Hitung Total Mahasiswa\n";
        cout << "4. Keluar\n";
        cout << "Pilih: "; cin >> pilih;

        if (pilih == 1) {
            int npm; string nama;
            cout << "Masukkan NPM  : "; cin >> npm;
            cout << "Masukkan Nama : "; cin.ignore(); getline(cin, nama);
            root = insertNode(root, npm, nama);
            cout << "Data mahasiswa berhasil ditambahkan.\n";
        }
        else if (pilih == 2) {
            int npm;
            cout << "Masukkan NPM yang akan dihapus: "; cin >> npm;
            root = deleteNode(root, npm);
            cout << "Jika data ditemukan, mahasiswa telah dihapus.\n";
        }
        else if (pilih == 3) {
            cout << "Total mahasiswa terdaftar: " << countMahasiswa(root) << endl;
        }

    } while (pilih != 4);

    cout << "Program selesai.\n";
    return 0;
}
