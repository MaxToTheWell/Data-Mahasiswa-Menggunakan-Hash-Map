#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10; // ukuran tabel hash

struct Mahasiswa {
    string nama;
    string jurusan;
};

struct Node {
    int nim;
    Mahasiswa data;
    Node* next;
};

// fungsi inisialisasi tabel hash
void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

// fungsi hash sederhana
int hashFunction(int nim) {
    return nim % SIZE;
}

// fungsi untuk menambah data mahasiswa ke hash map
void insert(Node* table[], int nim, string nama, string jurusan) {
    int index = hashFunction(nim);
    Node* newNode = new Node;
    newNode->nim = nim;
    newNode->data.nama = nama;
    newNode->data.jurusan = jurusan;
    newNode->next = table[index];
    table[index] = newNode;
}

// fungsi untuk mencari data mahasiswa berdasarkan NIM
Node* search(Node* table[], int nim) {
    int index = hashFunction(nim);
    Node* current = table[index];
    while (current != nullptr) {
        if (current->nim == nim)
            return current;
        current = current->next;
    }
    return nullptr;
}

// fungsi untuk menampilkan semua data mahasiswa
void display(Node* table[]) {
    cout << "\n=== Data Mahasiswa dalam Hash Map ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "[" << i << "] ";
        Node* temp = table[i];
        while (temp != nullptr) {
            cout << "NIM: " << temp->nim << ", Nama: " << temp->data.nama
                 << ", Jurusan: " << temp->data.jurusan << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
}

// fungsi utama
int main() {
    Node* table[SIZE];
    initTable(table);

    // memasukkan data mahasiswa
    insert(table, 23001, "Maxwel", "Teknik Informatika");
    insert(table, 23012, "Satriyo", "Teknik Informatika");
    insert(table, 23023, "Rizky", "Teknik Informatika");
    insert(table, 23034, "Nayaka", "Teknik Elektro");

    // menampilkan seluruh data
    display(table);

    // mencari mahasiswa berdasarkan NIM
    int cariNIM;
    cout << "\nMasukkan NIM yang ingin dicari: ";
    cin >> cariNIM;

    Node* hasil = search(table, cariNIM);
    if (hasil != nullptr) {
        cout << "\nMahasiswa ditemukan:\n";
        cout << "NIM: " << hasil->nim << "\n";
        cout << "Nama: " << hasil->data.nama << "\n";
        cout << "Jurusan: " << hasil->data.jurusan << "\n";
    } else {
        cout << "\nData mahasiswa dengan NIM tersebut tidak ditemukan.\n";
    }

    return 0;
}
