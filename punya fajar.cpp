#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <limits>
#include <iomanip>
#include <algorithm>

using namespace std;

const string FILE_DATA = "data_kebun_binatang_v2.txt";

struct Binatang {
    string nama;
    int tarif;
    int jumlahKunjungan;
};

// --- FUNGSI BANTUAN (HELPER) ---

/**
 * @brief Memecah string berdasarkan delimiter.
 * Contoh: "Singa|20000" -> dipisah jadi "Singa" dan "20000"
 */
Binatang parseBinatang(string rawData) {
    Binatang b;
    b.jumlahKunjungan = 0; // Reset kunjungan awal
    size_t delimiterPos = rawData.find('|');

    if (delimiterPos != string::npos) {
        b.nama = rawData.substr(0, delimiterPos);
        try {
            b.tarif = stoi(rawData.substr(delimiterPos + 1));
        } catch (...) {
            b.tarif = 0;
        }
    } else {
        b.nama = rawData;
        b.tarif = 0; // Default jika tidak ada tarif
    }
    return b;
}

// --- FUNGSI MANAJEMEN FILE ---

void simpanDataKeFile(const map<string, vector<Binatang>>& dataKebun) {
    ofstream file(FILE_DATA);
    if (file.is_open()) {
        for (const auto& pair : dataKebun) {
            file << pair.first << ":"; // Tulis Wilayah

            // Tulis daftar binatang: Nama|Tarif,Nama|Tarif
            for (size_t i = 0; i < pair.second.size(); ++i) {
                file << pair.second[i].nama << "|" << pair.second[i].tarif;
                if (i != pair.second.size() - 1) {
                    file << ","; // Pemisah antar binatang
                }
            }
            file << endl;
        }
        file.close();
    } else {
        cerr << "❌ Gagal menyimpan file." << endl;
    }
}

map<string, vector<Binatang>> bacaDataDariFile() {
    map<string, vector<Binatang>> dataKebun;
    ifstream file(FILE_DATA);

    if (file.is_open()) {
        string baris;
        while (getline(file, baris)) {
            size_t posTitikDua = baris.find(':');
            if (posTitikDua != string::npos) {
                string wilayah = baris.substr(0, posTitikDua);
                string isi = baris.substr(posTitikDua + 1);

                vector<Binatang> listBinatang;
                if (!isi.empty()) {
                    stringstream ss(isi);
                    string segment;
                    while (getline(ss, segment, ',')) {
                        listBinatang.push_back(parseBinatang(segment));
                    }
                }
                dataKebun[wilayah] = listBinatang;
            }
        }
        file.close();
    }
    return dataKebun;
}

// --- FUNGSI UTAMA ---

void tampilkanData(const map<string, vector<Binatang>>& dataKebun) {
    cout << "\n=======================================================" << endl;
    cout << "           📋 DAFTAR HEWAN & TARIF 📋" << endl;
    cout << "=======================================================" << endl;
    if (dataKebun.empty()) {
        cout << "Data kosong." << endl;
    } else {
        for (const auto& pair : dataKebun) {
            cout << "📍 WILAYAH: " << pair.first << endl;
            if (pair.second.empty()) {
                cout << "   (Belum ada hewan)" << endl;
            } else {
                cout << "   --------------------------------------------" << endl;
                cout << "   | " << left << setw(20) << "Nama Hewan"
                     << "| " << right << setw(15) << "Tarif (Rp)" << " |" << endl;
                cout << "   --------------------------------------------" << endl;
                for (const auto& b : pair.second) {
                    cout << "   | " << left << setw(20) << b.nama
                         << "| " << right << setw(15) << b.tarif << " |" << endl;
                }
            }
            cout << endl;
        }
    }
}

void tambahData(map<string, vector<Binatang>>& dataKebun) {
    string wilayah;
    Binatang bBaru;

    cout << "\n--- ➕ TAMBAH HEWAN & TARIF ---" << endl;

    // 1. Pilih Wilayah
    int i = 1;
    for (const auto& pair : dataKebun) {
        cout << "[" << i++ << "] " << pair.first << endl;
    }
    cout << "[0] Wilayah Baru" << endl;
    cout << "Pilihan: ";

    int pil;
    if (!(cin >> pil)) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input salah." << endl; return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (pil > 0 && pil <= dataKebun.size()) {
        auto it = dataKebun.begin();
        advance(it, pil - 1);
        wilayah = it->first;
    } else if (pil == 0) {
        cout << "Nama Wilayah Baru: ";
        getline(cin, wilayah);
        if (dataKebun.find(wilayah) == dataKebun.end()) dataKebun[wilayah] = {};
    } else {
        return;
    }

    // 2. Input Hewan
    cout << "Nama Hewan: ";
    getline(cin, bBaru.nama);
    cout << "Tarif Pendapatan Harian per Pengunjung (Rp): ";
    cin >> bBaru.tarif;
    bBaru.jumlahKunjungan = 0;

    dataKebun[wilayah].push_back(bBaru);
    simpanDataKeFile(dataKebun); // Simpan Permanen
    cout << "✅ Data berhasil disimpan!" << endl;
}

