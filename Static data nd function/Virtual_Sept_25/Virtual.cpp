
#include <iostream>
using namespace std;
class A{
public:
void x(){cout<<"Ax"<<endl;}
void y(){cout<<"Ay"<<endl;}
void z(int q){cout<<"Az";}
};

class B : public A{
public:
using A::y;  //solution for function hiding error happening
void x(){cout<<"Bx"<<endl;}
void y(int p){cout<<"By"<<endl;}
};

int main(){
B b;
b.x();
b.y();  //function hiding happening
b.y(2);
//b.z();
return 0;
} 