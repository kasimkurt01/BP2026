#include<iostream>
using namespace std;

class test{
	private :
		int a;
	public  :
		test(int s){
	a=s;
}
		~test(){
		}
		void Yaz(){
	cout << "Ana Programdan Gelen Sayý :" << a << " dýr.\n";
}
};

int main(){
	setlocale(LC_ALL,"TURKISH");
	
	test ta(25);
	ta.Yaz();
	return 0;
}