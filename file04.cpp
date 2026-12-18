#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdint>
using namespace std;
struct Ogrenci { int no; char adSoyad[40]; double ortalama; bool aktif; };

int main() {
    ifstream dosya("ogrenciler.dat", ios::binary);
    if (!dosya) return 1;

    // 1) Toplam kayit sayisini hesapla
    dosya.seekg(0, ios::end);
    long long kayitSayisi = static_cast<long long>(dosya.tellg()) /
                            static_cast<long long>(sizeof(Ogrenci));
    long long sira;
    cout << "Kayit sirasi (1.." << kayitSayisi << "): ";
    cin >> sira;
    if (sira < 1 || sira > kayitSayisi) {
        cerr << "Gecersiz sira!\n"; return 1;
    }

    // 2) O(1) dogrudan konumlandirma: offset = (sira - 1) * 64
    streamoff konum = static_cast<streamoff>(sira - 1) *
                      static_cast<streamoff>(sizeof(Ogrenci));
    dosya.seekg(konum, ios::beg);

    Ogrenci ogr;
    if (dosya.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) {
        cout << "Konum: " << konum << ". byte | " << ogr.no << " - "
             << ogr.adSoyad << " (" << fixed << setprecision(2)
             << ogr.ortalama << ")\n";
    }
    return 0;
}