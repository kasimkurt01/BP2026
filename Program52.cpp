#include<iostream>
#include<fstream>
#include <cstring>

using namespace std;
// veri02.txt
int main(){
	setlocale(LC_ALL,"TURKISH");
	string line;
	
	ifstream dosya;
	dosya.open("program51.cpp");
	if(dosya.is_open()){
	   while(!dosya.eof()){
	   	getline(dosya,line);
	   	cout << line << endl;
	   }
	}
	
	dosya.close();
	
}