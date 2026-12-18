#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint>
using namespace std;

struct Ogrenci { int no; char adSoyad[40]; double ortalama; bool aktif; };

Ogrenci ogrenciOlustur(int no, const char* ad, double ort) {
    Ogrenci o;
    memset(&o, 0, sizeof(Ogrenci)); // Padding baytlarini sifirla
    o.no = no;
    strncpy(o.adSoyad, ad, sizeof(o.adSoyad) - 1);
    o.ortalama = ort;
    o.aktif = true;
    return o;
}
int main() {
    Ogrenci liste[4] = {
        ogrenciOlustur(1001, "Ayse Yilmaz",  3.75),
        ogrenciOlustur(1002, "Mehmet Kaya",  3.10),
        ogrenciOlustur(1003, "Zeynep Demir", 3.92),
        ogrenciOlustur(1004, "Can Ozturk",   2.85)
    };
    ofstream dosya("ogrenciler.dat", ios::binary | ios::out);
    if (!dosya) { cerr << "Dosya acilamadi!\n"; return 1; }
    for (int i = 0; i < 4; ++i)
        dosya.write(reinterpret_cast<const char*>(&liste[i]), sizeof(Ogrenci));
    cout << "1 kayit: " << sizeof(Ogrenci) << " B | Toplam: "
         << 4 * sizeof(Ogrenci) << " B\n";
    return 0;
}