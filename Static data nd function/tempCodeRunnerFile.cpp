class B :  public A{
     public:
    B() {cout<<"B"<<endl;}
  void fun1() {cout<<"2"<<endl;}
  ~B() {cout<<"B_DEST"<<endl;}
   
};

class C :  public B{
   
  public:
  C() {cout<<"C"<<endl;}
  void fun2() {}
  void fun1() {cout<<"4"<<endl;}
  ~C() {cout<<"C_DEST"<<endl;}
  
};

class D : public C{
  public:
  D() {cout<<"D"<<endl;}
  void fun3() {cout<<"3"<<endl;}
  ~D() {cout<<"D_DEST"<<endl;}

};

int main(){
D obj;
obj.fun1();  // fun1 function is over riding by another and latest definition of function will display
return 0;
}

/*------------------------Ascendion_Dec------------------------*/

#include<iostream>
using namespace std;

template<typename T>
class Hmi{
   
   private:
   T pVal;
   T pVal2;
   
   public:
   Hmi(T cVal, T cVal2) : pVal(cVal), pVal2(cVal2) {}
   T update(){
      
      return(pVal<pVal2 ? pVal : pVal2);
   }
 
};

int main(){
   Hmi <int>obj(100,30);
   Hmi <std::string>obj1("A","k");
   cout<<obj.update()<<endl;
   cout<<obj1.update();
   return 0;
}