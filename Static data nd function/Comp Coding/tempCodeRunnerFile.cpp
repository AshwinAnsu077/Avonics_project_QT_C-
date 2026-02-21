#include <iostream>
#include<list>

int main()
{
   std::list<int>l;
   
   for(int i=0; i<10; i++){
      l.push_back(i);
   }
   
for(auto it=l.rbegin(); it!=l.rend(); it++)
{
   std::cout<<(*it);
   
}
    return 0;
}