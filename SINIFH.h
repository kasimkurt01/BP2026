// Sınıflar
#if !defined SINIFH
#define SINIFH
//************
#include <iostream>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
using namespace std;
class Uzunluk{
	private :
		int fit, inch;
	public :
		Uzunluk() : fit (0), inch(0){
		}
		Uzunluk(int ft, int in): fit(ft), inch(in){
		}
		void Oku(){
			cout << "\nUzunluğu Fit Olarak Giriniz :" ; cin >> fit;
			cout << "\nUzunluğu inch Olarak Giriniz :" ; cin >> inch;
		}
		void Yaz(){
			cout << fit << " fit " << inch << " inch ";
		}
		Uzunluk Topla1(Uzunluk) ; // Tanımlama
		Uzunluk Topla2(const Uzunluk&) const;
		Uzunluk operator + (Uzunluk) const;
		bool operator  < (Uzunluk) const;
		void operator += (Uzunluk);
			 
};
#endif  //SINIFH