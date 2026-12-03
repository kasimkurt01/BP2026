#include "SINIFH.h"

Uzunluk Uzunluk::Topla1(Uzunluk d){
	Uzunluk y;
	y.inch= inch + d.inch;
	if(y.inch >= 12.0){
		y.inch-=12.0;
		y.fit =1;
	} 
	y.fit+=fit + d.fit;
	y.inch+=inch +d.inch;
	return y;
}

Uzunluk Uzunluk::Topla2( const Uzunluk& d) const{
	Uzunluk y;
	y.inch = inch +d.inch;
	if (y.inch >=12.0){
		y.inch-=12.0;
		y.fit =1;
	}
	y.fit+=fit + d.fit;
	return y;
}

Uzunluk Uzunluk::operator + (Uzunluk d) const {
	int f = fit +d.fit;
	float i=inch + d.inch;
	if (i>=12.0){
		i-=12.0;
		f++;
	}
	return Uzunluk(f,i);
}
bool Uzunluk::operator < (Uzunluk d ) const {
	float bf1= fit + d.inch/2;
	float bf2= d.fit + d.inch /12;
	return (bf1< bf2) ? true : false;
}

void Uzunluk::operator += (Uzunluk d){
	fit += d.fit;
	inch +=d.inch;
	if(inch >=12.0) {
		inch -= 12.0;
		fit ++;
	}
}

int main(){
	Uzunluk u1,u3;
	Uzunluk u2(11,5);
	u1.Oku();
	u3.Topla1(u2);
	cout << "\nu1 ="; u1.Yaz();
	cout << "\nu2 ="; u2.Yaz();
	cout << "\nu3 ="; u3.Yaz();
	
}