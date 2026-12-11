#include<iostream>
#include<fstream>
#include <cstring>
// ifstream sadece dosyadan bilgi okumak için kullanýlýr
// ofstream dosyayý açýp dosyaya yazmak için
// fsteream  hem okuma hemde yazma için kullanýlan sýnýflar

//  iso::in sadece okuma modu ifstream, 
// iso::out Yazma mod ofstream,
// iso::app var olan bir dosyaya veri eklemek için
// iso::trunc var olan dosyadan veri silmek içib 
using namespace std;
// veri.txt
int main(){
	setlocale(LC_ALL,"TURKISH");
	string ad;
	int p; 
	cout << "Adýnýzý girniz :";
	cin >> ad;
	cout << "Puanýnýzý giriniz :";
	cin >>p;
	ofstream dosya;
	dosya.open("veri01.txt");
	if(dosya.is_open()){
	   dosya << "Adý :" << ad <<"\n";
	   dosya << "puaný :" << p<< "\n dosya sonu";	
	}
	
	dosya.close();
	
}