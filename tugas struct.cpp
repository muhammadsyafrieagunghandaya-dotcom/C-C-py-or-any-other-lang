#include <iostream>
using namespace std;

struct data_mahasiswa{
    string nama;
    double nilai;
    string nrp;
};


int main(){
    data_mahasiswa Teknik_Fisika;
    data_mahasiswa Teknik_kimia;
    data_mahasiswa Teknik_mesin;

    Teknik_Fisika.nama = "Danar";
    Teknik_Fisika.nilai = 98.5;
    Teknik_Fisika.nrp = "5009251000";

    cout << "===DATA NILAI QUIZ DEPARTEMEN TEKNIK FISIKA===" << endl;
    cout << "Nama mahasiswa : " << Teknik_Fisika.nama << endl;
    cout << "nrp : " << Teknik_Fisika.nrp << endl;
    cout << "Nilai quiz : " << Teknik_Fisika.nilai << endl;
    cout << "\n";

    Teknik_kimia.nama = "Andre";
    Teknik_kimia.nilai = 93.76;
    Teknik_kimia.nrp = "5008251000";

    cout << "===DATA NILAI QUIZ DEPARTEMEN TEKNIK KIMIA===" << endl;
    cout << "Nama mahasiswa : " << Teknik_kimia.nama << endl;
    cout << "nrp : " << Teknik_kimia.nrp << endl;
    cout << "Nilai quiz : " << Teknik_kimia.nilai << endl;
    cout << "\n";
    
    Teknik_mesin.nama = "Bagas";
    Teknik_mesin.nilai = 96.41;
    Teknik_mesin.nrp = "5007251000";

    cout << "===DATA NILAI QUIZ DEPARTEMEN TEKNIK MESIN===" << endl;
    cout << "Nama mahasiswa : " << Teknik_mesin.nama << endl;
    cout << "nrp : " << Teknik_mesin.nrp << endl;
    cout << "Nilai quiz : " << Teknik_mesin.nilai << endl;
    cout << "\n";

    return 0;
}