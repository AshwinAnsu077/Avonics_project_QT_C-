#include<iostream>
using namespace std;
class female;
class female{};

class male:public female{
   int x;
   public:
   male();
   
};
male::male(){
   x=10;
}
int main(){
   
   return 0;
}