// Soal 1
#include <stdio.h>

// Fungsi menggunakan pointer (*) untuk mengakses alamat memori c
void tambah(int a, int b, int *c) {
    *c = a + b; // Mengisi nilai ke alamat yang ditunjuk oleh c
}

int main() {
    int hasil; // Variabel untuk menampung hasil

    // Memanggil fungsi dengan mengirimkan alamat hasil menggunakan operator &
    tambah(1, 2, &hasil);

    printf("Hasil dari 1 + 2 adalah: %d\n", hasil);

    return 0;
}

// Soal 2
#include <stdio.h>
#include <string.h>

// Definisi struct untuk data nilai UN
struct Siswa {
    char nama[50];
    float mtk;
    float ipa;
    float b_indo;
    float b_ing;
};

int main() {
    int n, i;
    char target[50];
    int ditemukan = 0;

    printf("Masukkan jumlah siswa: ");
    scanf("%d", &n);
    getchar(); // Membersihkan buffer enter

    struct Siswa daftarSiswa[n];

    // Input data ke dalam array of struct
    for(i = 0; i < n; i++) {
        printf("\nData Siswa ke-%d\n", i + 1);
        printf("Nama: ");
        fgets(daftarSiswa[i].nama, sizeof(daftarSiswa[i].nama), stdin);
        daftarSiswa[i].nama[strcspn(daftarSiswa[i].nama, "\n")] = 0; // Hapus newline

        printf("Nilai MTK: "); scanf("%f", &daftarSiswa[i].mtk);
        printf("Nilai IPA: "); scanf("%f", &daftarSiswa[i].ipa);
        printf("Nilai B.Indo: "); scanf("%f", &daftarSiswa[i].b_indo);
        printf("Nilai B.Ing: "); scanf("%f", &daftarSiswa[i].b_ing);
        getchar(); // Membersihkan buffer
    }

    // Proses Pencarian
    printf("\n--- Cari Nilai ---\n");
    printf("Masukkan nama siswa yang dicari: ");
    fgets(target, sizeof(target), stdin);
    target[strcspn(target, "\n")] = 0;

    for(i = 0; i < n; i++) {
        if(strcmp(daftarSiswa[i].nama, target) == 0) {
            printf("\nData ditemukan untuk %s:\n", daftarSiswa[i].nama);
            printf("MTK: %.2f\n", daftarSiswa[i].mtk);
            printf("IPA: %.2f\n", daftarSiswa[i].ipa);
            printf("B.Indo: %.2f\n", daftarSiswa[i].b_indo);
            printf("B.Ing: %.2f\n", daftarSiswa[i].b_ing);
            ditemukan = 1;
            break;
        }
    }

    if(!ditemukan) {
        printf("Maaf, siswa dengan nama '%s' tidak ditemukan.\n", target);
    }

    return 0;
}

//Soal 3
#include <stdio.h>

// Fungsi reverse menggunakan dua pointer
void reverse(int *arr, int n) {
    int *depan = arr;          // Menunjuk ke elemen pertama
    int *belakang = arr + n - 1; // Menunjuk ke elemen terakhir
    int temp;

    while (depan < belakang) {
        // Proses Tukar (Swap) nilai
        temp = *depan;
        *depan = *belakang;
        *belakang = temp;

        // Gerakkan pointer ke arah tengah
        depan++;    // Maju
        belakang--; // Mundur
    }
}

int main() {
    int n, i;

    printf("Input n: ");
    scanf("%d", &n);

    int arr[n];
    printf("Input %d angka: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Panggil fungsi reverse
    reverse(arr, n);

    printf("Output: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}