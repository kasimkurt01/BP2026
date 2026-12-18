#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

int main() {
    ofstream yaz("notlar.txt");
    if (!yaz.is_open()) return 1;
    yaz << "101;Ayse Yilmaz;3.75\n"
        << "102;Mehmet Kaya;3.10\n"
        << "103;Zeynep Demir;3.92\n";
    yaz.close();

    ifstream oku("notlar.txt");
    string satir;
    while (getline(oku, satir)) { // Guvenli okuma kalibi!
        stringstream ss(satir);
        string noStr, ad, ortStr;
        if (getline(ss, noStr, ';') &&
            getline(ss, ad, ';') &&
            getline(ss, ortStr, ';')) {
            cout << left << setw(6) << stoi(noStr) << setw(18) << ad
                 << right << fixed << setprecision(2)
                 << setw(6) << stod(ortStr) << "\n";
        }
    }
    return 0;
}