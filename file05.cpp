#include <iostream>
#include <fstream>
#include <cstdint>
using namespace std;
struct Ogrenci { int no; char adSoyad[40]; double ortalama; bool aktif; };

int main() {
    fstream dosya("ogrenciler.dat", ios::in | ios::out | ios::binary);
    if (!dosya) { cerr << "Dosya acilamadi!\n"; return 1; }

    int32_t arananNo; double yeniOrt;
    cout << "Ogrenci No ve Yeni Ortalama: ";
    cin >> arananNo >> yeniOrt;

    Ogrenci ogr; long long indeks = 0;
    while (dosya.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) {
        if (ogr.aktif && ogr.no == arananNo) {
            ogr.ortalama = yeniOrt;
            // Yazma isaretcisini BU kaydin basina al!
            streamoff konum = static_cast<streamoff>(indeks) *
                              static_cast<streamoff>(sizeof(Ogrenci));
            dosya.clear();
            dosya.seekp(konum, ios::beg);
            dosya.write(reinterpret_cast<const char*>(&ogr), sizeof(Ogrenci));
            dosya.flush();
            cout << "Guncellendi: " << ogr.adSoyad << " -> " << ogr.ortalama << "\n";
            break;
        }
        ++indeks;
    }
    return 0;
}