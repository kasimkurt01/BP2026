// 07_ogrenci_veritabani.cpp
// 2. Ders - Mini Proje: Ikili Dosya Tabanli Ogrenci Kayit Sistemi (Tam CRUD)
// Dev-C++ Derleme: Araclar -> Derleyici Secenekleri -> -std=c++11

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <cstdint>
#include <limits>

using namespace std;

const char* DB_DOSYA = "ogrenci_db.dat";

struct Ogrenci {
    int32_t no;
    char adSoyad[40];
    double ortalama;
    bool aktif;
};

void dosyaHazirla() {
    ifstream test(DB_DOSYA, ios::binary);
    if (!test) {
        ofstream olustur(DB_DOSYA, ios::binary);
    }
}

long long kayitSayisiAl() {
    ifstream f(DB_DOSYA, ios::binary);
    if (!f) return 0;
    f.seekg(0, ios::end);
    return static_cast<long long>(f.tellg()) /
           static_cast<long long>(sizeof(Ogrenci));
}

void kayitEkle() {
    Ogrenci o;
    memset(&o, 0, sizeof(Ogrenci));

    cout << "Ogrenci No : ";
    cin >> o.no;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Ad Soyad   : ";
    cin.getline(o.adSoyad, sizeof(o.adSoyad));

    cout << "Ortalama   : ";
    cin >> o.ortalama;
    o.aktif = true;

    ofstream f(DB_DOSYA, ios::binary | ios::app);
    f.write(reinterpret_cast<const char*>(&o), sizeof(Ogrenci));
    cout << "Kayit eklendi.\n";
}

void kayitlariListele() {
    ifstream f(DB_DOSYA, ios::binary);
    if (!f) {
        cout << "Veritabani acilamadi.\n";
        return;
    }

    cout << "\n" << left << setw(6) << "Sira" << setw(8) << "No"
         << setw(24) << "Ad Soyad" << right << setw(10) << "Ortalama" << "\n";
    cout << string(48, '-') << "\n";

    Ogrenci o;
    long long sira = 0;
    int aktifSayac = 0;
    while (f.read(reinterpret_cast<char*>(&o), sizeof(Ogrenci))) {
        ++sira;
        if (o.aktif) {
            cout << left << setw(6) << sira << setw(8) << o.no
                 << setw(24) << o.adSoyad
                 << right << fixed << setprecision(2) << setw(10) << o.ortalama << "\n";
            ++aktifSayac;
        }
    }
    cout << "Aktif kayit: " << aktifSayac << " / Toplam slot: " << sira << "\n";
}

void rastgeleGetir() {
    long long toplam = kayitSayisiAl();
    if (toplam == 0) {
        cout << "Dosyada kayit yok.\n";
        return;
    }

    long long sira = 0;
    cout << "Kayit sirasi (1.." << toplam << "): ";
    cin >> sira;
    if (sira < 1 || sira > toplam) {
        cout << "Gecersiz sira!\n";
        return;
    }

    ifstream f(DB_DOSYA, ios::binary);
    streamoff offset = static_cast<streamoff>(sira - 1) *
                       static_cast<streamoff>(sizeof(Ogrenci));
    f.seekg(offset, ios::beg);

    Ogrenci o;
    if (f.read(reinterpret_cast<char*>(&o), sizeof(Ogrenci))) {
        cout << "No: " << o.no << " | Ad: " << o.adSoyad
             << " | Ort: " << fixed << setprecision(2) << o.ortalama
             << " | Durum: " << (o.aktif ? "Aktif" : "Silinmis") << "\n";
    }
}

void notGuncelle() {
    int32_t hedefNo = 0;
    double yeniOrt = 0.0;
    cout << "Guncellenecek Ogrenci No: ";
    cin >> hedefNo;
    cout << "Yeni Ortalama           : ";
    cin >> yeniOrt;

    fstream f(DB_DOSYA, ios::in | ios::out | ios::binary);
    Ogrenci o;
    long long idx = 0;
    while (f.read(reinterpret_cast<char*>(&o), sizeof(Ogrenci))) {
        if (o.aktif && o.no == hedefNo) {
            o.ortalama = yeniOrt;
            f.clear();
            f.seekp(static_cast<streamoff>(idx) *
                    static_cast<streamoff>(sizeof(Ogrenci)), ios::beg);
            f.write(reinterpret_cast<const char*>(&o), sizeof(Ogrenci));
            f.flush();
            cout << "Ortalama guncellendi.\n";
            return;
        }
        ++idx;
    }
    cout << "Kayit bulunamadi.\n";
}

void kayitSil() {
    int32_t hedefNo = 0;
    cout << "Silinecek Ogrenci No: ";
    cin >> hedefNo;

    fstream f(DB_DOSYA, ios::in | ios::out | ios::binary);
    Ogrenci o;
    long long idx = 0;
    while (f.read(reinterpret_cast<char*>(&o), sizeof(Ogrenci))) {
        if (o.aktif && o.no == hedefNo) {
            o.aktif = false;
            f.clear();
            f.seekp(static_cast<streamoff>(idx) *
                    static_cast<streamoff>(sizeof(Ogrenci)), ios::beg);
            f.write(reinterpret_cast<const char*>(&o), sizeof(Ogrenci));
            f.flush();
            cout << "Kayit mantiksal olarak silindi.\n";
            return;
        }
        ++idx;
    }
    cout << "Kayit bulunamadi.\n";
}

void veritabaniSikistir() {
    const char* tmp = "ogrenci_db.tmp";
    ifstream eski(DB_DOSYA, ios::binary);
    ofstream yeni(tmp, ios::binary | ios::trunc);
    if (!eski || !yeni) {
        cout << "Sikistirma basarisiz.\n";
        return;
    }

    Ogrenci o;
    int kalan = 0;
    while (eski.read(reinterpret_cast<char*>(&o), sizeof(Ogrenci))) {
        if (o.aktif) {
            yeni.write(reinterpret_cast<const char*>(&o), sizeof(Ogrenci));
            ++kalan;
        }
    }
    eski.close();
    yeni.close();

    remove(DB_DOSYA);
    rename(tmp, DB_DOSYA);
    cout << "Veritabani sikistirildi. Kalan kayit: " << kalan << "\n";
}

int main() {
    dosyaHazirla();
    int secim = -1;

    do {
        cout << "\n=== OGRENCI KAYIT SISTEMI (BINARY DB) ===\n"
             << "1. Yeni Kayit Ekle\n"
             << "2. Aktif Kayitlari Listele\n"
             << "3. Sira No ile Rastgele Getir O(1)\n"
             << "4. Not Guncelle (Yerinde)\n"
             << "5. Kayit Sil (Mantiksal)\n"
             << "6. Veritabanini Sikistir (Fiziksel)\n"
             << "0. Cikis\n"
             << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (secim) {
            case 1: kayitEkle(); break;
            case 2: kayitlariListele(); break;
            case 3: rastgeleGetir(); break;
            case 4: notGuncelle(); break;
            case 5: kayitSil(); break;
            case 6: veritabaniSikistir(); break;
            case 0: cout << "Programdan cikiliyor...\n"; break;
            default: cout << "Gecersiz secim!\n";
        }
    } while (secim != 0);

    return 0;
}
