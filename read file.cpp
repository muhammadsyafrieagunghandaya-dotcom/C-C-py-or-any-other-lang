#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main(){
    fstream myFile;
    myFile.open("Syafrie.txt",ios::in);
    if (myFile.is_open()){
        string line;
        while (getline(myFile,line))
        {
            /* code */
        }
        
    }
}