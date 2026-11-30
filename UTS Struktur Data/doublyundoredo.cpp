#include <iostream>
#include <string>

using namespace std;

// Struktur Node untuk menyimpan setiap versi/state dokumen
struct StateNode {
    string isiDokumen;
    string keteranganAksi;
    StateNode* prev;
    StateNode* next;
};

class EditorUndoRedo {
private:
    StateNode* head;
    StateNode* current;

    // Menghapus semua node setelah 'node' (dipakai saat membuat aksi baru setelah Undo)
    void hapusRiwayatDepan(StateNode* node) {
        if (node == nullptr) return;
        StateNode* temp = node->next;
        while (temp != nullptr) {
            StateNode* hapus = temp;
            temp = temp->next;
            delete hapus;
        }
        node->next = nullptr;
    }

public:
    EditorUndoRedo() {
        // State awal (dokumen kosong)
        head = new StateNode{"", "Dokumen Kosong (Awal)", nullptr, nullptr};
        current = head;
    }

    ~EditorUndoRedo() {
        StateNode* temp = head;
        while (temp != nullptr) {
            StateNode* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    // 1. Menambah kata/kalimat baru ke akhir dokumen
    void tambahTeks(string teksBaru) {
        hapusRiwayatDepan(current);
        string hasilTeks = current->isiDokumen.empty()
                           ? teksBaru
                           : current->isiDokumen + " " + teksBaru;

        StateNode* baru = new StateNode{
            hasilTeks,
            "Tambah: \"" + teksBaru + "\"",
            current,
            nullptr
        };
        current->next = baru;
        current = baru;
        cout << "[OK] Teks ditambahkan.\n";
    }

    // 2. Mengganti keseluruhan isi dokumen
    void gantiTeks(string teksPengganti) {
        hapusRiwayatDepan(current);
        StateNode* baru = new StateNode{
            teksPengganti,
            "Ubah ke: \"" + teksPengganti + "\"",
            current,
            nullptr
        };
        current->next = baru;
        current = baru;
        cout << "[OK] Isi dokumen diperbarui.\n";
    }

    // 3. Operasi Undo (geser pointer current ke prev)
    void undo() {
        if (current->prev == nullptr) {
            cout << "[!] Gagal Undo: Sudah berada pada kondisi paling awal.\n";
            return;
        }
        current = current->prev;
        cout << "[<- UNDO] Kembali ke -> " << current->keteranganAksi << "\n";
    }

    // 4. Operasi Redo (geser pointer current ke next)
    void redo() {
        if (current->next == nullptr) {
            cout << "[!] Gagal Redo: Sudah berada pada kondisi paling terbaru.\n";
            return;
        }
        current = current->next;
        cout << "[-> REDO] Maju ke -> " << current->keteranganAksi << "\n";
    }

    // 5. Menampilkan kondisi dokumen aktif dan status pointer prev/next
    void tampilkanStatus() {
        cout << "\n================ STATUS DOKUMEN AKTIF ================\n";
        cout << "Isi Dokumen : \"" << current->isiDokumen << "\"\n";
        cout << "State Aktif : " << current->keteranganAksi << "\n";
        cout << "Status Undo : " << (current->prev != nullptr ? "Tersedia (prev != NULL)" : "Tidak tersedia") << "\n";
        cout << "Status Redo : " << (current->next != nullptr ? "Tersedia (next != NULL)" : "Tidak tersedia") << "\n";
        cout << "======================================================\n";
    }

    // 6. Menampilkan daftar lengkap riwayat perubahan dokumen
    void tampilkanRiwayat() {
        cout << "\n================ RIWAYAT PERUBAHAN DOKUMEN ================\n";
        StateNode* temp = head;
        int versi = 0;
        bool sudahLewatCurrent = false;

        while (temp != nullptr) {
            string statusPosisi;
            if (temp == current) {
                statusPosisi = " <-- [AKTIF / CURRENT]";
                sudahLewatCurrent = true;
            } else if (!sudahLewatCurrent) {
                statusPosisi = " (Riwayat Undo)";
            } else {
                statusPosisi = " (Riwayat Redo)";
            }

            cout << "Versi " << versi << " | " << temp->keteranganAksi << statusPosisi << "\n";
            cout << "   Isi Dokumen : \"" << temp->isiDokumen << "\"\n";
            if (temp->next != nullptr) {
                cout << "   --------------------------------------------------------\n";
            }

            temp = temp->next;
            versi++;
        }
        cout << "===========================================================\n";
    }

    // 7. Visualisasi rantai Doubly Linked List di memori
    void tampilkanVisualisasiList() {
        cout << "\n--- VISUALISASI RANTAI DOUBLY LINKED LIST ---\n";
        StateNode* temp = head;
        int idx = 0;
        while (temp != nullptr) {
            if (temp == current) {
                cout << " [[CURRENT -> S" << idx << ": " << temp->keteranganAksi << "]] ";
            } else {
                cout << " (S" << idx << ": " << temp->keteranganAksi << ") ";
            }
            if (temp->next != nullptr) {
                cout << "<==> ";
            }
            temp = temp->next;
            idx++;
        }
        cout << "\n---------------------------------------------\n";
    }
};

int main() {
    EditorUndoRedo editor;
    int pilihan;

    do {
        editor.tampilkanStatus();
        cout << "1. Tambah Teks ke Dokumen\n";
        cout << "2. Ganti Seluruh Teks Dokumen\n";
        cout << "3. Undo (Batalkan Perubahan)\n";
        cout << "4. Redo (Kembalikan Perubahan)\n";
        cout << "5. Lihat Riwayat Perubahan\n";
        cout << "6. Lihat Visualisasi Doubly Linked List\n";
        cout << "0. Keluar\n";
        cout << "Pilih aksi: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Masukkan angka menu yang valid.\n";
            pilihan = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        if (pilihan == 1) {
            string teks;
            cout << "Masukkan teks tambahan: ";
            getline(cin, teks);
            editor.tambahTeks(teks);
        } else if (pilihan == 2) {
            string teks;
            cout << "Masukkan teks pengganti: ";
            getline(cin, teks);
            editor.gantiTeks(teks);
        } else if (pilihan == 3) {
            editor.undo();
        } else if (pilihan == 4) {
            editor.redo();
        } else if (pilihan == 5) {
            editor.tampilkanRiwayat();
        } else if (pilihan == 6) {
            editor.tampilkanVisualisasiList();
        } else if (pilihan != 0) {
            cout << "[!] Pilihan menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    return 0;
}