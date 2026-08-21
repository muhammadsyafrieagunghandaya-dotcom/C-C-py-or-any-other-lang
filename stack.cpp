#include <iostream>
using namespace std;

#define max 5
string stackData[max];
int top = 0;

bool isEmpty(){
    if(top == 0){
        return true;
    } else {
        return false;
    }
}

bool isFull(){
    if(top == max){
        return true;
    } else {
        return false;
    }
}

void display(){
    if(!isEmpty()){
        cout << "data tersimpan : " << endl;
        for(int a = 0; a < top; a++){
            cout << a+1 << ". " << stackData[a] << endl;
        }
    } else {
        cout << "data tidak tersedia !" << endl;
    }
    if(isFull()){
        cout << "stack penuh" << endl;
    }
    cout << endl;
}

void push(){
    if(!isFull()){
        cout << "masukkan data : ";
        cin >> stackData[top];
        top++;
    }
}

void pop(){
    if(!isEmpty()){
        top--;
    }
}

int main(){
    int pilihan;
    string isi;

    stack :
        display();
        cout << "Menu Utama\n1. Push\n2. Pop\nPilih : ";
        cin >> pilihan;
    if(pilihan == 1){
       push();
       goto stack;
    } else if(pilihan == 2){
        pop();
        goto stack;
    } else {
        cout << "program ended";
    }
}

