#include <iostream>
using namespace std;

int main(){
    string loop;

do
{
   int awal, akhir;
    cout << "masukkan range awal angka :";
    cin >> awal;
    cout << "masukkan range akhir angka :";
    cin >> akhir;
    
    while (awal <= akhir)
    {
        if(awal % 2 == 0 ){
            cout << awal << " adalah genap\n";
        }
        else
        {
            cout << awal << " adalah ganjil\n";
        }
        awal++;
    } 
    cout << "ulangi? <y/t> : ";
    cin >> loop;
} while (loop == "y");
cout << "program ended";

}