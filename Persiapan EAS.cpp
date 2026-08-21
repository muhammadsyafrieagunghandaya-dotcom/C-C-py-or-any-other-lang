#include <iostream>
using namespace std;

#define MAX 10

int countData = 0;
int x;
string isiNama[MAX];

void inputNama(){
    string namamu;
    
    cout << "Mau berapa nama? (btw, maksimum nya 10 yaa) : ";
    cin >> x;
    cin.ignore();

    do{
    cout << "Masukkan nama anda : ";
    getline(cin, namamu);

    isiNama[countData] = namamu;
    countData++;

    cout << "Nama anda sudah berhasil ditambahkan :>" << endl;
    } while (countData < x);
    
    
}

void tampilkanInput(){
    cout << "\nBerikut adalah daftar nama yang kamu input :\n";
    for(int i = 0; i < countData; i++){
        cout << i+1 << ". " << isiNama[i] << endl;
    }
}

int main(){
    inputNama();
    tampilkanInput();
}