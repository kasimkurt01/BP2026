#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdint>
using namespace std;

// Yazan program ile BIREBIR ayni struct tanimi:
struct Ogrenci {
    int no; char adSoyad[40]; double ortalama; bool aktif;
};

int main() {
    ifstream dosya("ogrenciler.dat", ios::binary);
    if (!dosya) { cerr << "ogrenciler.dat bulunamadi!\n"; return 1; }

    cout << left << setw(6) << "No" << setw(20) << "Ad Soyad"
         << right << setw(10) << "Ortalama" << setw(10) << "Durum\n";
    cout << string(46, '-') << "\n";

    Ogrenci ogr;
    int sayac = 0;
    while (dosya.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) {
        if (dosya.gcount() == static_cast<streamsize>(sizeof(Ogrenci))) {
            cout << left << setw(6) << ogr.no << setw(20) << ogr.adSoyad
                 << right << fixed << setprecision(2) << setw(10) << ogr.ortalama
                 << setw(10) << (ogr.aktif ? "Aktif" : "Silindi") << "\n";
            ++sayac;
        }
    }
    cout << "Toplam okunan kayit: " << sayac << "\n";
    return 0;
}