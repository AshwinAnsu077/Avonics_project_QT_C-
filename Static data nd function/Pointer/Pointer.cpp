#include <iostream>
using namespace std;
int main()
{
    int *a;
    *a=10;
   //cout<<*a;
    return 0;
}

//void pointer
#include <iostream>
using namespace std;
int main()
{
    int a=10;
    void *p=&a;
    cout<<*(int*)p;
    return 0;
}

//wild pointer
#include <iostream>
using namespace std;

int main()
{
    //int *b;  //pointer with initialization is wild pointer
    int *a=new int;
    *a=10;
    cout<<*a;
    return 0;
}

//
#include<iostream>
using namespace std;

int main(){
   
   int *p=new int[100];
   for(int i=0 ; i<100; i++){
      *(p+i)=i;
   }
   for(int i=0 ; i<100; i++){
      cout<<&p[i]<< " "<<p[i];
      cout<<endl;
   }
   
   return 0;
}

//
#include<iostream>
using namespace std;

int main(){
   
   int *p=new int[100];
   for(int i=0 ; i<100; i++){
      *(p+i)=i;
   }
   for(int i=0 ; i<100; i++){
      cout<< &p+i<< " "<<*(p+i);
      cout<<endl;
   }
   
   return 0;
}
