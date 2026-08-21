#include <stdio.h>
#include <string.h>

#define MAX 100005

int n, k;
char s[MAX];
int prefA[MAX], prefB[MAX];

// Fungsi untuk mengecek apakah mungkin membuat substring sepanjang 'len'
// dengan mengubah maksimal k karakter
int cek(int len) {
    for (int i = len; i <= n; i++) {
        // Hitung jumlah 'a' dan 'b' di dalam window [i-len+1, i]
        int jmlA = prefA[i] - prefA[i - len];
        int jmlB = prefB[i] - prefB[i - len];

        // Jika butuh ubah <= k untuk jadi semua 'a' ATAU semua 'b'
        if (len - jmlA <= k || len - jmlB <= k) {
            return 1;
        }
    }
    return 0;
}

int main() {
    scanf("%d %d", &n, &k);
    scanf("%s", s);

    // Membuat Prefix Sum untuk menghitung jumlah karakter dengan cepat
    for (int i = 0; i < n; i++) {
        prefA[i + 1] = prefA[i] + (s[i] == 'a');
        prefB[i + 1] = prefB[i] + (s[i] == 'b');
    }

    // Binary Search on Answer (mencari panjang maksimal)
    int rendah = 1, tinggi = n, hasil = 0;
    while (rendah <= tinggi) {
        int tengah = rendah + (tinggi - rendah) / 2;
        if (cek(tengah)) {
            hasil = tengah;    // Panjang ini mungkin, simpan dan cari yang lebih panjang
            rendah = tengah + 1;
        } else {
            tinggi = tengah - 1;
        }
    }

    printf("%d\n", hasil);
    return 0;
}