#include <iostream>
#include <iomanip> // Diperlukan untuk std::setw (mengatur lebar tampilan agar rapi)

// Menggunakan namespace std agar tidak perlu menulis std:: berulang kali
using namespace std;

int main() {
    int rows, coef = 1;
    

    // Meminta input jumlah baris dari pengguna
    cout << "Masukkan jumlah baris untuk Segitiga Pascal: ";
    cin >> rows;

    // Outer loop (perulangan luar) mengontrol jumlah baris
    for (int i = 0; i < rows; i++) {
        
        // Loop untuk menambahkan spasi di awal setiap baris agar segitiga terlihat rata tengah
        for (int space = 1; space <= rows - i; space++) {
            cout << "  "; // Dua spasi untuk format yang lebih baik
        }

        // Inner loop (perulangan dalam) mengontrol angka dalam setiap baris
        for (int j = 0; j <= i; j++) {
            // Perhitungan koefisien binomial C(i, j)
            // Angka pertama dan terakhir di setiap baris selalu 1
            if (j == 0 || i == 0) {
                coef = 1;
            } else {
                // Rumus iteratif untuk menghitung angka berikutnya:
                // C(i, j) = C(i, j-1) * (i - j + 1) / j
                coef = coef * (i - j + 1) / j;
            }

            // Menampilkan angka dengan lebar bidang 4 karakter agar rapi
            cout << setw(4) << coef;
        }

        // Pindah ke baris baru setelah satu baris selesai dicetak
        cout << endl;
    }

    return 0;
}
