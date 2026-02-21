#include<iostream>
using namespace std;
class Male{
   int x;
   static int y;
   public:
  // Male(int a=0): x{a}{}
   Male (int a,int b){
      x=a;
      y=b;
   }
//    void fun(int a){
//       y=a;
//    }
   static void disp(){cout<<y;}
   
};
int Male::y;

int main(){
  Male m(10,20);
//  m.fun(5);
  //Male::disp();
//  m.disp()
  
   
   return 0;
}

// vvi
#include<iostream>
using namespace std;
class Male{
   //int x;
   static int y;
   public:
  // Male(int a=0): x{a}{}
   Male (int b){
      y=b;
   }
   // static void put(int m):y{m} {}
   static void put(int y=90){  // u can't set default parameter,here vale is passing 
                                  through fauction not through class
   
      //y=m;
   }
   
   // void fun(int a){
   //    y=a;
   // }
   static void disp(){cout<<y;}
   
};
int Male::y;

int main(){
   Male::put(80);
   Male::disp();
//  Male m(10);
//  m.put(20);
//  m.fun(5);
  //Male::disp();
//  m.disp();
  
   
   return 0;
}

//initializer list only used by constructor#include<iostream>
using namespace std;
class Male{
   //int x;
   static int y;
   public:
  // Male(int a=0): x{a}{}
   Male (int b){
      y=b;
   }
   // static void put(int m):y{m} {}
   static void put(int m=90):y{m}{}  // can't used initializer list
   
   
   // void fun(int a){
   //    y=a;
   // }
   static void disp(){cout<<y;}
   
};
int Male::y;

int main(){
   Male::put(80);
   Male::disp();
//  Male m(10);
//  m.put(20);
//  m.fun(5);
  //Male::disp();
//  m.disp();
  
   
   return 0;
}