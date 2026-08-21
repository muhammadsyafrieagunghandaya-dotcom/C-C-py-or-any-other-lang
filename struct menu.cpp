#include <iostream>
using namespace std;

struct data_ktp{
    string nama;
    string NIK;
    char kelamin;

};

int main(){
   
    data_ktp orang_1;
    cout << "masukkan nama anda : ";
    cin >> orang_1.nama;
    cout << "masukkan NIK anda : ";
    cin >> orang_1.NIK;
    cout << "\n";
    cout << "masukkan gender anda (hanya menerima L atau P) : ";
    cin >> orang_1.kelamin;

    cout << "=== DATA KTP ANDA ===" << "\n";
    cout << "Nama : " << orang_1.nama << "\n";
    cout << "Kelamin : " << orang_1.kelamin << "\n";
    cout << "NIK : " << orang_1.NIK << "\n";

}