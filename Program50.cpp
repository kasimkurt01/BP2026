#include<iostream>
#include<fstream>
// ifstream sadece dosyadan bilgi okumak için kullanýlýr
// ofstream dosyayý açýp dosyaya yazmak için
// fsteream  hem okuma hemde yazma için kullanýlan sýnýflar
using namespace std;
// veri.txt
int main(){
	setlocale(LC_ALL,"TURKISH"); 
	cout << "Bugün hava çok güzel\n";
	ofstream dosya;
	dosya.open("veri.txt");
	if(dosya.is_open()){
	   dosya << "Bugün hava çok güzel\n";
	   dosya << "Bugun günlerden Perþembe\n";	
	}
	
	dosya.close();
	
}