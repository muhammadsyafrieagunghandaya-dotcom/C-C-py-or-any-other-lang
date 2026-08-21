#include <iostream>
using namespace std;

int main(){
    int j;
    cout << "masukkan jumlah elemen : ";
    cin >> j;
    int x[j];
    int temp;

    cout << "Masukkan elemen - elemen array : \n ";
    for(int a = 0; a < j; a++){
        cin >> x[a];
    }

    // proses insertion sort
    for(int b = 1; b < j; b++){
        for(int c = b; c > 0; c--){
            if(x[c] < x[c-1]){
                temp = x[c];
                x[c] = x[c-1];
                x[c-1] = temp;
            } else {
                break;
            }
        }
    }

    cout << endl;
    cout << "indeks urut : ";
    for(int d = 0; d < j; d++){
        cout << x[d] << " ";
    }


}