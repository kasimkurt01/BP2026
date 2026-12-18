// 06_silme_ve_sikistirma.cpp
// 2. Ders - Ornek 6: Mantiksal Silme (Soft Delete) ve Fiziksel Sikistirma (Compaction)

#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstdint>

using namespace std;

struct Ogrenci {
    int no;
    char adSoyad[40];
    double ortalama;
    bool aktif;
};

// 1) Mantiksal Silme: O(1) yerinde aktif = false isaretleme
bool mantiksalSil(const char* dosyaAdi, int32_t hedefNo) {
    fstream dosya(dosyaAdi, ios::in | ios::out | ios::binary);
    if (!dosya) return false;

    Ogrenci ogr;
    long long indeks = 0;
    while (dosya.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) {
        if (ogr.aktif && ogr.no == hedefNo) {
            ogr.aktif = false;
            streamoff konum = static_cast<streamoff>(indeks) *
                              static_cast<streamoff>(sizeof(Ogrenci));
            dosya.clear();
            dosya.seekp(konum, ios::beg);
            dosya.write(reinterpret_cast<const char*>(&ogr), sizeof(Ogrenci));
            dosya.flush();
            return true;
        }
        ++indeks;
    }
    return false;
}

// 2) Fiziksel Sikistirma: Sadece aktif kayitlari gecici dosyaya kopyala
int dosyaSikistir(const char* dosyaAdi) {
    const char* geciciAd = "ogrenciler_tmp.dat";
    ifstream eski(dosyaAdi, ios::binary);
    ofstream yeni(geciciAd, ios::binary | ios::trunc);
    if (!eski || !yeni) return -1;

    Ogrenci ogr;
    int kalan = 0;
    while (eski.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) {
        if (ogr.aktif) {
            yeni.write(reinterpret_cast<const char*>(&ogr), sizeof(Ogrenci));
            ++kalan;
        }
    }

    // Windows'ta remove/rename oncesi dosyalar MUTLAKA kapatilmalidir!
    eski.close();
    yeni.close();

    if (remove(dosyaAdi) != 0) return -1;
    if (rename(geciciAd, dosyaAdi) != 0) return -1;
    return kalan;
}

int main() {
    const char* db = "ogrenciler.dat";

    if (mantiksalSil(db, 1004)) {
        cout << "1004 numarali ogrenci mantiksal olarak silindi (aktif = false).\n";
    } else {
        cout << "1004 numarali aktif ogrenci bulunamadi.\n";
    }

    int kalan = dosyaSikistir(db);
    if (kalan >= 0) {
        cout << "Dosya sikistirildi. Kalan aktif kayit sayisi: " << kalan << "\n";
    } else {
        cerr << "Sikistirma sirasinda hata olustu!\n";
        return 1;
    }

    return 0;
}
