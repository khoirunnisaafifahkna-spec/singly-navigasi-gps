#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <limits>

using namespace std;

// Fungsi bantu mengubah teks menjadi huruf kecil untuk pencarian yang fleksibel
string toLowerCase(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(tolower(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

// Fungsi bantu validasi input bilangan bulat agar program tidak error/looping
int bacaInt(const string& prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "[!] Input tidak valid. Masukkan angka bulat.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Fungsi bantu validasi input bilangan desimal
double bacaDouble(const string& prompt) {
    double nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "[!] Input tidak valid. Gunakan angka dan titik untuk desimal (contoh: 2.5).\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Struktur Node untuk setiap titik rute (Waypoint)
struct Waypoint {
    string namaLokasi;
    string instruksiArah;
    double jarakKm;
    int estimasiMenit;
    Waypoint* next;

    // Constructor eksplisit agar aman di compiler C++ versi lama maupun baru
    Waypoint(string nama, string instruksi, double jarak, int menit, Waypoint* nxt = NULL) {
        namaLokasi = nama;
        instruksiArah = instruksi;
        jarakKm = jarak;
        estimasiMenit = menit;
        next = nxt;
    }
};

class NavigasiGPS {
private:
    Waypoint* head;

public:
    NavigasiGPS() : head(NULL) {}

    // Destructor untuk membersihkan alokasi memori
    ~NavigasiGPS() {
        Waypoint* current = head;
        while (current != NULL) {
            Waypoint* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // 1. Insert Last: Menambah titik tujuan di akhir rute
    void tambahTujuan(string nama, string instruksi, double jarak, int menit) {
        Waypoint* baru = new Waypoint(nama, instruksi, jarak, menit, NULL);
        if (head == NULL) {
            head = baru;
            return;
        }
        Waypoint* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = baru;
    }

    // 2. Insert After: Menyisipkan titik transit setelah lokasi tertentu
    bool sisipkanTransit(string lokasiSebelumnya, string namaBaru, string instruksi, double jarak, int menit) {
        Waypoint* temp = head;
        string targetLower = toLowerCase(lokasiSebelumnya);

        while (temp != NULL && toLowerCase(temp->namaLokasi) != targetLower) {
            temp = temp->next;
        }
        if (temp == NULL) {
            return false;
        }

        Waypoint* baru = new Waypoint(namaBaru, instruksi, jarak, menit, temp->next);
        temp->next = baru;
        return true;
    }

    // 3. Delete Node: Menghapus titik rute yang dibatalkan
    bool hapusTitik(string targetNama) {
        if (head == NULL) return false;

        string targetLower = toLowerCase(targetNama);

        if (toLowerCase(head->namaLokasi) == targetLower) {
            Waypoint* hapus = head;
            head = head->next;
            delete hapus;
            return true;
        }

        Waypoint* prev = head;
        Waypoint* curr = head->next;
        while (curr != NULL && toLowerCase(curr->namaLokasi) != targetLower) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == NULL) return false;

        prev->next = curr->next;
        delete curr;
        return true;
    }

    // 4. Traversal: Menampilkan seluruh rute dan kalkulasi jarak/waktu
    void tampilkanRute() {
        if (head == NULL) {
            cout << "\n[!] Rute kosong. Silakan tambahkan titik tujuan.\n";
            return;
        }

        cout << "\n==================== DAFTAR RUTE GPS ====================\n";
        Waypoint* temp = head;
        int nomor = 1;
        double totalJarak = 0;
        int totalWaktu = 0;

        while (temp != NULL) {
            cout << nomor << ". " << temp->namaLokasi
                 << " (" << fixed << setprecision(1) << temp->jarakKm << " km | "
                 << temp->estimasiMenit << " mnt)\n";
            cout << "   Instruksi: " << temp->instruksiArah << "\n";
            if (temp->next != NULL) {
                cout << "      |\n      v\n";
            }
            totalJarak += temp->jarakKm;
            totalWaktu += temp->estimasiMenit;
            temp = temp->next;
            nomor++;
        }
        cout << "---------------------------------------------------------\n";
        cout << "Total Jarak: " << fixed << setprecision(1) << totalJarak
             << " km | Total Estimasi Waktu: " << totalWaktu << " menit\n";
        cout << "=========================================================\n";
    }

    // 5. Simulasi Perjalanan Maju mengikuti pointer next
    void simulasiPerjalanan() {
        if (head == NULL) {
            cout << "\n[!] Tidak ada rute untuk dinavigasikan.\n";
            return;
        }

        Waypoint* posisi = head;
        int langkah = 1;
        cout << "\n>>> MEMULAI NAVIGASI GPS <<<\n";
        while (posisi != NULL) {
            cout << "\n[Checkpoint " << langkah << "] Lokasi Saat Ini: " << posisi->namaLokasi << "\n";
            cout << "Arah Navigasi : " << posisi->instruksiArah << "\n";
            cout << "Jarak Segmen  : " << posisi->jarakKm << " km (" << posisi->estimasiMenit << " menit)\n";

            if (posisi->next != NULL) {
                cout << "Titik Berikutnya -> " << posisi->next->namaLokasi << "\n";
                cout << "Tekan ENTER untuk lanjut ke titik berikutnya...";
                cin.get();
            } else {
                cout << "\n[SELESAI] Anda telah tiba di tujuan akhir: " << posisi->namaLokasi << "!\n";
            }
            posisi = posisi->next;
            langkah++;
        }
    }
};

int main() {
    NavigasiGPS gps;

    // Data rute awal otomatis untuk mempermudah pengujian
    gps.tambahTujuan("Kampus A", "Mulai perjalanan menuju Jl. Ahmad Yani", 0.0, 0);
    gps.tambahTujuan("Alun-Alun", "Belok kiri ke arah Jl. Pemuda", 2.5, 7);
    gps.tambahTujuan("Stasiun Kota", "Lurus sejauh 3 km, tujuan berada di kanan jalan", 3.2, 10);

    int pilihan;
    do {
        cout << "\n=== SISTEM NAVIGASI GPS (SINGLY LINKED LIST) ===\n";
        cout << "1. Tampilkan Peta Rute\n";
        cout << "2. Tambah Tujuan Akhir\n";
        cout << "3. Sisipkan Titik Transit (Rest Area/SPBU)\n";
        cout << "4. Hapus Titik Rute\n";
        cout << "5. Mulai Simulasi Navigasi\n";
        cout << "0. Keluar\n";
        pilihan = bacaInt("Pilih menu: ");

        if (pilihan == 1) {
            gps.tampilkanRute();
        } else if (pilihan == 2) {
            string nama, instruksi;
            cout << "Nama Lokasi Tujuan : "; getline(cin, nama);
            cout << "Instruksi Arah     : "; getline(cin, instruksi);
            double jarak = bacaDouble("Jarak (km)         : ");
            int menit = bacaInt("Estimasi (menit)   : ");

            gps.tambahTujuan(nama, instruksi, jarak, menit);
            cout << "[OK] Tujuan berhasil ditambahkan.\n";
        } else if (pilihan == 3) {
            string patokan, nama, instruksi;
            cout << "Sisipkan setelah lokasi : "; getline(cin, patokan);
            cout << "Nama Titik Transit      : "; getline(cin, nama);
            cout << "Instruksi Arah          : "; getline(cin, instruksi);
            double jarak = bacaDouble("Jarak (km)              : ");
            int menit = bacaInt("Estimasi (menit)        : ");

            if (gps.sisipkanTransit(patokan, nama, instruksi, jarak, menit)) {
                cout << "[OK] Titik transit berhasil disisipkan.\n";
            } else {
                cout << "[!] Lokasi patokan tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            string target;
            cout << "Nama lokasi yang akan dihapus: "; getline(cin, target);
            if (gps.hapusTitik(target)) {
                cout << "[OK] Titik rute berhasil dihapus.\n";
            } else {
                cout << "[!] Lokasi tidak ditemukan.\n";
            }
        } else if (pilihan == 5) {
            gps.simulasiPerjalanan();
        } else if (pilihan != 0) {
            cout << "[!] Pilihan menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    return 0;
}