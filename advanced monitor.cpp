#include <iostream>

using namespace std;

void printAnything(auto printed){
    cout << printed << endl;
}

float plusOperation(float a, float b){
    return a + b;
}

int main(){
    printAnything("hai");
    printAnything("lo");
    printAnything("ya lo yang lagi baca");
    printAnything(plusOperation);
}