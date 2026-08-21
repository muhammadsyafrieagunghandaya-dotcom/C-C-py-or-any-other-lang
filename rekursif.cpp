#include <iostream>
using namespace std;

int pangkat(int a, int b){
    int hasil = a;
    for(int i=1; i<b; i++){
        hasil = hasil * a;
    }
    return hasil;
}

int main(){
    int a;
    int b;
    cout << "angka : " << endl;
    cin >> a;
    cout << "pangkat : " << endl;
    cin >> b;
    pangkat(a,b);
    cout << pangkat << endl;
    return 0;
}