void hapusData(map<string, vector<Binatang>>& dataKebun) {
    if (dataKebun.empty()) return;
    cout << "\n--- 🗑 HAPUS DATA ---" << endl;
    cout << "1. Hapus Wilayah\n2. Hapus Hewan\nPilihan: ";
    int p; cin >> p; cin.ignore();

    if (p == 1) {
        cout << "Nama Wilayah yg dihapus: ";
        string w; getline(cin, w);
        if (dataKebun.erase(w)) {
            simpanDataKeFile(dataKebun);
            cout << "Wilayah terhapus." << endl;
        } else cout << "Wilayah tidak ditemukan." << endl;
    } else if (p == 2) {
        cout << "Nama Wilayah: ";
        string w; getline(cin, w);
        if (dataKebun.count(w)) {
            cout << "Nama Hewan yg dihapus: ";
            string h; getline(cin, h);
            vector<Binatang>& vec = dataKebun[w];
            bool found = false;

            // Loop manual untuk menghapus (bisa diganti remove_if jika mau memanfaatkan <algorithm>)
            for (auto it = vec.begin(); it != vec.end(); ++it) {
                if (it->nama == h) {
                    vec.erase(it);
                    found = true;
                    break;
                }
            }
            if (found) {
                simpanDataKeFile(dataKebun);
                cout << "Hewan terhapus." << endl;
            } else cout << "Hewan tidak ditemukan." << endl;
        }
    }
}

/**
 * @brief Fungsi Baru: Menghitung Pendapatan Harian
 * Meminta input tanggal, lalu input jumlah pengunjung per hewan.
 */
void hitungPendapatanHarian(map<string, vector<Binatang>>& dataKebun) {
    if (dataKebun.empty()) {
        cout << "⚠ Data kosong. Tambahkan hewan dan tarif dulu." << endl;
        return;
    }

    string hari, tanggal;
    cout << "\n=============================================" << endl;
    cout << "       💰 HITUNG PENDAPATAN HARIAN 💰" << endl;
    cout << "=============================================" << endl;
    cout << "Masukkan Hari    : "; getline(cin, hari);
    cout << "Masukkan Tanggal : "; getline(cin, tanggal);

    cout << "\n--- Input Data Pengunjung ---" << endl;

    long long totalPendapatanHarian = 0; // Menggunakan long long agar muat angka besar

    // Loop setiap wilayah
    for (auto& pair : dataKebun) {
        cout << "\nWilayah: " << pair.first << endl;
        // Loop setiap hewan di wilayah tersebut
        for (auto& b : pair.second) {
            cout << "   👉 Jumlah pengunjung untuk [" << b.nama << "] (Tarif: Rp" << b.tarif << "): ";
            while (!(cin >> b.jumlahKunjungan)) {
                cout << "      Input harus angka. Coba lagi: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            // Hitung subtotal
            totalPendapatanHarian += (long long)b.jumlahKunjungan * b.tarif;
        }
    }

    // Bersihkan buffer setelah input angka banyak
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // TAMPILKAN LAPORAN
    cout << "\n\n";
    cout << "=======================================================" << endl;
    cout << "             LAPORAN KEUANGAN KEBUN BINATANG" << endl;
    cout << "Hari/Tgl : " << hari << ", " << tanggal << endl;
    cout << "=======================================================" << endl;
    cout << left << setw(20) << "Hewan"
         << right << setw(10) << "Tarif"
         << right << setw(12) << "Pengunjung"
         << right << setw(15) << "Subtotal" << endl;
    cout << "-------------------------------------------------------" << endl;

    for (const auto& pair : dataKebun) {
        for (const auto& b : pair.second) {
            long long subtotal = (long long)b.jumlahKunjungan * b.tarif;
            if (b.jumlahKunjungan > 0) { // Hanya tampilkan yang ada pengunjung
                cout << left << setw(20) << b.nama
                     << right << setw(10) << b.tarif
                     << right << setw(12) << b.jumlahKunjungan
                     << right << setw(15) << subtotal << endl;
            }
        }
    }
    cout << "-------------------------------------------------------" << endl;
    cout << left << setw(42) << "TOTAL PENDAPATAN BERSIH:"
         << right << setw(15) << totalPendapatanHarian << endl;
    cout << "=======================================================" << endl;

    cout << "\nTekan Enter untuk kembali ke menu..." << endl;
    cin.get();
}

void menuUtama(map<string, vector<Binatang>>& dataKebun) {
    int pilihan;

    cout << "\n=============================================" << endl;
    cout << "         🏠 MENU UTAMA MANAJEMEN" << endl;
    cout << "=============================================" << endl;
    cout << "1. Tampilkan Data Hewan & Tarif" << endl;
    cout << "2. Tambah Data (Hewan & Tarif)" << endl;
    cout << "3. Hapus Data" << endl;
    cout << "4. Operasional Harian (Hitung Pendapatan)" << endl;
    cout << "5. Exit" << endl;
    cout << "---------------------------------------------" << endl;
    cout << "Pilihan: ";

    if (!(cin >> pilihan)) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        menuUtama(dataKebun); return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (pilihan) {
        case 1: tampilkanData(dataKebun); break;
        case 2: tambahData(dataKebun); break;
        case 3: hapusData(dataKebun); break;
        case 4: hitungPendapatanHarian(dataKebun); break;
        case 5:
            cout << "\n=============================================" << endl;
            cout << "data made by : Giputra Fajar Fattah Al Amien" << endl;
            cout << "NRP 5009251147" << endl;
            cout << "Engineering Physics" << endl;
            cout << "=============================================" << endl;
            return;
        default: cout << "Pilihan salah." << endl; break;
    }
    menuUtama(dataKebun);
}

int main() {
    map<string, vector<Binatang>> data = bacaDataDariFile();
    menuUtama(data);
    return 0;
}