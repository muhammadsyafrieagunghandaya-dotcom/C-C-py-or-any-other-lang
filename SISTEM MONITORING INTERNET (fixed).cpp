#include <iostream>
#include <fstream>
using namespace std;

#define MAX 100

float speedList[MAX];
int countData = 0;

// ----------------- MENU 1: INPUT DATA -----------------
void inputSpeed() {
    if (countData >= MAX) {
        cout << "Data penuh, tidak bisa menambah lagi!\n";
        return;
    }

    float nilai;
    cout << "Masukkan kecepatan internet (Mbps): ";
    cin >> nilai;

    speedList[countData] = nilai;
    countData++;

    cout << "Data berhasil ditambahkan!\n\n";
}

// ----------------- MENU 2: TAMPILKAN DATA -----------------
void showData() {
    if (countData == 0) {
        cout << "Belum ada data!\n\n";
        return;
    }

    cout << "Data Kecepatan Internet:\n";
    for (int i = 0; i < countData; i++) {
        cout << i + 1 << ". " << speedList[i] << " Mbps\n";
    }
    cout << endl;
}

// ----------------- MENU 3: INSERTION SORT -----------------
void insertionSort() {
    for (int i = 1; i < countData; i++) {
        float key = speedList[i];
        int j = i - 1;

        while (j >= 0 && speedList[j] > key) {
            speedList[j + 1] = speedList[j];
            j--;
        }

        speedList[j + 1] = key;
    }

    cout << "Data berhasil diurutkan dari lambat -> cepat.\n\n";
}

// ----------------- MENU 4: HAPUS DATA -----------------
bool isEmpty(){            
    if(countData == 0){
        return true;
    } else {
        return false;
    }
}

void decreaseSpeed(){
    if(!isEmpty()){
        countData--;
        cout << "Data berhasil dihapus\n\n";
    } else if(isEmpty()){
        cout << "Data kosong!\n\n";
    }
}

// ----------------- MENU 5: STATISTIK -----------------
void statistik(float &rata, float &maks, float &min, float &fluktuasi) {
    if (countData == 0) {
        rata = maks = min = fluktuasi = 0;
        return;
    }

    float sum = 0;
    maks = speedList[0];
    min = speedList[0];

    for (int i = 0; i < countData; i++) {
        float v = speedList[i];
        sum += v;
        if (v > maks) maks = v;
        if (v < min) min = v;
    }

    rata = sum / countData;
    fluktuasi = maks - min;
}

void showStatistik() {
    if (countData == 0) {
        cout << "Belum ada data!\n\n";
        return;
    }

    float rata, maks, min, fluktuasi;
    statistik(rata, maks, min, fluktuasi);

    cout << "STATISTIK:\n";
    cout << "Rata-rata : " << rata << " Mbps\n";
    cout << "Maksimum  : " << maks << " Mbps\n";
    cout << "Minimum   : " << min  << " Mbps\n";
    cout << "Fluktuasi : " << fluktuasi << " Mbps\n\n";
}

// ----------------- MENU 6: PREDIKSI SEDERHANA -----------------
void prediksi() {
    if (countData == 0) {
        cout << "Belum ada data!\n\n";
        return;
    }

    float rata, maks, min, fluktuasi;
    statistik(rata, maks, min, fluktuasi);

    float last = speedList[countData - 1];
    float pred = (last + rata) / 2;

    cout << "Data terakhir : " << last << " Mbps\n";
    cout << "Rata-rata     : " << rata << " Mbps\n";
    cout << "Prediksi berikutnya: " << pred << " Mbps\n\n";
}

// ----------------- MENU 7: SIMPAN KE FILE -----------------
void saveToFile() {
    if (countData == 0) {
        cout << "Belum ada data untuk disimpan!\n\n";
        return;
    }

    ofstream file("laporan_kecepatan_internet.txt");

    file << "=== Laporan Kecepatan Internet ===\n\n";
    file << "Data:\n";
    for (int i = 0; i < countData; i++) {
        file << speedList[i] << " Mbps\n";
    }
    file << "\n";

    float rata, maks, min, fluktuasi;
    statistik(rata, maks, min, fluktuasi);

    file << "STATISTIK:\n";
    file << "Rata-rata : " << rata << " Mbps\n";
    file << "Maksimum  : " << maks << " Mbps\n";
    file << "Minimum   : " << min  << " Mbps\n";
    file << "Fluktuasi : " << fluktuasi << " Mbps\n\n";

    float pred = (speedList[countData - 1] + rata) / 2;
    file << "Prediksi berikutnya: " << pred << " Mbps\n";

    file << "\n=== Akhir Laporan ===\n";

    file.close();

    cout << "Laporan berhasil disimpan ke file!\n\n";
}

// ------------------------------------------------------------
int main() {
    int pilihan;


    while (true) {
        cout << "===== MONITOR KECEPATAN INTERNET =====\n";
        cout << "1. Input kecepatan internet\n";
        cout << "2. Tampilkan data\n";
        cout << "3. Urutkan nilai (insertion sort)\n";
        cout << "4. Hapus data terakhir\n";
        cout << "5. Hitung statistik\n";
        cout << "6. Prediksi kecepatan berikutnya\n";
        cout << "7. Simpan ke file (TXT)\n";
        cout << "8. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        cout << endl;

        switch (pilihan) {
            case 1: inputSpeed(); break;
            case 2: showData(); break;
            case 3: insertionSort(); break;
            case 4: decreaseSpeed(); break;
            case 5: showStatistik(); break;
            case 6: prediksi(); break;
            case 7: saveToFile(); break;
            case 8: 
                cout << "Program selesai.\n";
                return 0;
            default:
                cout << "Pilihan tidak valid!\n\n";
        }
    }
}
