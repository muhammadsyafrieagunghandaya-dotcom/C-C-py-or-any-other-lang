// Soal 1
#include <stdio.h>

// Fungsi Binary Search
int binarySearch(int arr[], int n, int k) {
    int kiri = 0;
    int kanan = n - 1;

    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2; // Mencari titik tengah

        // Cek apakah k ada di tengah
        if (arr[tengah] == k) {
            return tengah; // Mengembalikan indeks jika ditemukan
        }

        // Jika k lebih besar, abaikan bagian kiri
        if (arr[tengah] < k) {
            kiri = tengah + 1;
        }
        // Jika k lebih kecil, abaikan bagian kanan
        else {
            kanan = tengah - 1;
        }
    }

    return -1; // Mengembalikan -1 jika k tidak ditemukan
}

int main() {
    int data[] = {1, 2, 3, 4, 8}; // Array harus terurut
    int n = sizeof(data) / sizeof(data[0]);
    int k;

    printf("Masukkan nilai K yang dicari: ");
    scanf("%d", &k);

    int hasil = binarySearch(data, n, k);

    if (hasil != -1) {
        printf("Nilai %d ditemukan pada indeks ke-%d.\n", k, hasil);
    } else {
        printf("Nilai %d tidak ditemukan dalam array.\n", k);
    }

    return 0;
}

//soal 2
#include <stdio.h>

int main() {
    // Array harus terurut (Sorted) agar Binary Search bekerja
    int arr[] = {10, 22, 35, 47, 50, 68, 75, 82, 99};
    int n = sizeof(arr) / sizeof(arr[0]);
    int cari = 50; // Nilai K yang dicari
    
    int awal = 0;
    int akhir = n - 1;
    int tengah;
    int ditemukan = -1;

    while (awal <= akhir) {
        tengah = (awal + akhir) / 2;

        if (arr[tengah] == cari) {
            ditemukan = tengah;
            break; // Keluar jika ketemu
        } 
        else if (arr[tengah] < cari) {
            awal = tengah + 1; // Cari di bagian kanan
        } 
        else {
            akhir = tengah - 1; // Cari di bagian kiri
        }
    }

    if (ditemukan != -1) {
        printf("Angka %d ditemukan pada indeks ke-%d\n", cari, ditemukan);
    } else {
        printf("Angka tidak ditemukan.\n");
    }

    return 0;
}

// Soal 3
#include <stdio.h>

// Menemukan indeks pertama yang >= K
int lowerBound(int arr[], int n, int k) {
    int low = 0, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] >= k) {
            high = mid; // Cari ke arah kiri untuk mencari yang paling awal
        } else {
            low = mid + 1;
        }
    }
    return low;
}

// Menemukan indeks pertama yang > K
int upperBound(int arr[], int n, int k) {
    int low = 0, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] <= k) {
            low = mid + 1; // Abaikan yang sama, cari yang lebih besar
        } else {
            high = mid;
        }
    }
    return low;
}

int main() {
    int data[] = {1, 2, 4, 4, 4, 5, 8}; // Array terurut dengan duplikat
    int n = sizeof(data) / sizeof(data[0]);
    int k = 4;

    printf("Array: 1, 2, 4, 4, 4, 5, 8\n");
    printf("Target K: %d\n", k);
    printf("Lower Bound (Indeks pertama >= %d): %d\n", k, lowerBound(data, n, k));
    printf("Upper Bound (Indeks pertama > %d): %d\n", k, upperBound(data, n, k));
    printf("Jumlah angka %d dalam array: %d\n", k, upperBound(data, n, k) - lowerBound(data, n, k));

    return 0;
}

// Soal 4
#include <stdio.h>
#include <string.h>

typedef long long ll;

ll nb, ns, nc; // Stok di rumah
ll pb, ps, pc; // Harga di toko
ll rb, rs, rc; // Kebutuhan per 1 burger
ll uang;

// Fungsi Monoton: Cek apakah cukup uang untuk membuat 'jumlah' burger
int cek(ll jumlah) {
    ll butuhB = (jumlah * rb > nb) ? (jumlah * rb - nb) : 0;
    ll butuhS = (jumlah * rs > ns) ? (jumlah * rs - ns) : 0;
    ll butuhC = (jumlah * rc > nc) ? (jumlah * rc - nc) : 0;
    
    ll totalBiaya = (butuhB * pb) + (butuhS * ps) + (butuhC * pc);
    
    return totalBiaya <= uang;
}

int main() {
    char resep[101];
    scanf("%s", resep);
    for(int i=0; i<strlen(resep); i++) {
        if(resep[i] == 'B') rb++;
        else if(resep[i] == 'S') rs++;
        else rc++;
    }

    scanf("%lld %lld %lld", &nb, &ns, &nc);
    scanf("%lld %lld %lld", &pb, &ps, &pc);
    scanf("%lld", &uang);

    // Binary Search on Answer
    ll rendah = 0, tinggi = 1e13; // Jangkauan pencarian sangat besar
    ll hasil = 0;

    while (rendah <= tinggi) {
        ll tengah = rendah + (tinggi - rendah) / 2;
        
        if (cek(tengah)) {
            hasil = tengah; // Simpan kemungkinan terbaik
            rendah = tengah + 1; // Coba cari yang lebih banyak
        } else {
            tinggi = tengah - 1; // Kurangi jumlah burger
        }
    }

    printf("%lld\n", hasil);
    return 0;
}

// Soal 5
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