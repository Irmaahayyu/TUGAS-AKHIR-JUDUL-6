#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node {
    long long npm;
    int nilai;
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

int hashFunction(long long npm) {
    return (npm % SIZE + SIZE) % SIZE;
}

void insert(Node* table[], long long npm, int nilai) {
    int index = hashFunction(npm);
    Node* newNode = new Node;
    newNode->npm = npm;
    newNode->nilai = nilai;
    newNode->next = table[index];
    table[index] = newNode;
}

Node* search(Node* table[], long long npm) {
    int index = hashFunction(npm);
    Node* temp = table[index];
    while (temp != nullptr) {
        if (temp->npm == npm)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

void removeKey(Node* table[], long long npm) {
    int index = hashFunction(npm);
    Node* temp = table[index];
    Node* prev = nullptr;
    while (temp != nullptr) {
        if (temp->npm == npm) {
            if (prev == nullptr)
                table[index] = temp->next;
            else
                prev->next = temp->next;
            delete temp;
            cout << "Data mahasiswa dengan NPM " << npm << " telah dihapus.\n";
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    cout << "Data mahasiswa dengan NPM " << npm << " tidak ditemukan.\n";
}

void display(Node* table[]) {
    int count = 1;
    bool dataFound = false;
    for (int i = 0; i < SIZE; i++) {
        Node* temp = table[i];
        while (temp != nullptr) {
            dataFound = true;
            cout << count << ". Mahasiswa " << count << ":\n";
            cout << "   NPM: " << temp->npm << "\n";
            cout << "   Nilai: " << temp->nilai << "\n";
            count++;
            temp = temp->next;
        }
    }
    if (!dataFound)
        cout << "Tidak ada data mahasiswa yang tersimpan.\n";
}

int main() {
    Node* table[SIZE];
    initTable(table);

    long long npm;
    int nilai, choice;

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Masukkan Data (NPM, Nilai)\n";
        cout << "2. Cari Nilai berdasarkan NPM\n";
        cout << "3. Hapus Data berdasarkan NPM\n";
        cout << "4. Tampilkan Semua Data\n";
        cout << "5. Keluar\n";
        cout << "Pilih: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Masukkan NPM: ";
            cin >> npm;
            cout << "Masukkan Nilai: ";
            cin >> nilai;
            insert(table, npm, nilai);
        } else if (choice == 2) {
            cout << "Masukkan NPM: ";
            cin >> npm;
            Node* hasil = search(table, npm);
            if (hasil != nullptr)
                cout << "Nilai mahasiswa dengan NPM " << npm << " adalah " << hasil->nilai << endl;
            else
                cout << "Data mahasiswa dengan NPM " << npm << " tidak ditemukan.\n";
        } else if (choice == 3) {
            cout << "Masukkan NPM yang akan dihapus: ";
            cin >> npm;
            removeKey(table, npm);
        } else if (choice == 4) {
            display(table);
        } else if (choice == 5) {
            break;
        } else {
            cout << "Pilihan tidak valid. Coba lagi.\n";
        }
    }

    return 0;
}
