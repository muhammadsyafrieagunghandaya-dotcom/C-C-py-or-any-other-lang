#include <iostream>
#include <vector>

using namespace std;

void inputMatriks(vector<vector<int>>){
    int m, n;
    cout << "Masukkan jumlah baris : ";
    cin >> m;
    cout << "Masukkan jumlah kolom : ";
    cin >> n;

    vector
    cout << "Masukkan elemen matriks : \n";
    for(int i = 0; i < m; i++){
        for(int j = 0; j < n; j++){
            cin >> matriks[i][j];
        }
    }
}

void tampilkanMatriks(){
    cout << "\nIsi matriks anda : \n";
    for(int i = 0; i < m; i++){
        for(int j = 0; j < n; j++){
            cout << matriks[i][j] << "  ";
        }
        cout << endl;
    }
}

int main(){
    int pilihan;
    cout << "===MATRIKS CALCULATOR===\n";
    cout << "1. Penjumlahan\n";
    cout << "2. Pengurangan\n";
    cout << "3. Perkalian\n";
    cout << "Pilih :";
    cin >> pilihan;
    inputMatriks();
}