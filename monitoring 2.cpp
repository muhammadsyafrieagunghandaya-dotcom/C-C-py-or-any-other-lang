#include <iostream>
#include <fstream>
using namespace std;

#define MAX 100

// ===================== STRUCT DATA INTERNET =====================
struct InternetData {
    string provider;
    string wilayah;
    float speed;
    float ping;
};

InternetData dataList[MAX];
int countData = 0;

// ===================== MENU 1: INPUT =====================
void inputData() {
    if (countData >= MAX) {
        cout << "Data penuh!\n\n";
        return;
    }

    cout << "Masukkan provider: ";
    cin >> dataList[countData].provider;

    cout << "Masukkan wilayah: ";
    cin >> dataList[countData].wilayah;

    cout << "Masukkan speed (Mbps): ";
    cin >> dataList[countData].speed;

    cout << "Masukkan ping (ms): ";
    cin >> dataList[countData].ping;

    countData++;
    cout << "Data berhasil ditambahkan!\n\n";
}

// ===================== MENU 2: SHOW =====================
void showData() {
    if (countData == 0) {
        cout << "Belum ada data!\n\n";
        return;
    }

    cout << "===== DATA KECEPATAN INTERNET =====\n";
    for (int i = 0; i < countData; i++) {
        cout << i+1 << ". "
             << dataList[i].provider << " | "
             << dataList[i].wilayah << " | "
             << dataList[i].speed << " Mbps | "
             << dataList[i].ping << " ms\n";
    }
    cout << endl;
}

// ===================== MENU 3: SORT (berdasarkan speed) =====================
void insertionSort() {
    for (int i = 1; i < countData; i++) {
        InternetData key = dataList[i];
        int j = i - 1;

        while (j >= 0 && dataList[j].speed > key.speed) {
            dataList[j + 1] = dataList[j];
            j--;
        }

        dataList[j + 1] = key;
    }

    cout << "Data berhasil diurutkan berdasarkan speed.\n\n";
}

// ===================== MENU 4: DELETE =====================
bool isEmpty() {
    return countData == 0;
}

void decreaseData() {
    if (!isEmpty()) {
        countData--;
        cout << "Data terakhir dihapus!\n\n";
    } else {
        cout << "Data kosong!\n\n";
    }
}

// ===================== MENU 5: Statistik =====================
void statistik(float &rata, float &maks, float &min, float &fluktuasi) {
    if (countData == 0) {
        rata = maks = min = fluktuasi = 0;
        return;
    }

    float sum = 0;
    maks = min = dataList[0].speed;

    for (int i = 0; i < countData; i++) {
        float s = dataList[i].speed;
        sum += s;
        if (s > maks) maks = s;
        if (s < min) min = s;
    }

    rata = sum / countData;
    fluktuasi = maks - min;
}

void showStatistik() {
    if (countData == 0) {
        cout << "Belum ada data!\n\n";
        return;
    }

    float r, M, m, f;
    statistik(r, M, m, f);

    cout << "STATISTIK SPEED:\n";
    cout << "Rata-rata : " << r << " Mbps\n";
    cout << "Maksimum  : " << M << " Mbps\n";
    cout << "Minimum   : " << m << " Mbps\n";
    cout << "Fluktuasi : " << f << " Mbps\n\n";
}

// ===================== MENU 6: Prediksi =====================
void prediksi() {
    if (countData == 0) {
        cout << "Belum ada data!\n\n";
        return;
    }

    float r, M, m, f;
    statistik(r, M, m, f);

    float last = dataList[countData - 1].speed;
    float pred = (last + r) / 2;

    cout << "Data terakhir : " << last << " Mbps\n";
    cout << "Prediksi berikutnya: " << pred << " Mbps\n\n";
}

// ===================== MENU 7: SAVE FILE =====================
void saveToFile() {
    if (countData == 0) {
        cout << "Tidak ada data!\n\n";
        return;
    }

    ofstream file("laporan_internet.txt");

    file << "=== Laporan Pemantauan Internet ===\n\n";

    for (int i = 0; i < countData; i++) {
        file << dataList[i].provider << " | "
             << dataList[i].wilayah  << " | "
             << dataList[i].speed    << " Mbps | "
             << dataList[i].ping     << " ms\n";
    }
    file << endl;

    float r, M, m, f;
    statistik(r, M, m, f);

    file << "STATISTIK:\n";
    file << "Rata-rata : " << r << " Mbps\n";
    file << "Maksimum  : " << M << " Mbps\n";
    file << "Minimum   : " << m << " Mbps\n";
    file << "Fluktuasi : " << f << " Mbps\n";

    file.close();

    cout << "File berhasil disimpan!\n\n";
}

// ===================== MAIN MENU =====================
int main() {
    int p;

    while (true) {
        cout << "===== MONITOR INTERNET =====\n";
        cout << "1. Input data\n";
        cout << "2. Tampilkan data\n";
        cout << "3. Urutkan berdasar speed\n";
        cout << "4. Hapus data terakhir\n";
        cout << "5. Statistik speed\n";
        cout << "6. Prediksi berikutnya\n";
        cout << "7. Simpan ke file\n";
        cout << "8. Keluar\n";
        cout << "Pilih menu: ";
        cin >> p;
        cout << endl;

        switch (p) {
            case 1: inputData(); break;
            case 2: showData(); break;
            case 3: insertionSort(); break;
            case 4: decreaseData(); break;
            case 5: showStatistik(); break;
            case 6: prediksi(); break;
            case 7: saveToFile(); break;
            case 8: cout << "Keluar...\n"; return 0;
            default: cout << "Menu invalid!\n\n";
        }
    }
}
