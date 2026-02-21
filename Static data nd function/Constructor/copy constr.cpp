#include<iostream>
using namespace std;
class Std{
   int *x;
   public:
   Std(int *a=nullptr):x{a} {}
   Std(const Std &t){
      x=new int;
      *x= *(t.x);
   }
   void  disp(){cout<<*x;}
   
};

int main(){
   Std s(new int(10));
   s.disp();
   Std s1(s);
   s1.disp();
   
   return 0;
}

/*-----------------2025*/

#include <iostream>
using namespace std;



class HMI{
private:

int *flightId;
int runvay;

public:
HMI(int val, int aval){
flightId = new int(val);
runvay = aval;
cout<<"para"<<endl;
}

HMI(const HMI& obj){
flightId = new int(*obj.flightId);
runvay = obj.runvay;
cout<<"copy"<<endl;
}

HMI& operator=(const HMI& obj){
if(this!=&obj){
delete flightId;
flightId = new int(*obj.flightId);
runvay = obj.runvay;
}
return *this;
cout<<"copy Ass"<<endl;
}

HMI(HMI&& obj){
flightId = obj.flightId;
runvay = obj.runvay;
obj.runvay=0;
obj.flightId = nullptr;
cout<<"move"<<endl;
}

HMI& operator=(HMI&& obj){
if(this!=&obj){
delete flightId;
flightId  = obj.flightId;
runvay = obj.runvay;
obj.flightId = nullptr;
obj.runvay= 0;
}
return *this;
cout<<"mova Ass"<<endl;
}

~HMI(){
delete 
flightId;
cout<<"dest"<<endl;
}
};

int main(){
HMI client(10,20), client1(30,40);
//HMI client2(client1);
client = client1;
HMI client3=std::move(client);
client=std::move(client);


return 0;
}