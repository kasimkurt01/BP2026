#include<iostream>
using namespace std;

class test{
	private :
		int a, b, c;
	public :
		test(int s1, int s2, int s3){
			a=s1;
			b=s2;
			c=s3;
		}
		~test(){
		}
		void Yaz(){
			cout << "sayı 1 :" << a << "\n";
			cout << "sayı 2 :" << b << "\n";
			cout << "sayı 3 :" << c << "\n";
		}
};

int main(){
		setlocale(LC_ALL,"TURKISH");
	int x,y,z;
	
	cout << "üç tamsayı giriniz :"; 
	cin >> x>> y>> z;
	test ta(x,y,z);
	ta.Yaz();
}