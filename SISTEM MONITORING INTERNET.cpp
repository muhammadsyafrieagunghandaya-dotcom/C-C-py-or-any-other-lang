#include <iostream>
using namespace std;

void displayMenu(){
    cout << "===MONITORING KECEPATAN INTERNET==\n";
    cout << "1. Input kecepatan internet\n";
    cout << "3. Urutkan nilai\n";
    cout << "4. Hitung statistik\n";
    cout << "5. Prediksi kecepatan berikutnya\n";
    cout << "6. Simpan ke file (TXT)\n";
    cout << "7. Keluar\n";
    cout << "Pilih (1-7) : ";
}

void menu1(){
   int a;
   cout << "masukkan jumlah data : ";
   cin >> a;

   float speedList[a];

   cout << "masukkan nilai kecepatan : \n";
   for(int i; i < a; i++){
    cin >> speedList[i];
   }
}

int main(){
    int pilihan;
    displayMenu();
    cin >> pilihan;
    
    switch(pilihan){
        case 1:
        menu1();
    } 
} 