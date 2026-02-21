class Base{
    int x;
    public:
    Base operator +(const Base &t){
        Base p;
    
        p=x+t.x;
    }

};

int main(){
Base b1(10);
Base b2(20);
Base b3=b1+b2;
    return 0;

}

/*virtual dest and const*/

#include <iostream>
using namespace std;

class A{
  public:
  
  A() {cout<<"Base const"<<endl;}
  virtual void fun(){cout<<"base";}
  virtual ~A(){cout<<"Base Dest"<<endl;}
   
};

class B : public A{
   public:
   
   B() {cout<<"Derive_1 const"<<endl;}
  void fun() {cout<<"derive_1";}
  ~B(){cout<<"Derive_1 Dest"<<endl;}
   
};

class C : public B{
   public:
   
   C() {cout<<"Derive_2 const"<<endl;}
  void fun() {cout<<"derive_2"<<endl;}
  ~C(){cout<<"Derive_2 Dest"<<endl;}
   
};

int main(){
   A *m = new C;
   m->fun();
   delete m;
   
   return 0;
}

/*Virtual Inheritance... Date - 17/April/2025*/


#include <iostream>
using namespace std;

class A{
  public:
  void fun() {}
   
};

class B : virtual public A{
   public:
   void fun1() {}
   
};

class C : virtual public A{
  public:
  void fun2() {}
  
};

class D : public B, public C{
  public:
  void fun3() {}
   
};


int main(){
D obj;
obj.fun();
   
   return 0;
}

/*2*/

#include <iostream>
using namespace std;

class A{
  public:
  
  A() {cout<<"Base const"<<endl;}
  virtual void fun(){cout<<"base";}
  virtual ~A(){cout<<"Base Dest"<<endl;}
   
};

class B : public A{
   public:
   
   B() {cout<<"Derive_1 const"<<endl;}
  void fun() {cout<<"derive_1";}
  ~B(){cout<<"Derive_1 Dest"<<endl;}
   
};

class C : public B{
   public:
   
   C() {cout<<"Derive_2 const"<<endl;}
  void fun() {cout<<"derive_2"<<endl;}
  ~C(){cout<<"Derive_2 Dest"<<endl;}
   
};

int main(){
   A *m = new C;
   delete m;  //Wrong ..it should be after pointer call
   m->fun();
   return 0;
}

/*3*/
#include <iostream>
using namespace std;

class A{
  public:
  A() {cout<<"A"<<endl;}
  void fun() {}
  void fun1() {cout<<"1"<<endl;}
  ~A() {cout<<"A_DEST"<<endl;}
   
};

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

/*4*/
#include <iostream>
using namespace std;

class A{
  public:
  A() {cout<<"A"<<endl;}
  void fun() {}
  //void fun1() {cout<<"1"<<endl;}
  ~A() {cout<<"A_DEST"<<endl;}
   
};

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

/*if we call a function by pointer or simple object of a class, then that function's defition should be available in either in that 
object's class or above that class. And the latest definition of that 
function will call.*/

int main(){

/*D *obj = new D();  // correct line
obj->fun1();
delete obj;
*/

A *obj = new D();  // wrong_line- in class fun() should be define.  
obj->fun1();
delete obj;
   return 0;
}

/*5
No need to define destructor for below situation.
If you don’t define any destructor, and you use D* obj = new D(); delete obj; → you're safe.
If you ever use a base class pointer like A*, B*, or C* to delete the object → you must make
the base class destructor virtual or behavior is unsafe.
*/
#include <iostream>
using namespace std;

class A{
  public:
  A() {cout<<"A"<<endl;}
  void fun() {}
  void fun1() {cout<<"1"<<endl;}
  ~A() {cout<<"A_DEST"<<endl;}
   
};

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
/*DESTRUCTOR CALL DEPENDS ON CLASS OF OBJECT*/
int main(){
A *obj = new D();  
obj->fun1();
delete obj;  // Without virtual destructor, this is risky

   return 0;
}

/*Copy constructor best example*/
#include <iostream>
using namespace std;

class Flight {
    int* wpt;
    int* fuel;
    int height;

public:
    // Constructor
    Flight(int a, int b, int c) : wpt(new int(a)), fuel(new int(b)), height(c) {}

    // Copy Constructor
    Flight(const Flight& obj) {
        wpt = new int(*(obj.wpt));
        fuel = new int(*(obj.fuel));
        height = obj.height;
    }

    // Copy Assignment Operator
    Flight& operator=(const Flight& obj) {
        if (this != &obj) {
            delete wpt;
            delete fuel;
            wpt = new int(*(obj.wpt));
            fuel = new int(*(obj.fuel));
            height = obj.height;
        }
        return *this;
    }

    // Destructor
    ~Flight() {
        delete wpt;
        delete fuel;
    }

    // Print function
    void print() {
        cout << "wpt: " << *wpt << ", fuel: " << *fuel << ", height: " << height << endl;
    }
};

int main() {
    Flight f1(10, 20, 30);
    Flight f2(5, 6, 8);
    f2 = f1; // copy assignment
    f2.print(); // Output: wpt: 10, fuel: 20, height: 30
    return 0;
}

/*Move constructor*/
#include <iostream>
using namespace std;

class Flight {
    int* wpt;
    int* fuel;
    int height;

public:
    // Constructor
    Flight(int a, int b, int c) : wpt(new int(a)), fuel(new int(b)), height(c) {}

    // Copy Constructor
    Flight(const Flight& obj) {
        wpt = new int(*(obj.wpt));
        fuel = new int(*(obj.fuel));
        height = obj.height;
    }

    // Copy Assignment
    Flight& operator=(const Flight& obj) {
        if (this != &obj) {
            delete wpt;
            delete fuel;
            wpt = new int(*(obj.wpt));
            fuel = new int(*(obj.fuel));
            height = obj.height;
        }
        return *this;
    }

    // Move Constructor
    Flight(Flight&& obj) noexcept {
        wpt = obj.wpt;
        fuel = obj.fuel;
        height = obj.height;

        obj.wpt = nullptr;
        obj.fuel = nullptr;
        obj.height = 0;
    }

    // Move Assignment
    Flight& operator=(Flight&& obj) noexcept {
        if (this != &obj) {
            delete wpt;
            delete fuel;

            wpt = obj.wpt;
            fuel = obj.fuel;
            height = obj.height;

            obj.wpt = nullptr;
            obj.fuel = nullptr;
            obj.height = 0;
        }
        return *this;
    }

    // Destructor
    ~Flight() {
        delete wpt;
        delete fuel;
    }

    void print() {
        if (wpt && fuel)
            cout << "WPT: " << *wpt << ", Fuel: " << *fuel << ", Height: " << height << endl;
        else
            cout << "Empty or Moved Object\n";
    }
};

int main() {
    Flight f1(10, 20, 30);
    Flight f2(5, 6, 8);
    f2 = f1;     // Copy assignment
    f2.print();

    Flight f3 = std::move(f1); // Move constructor
    f3.print();
    f1.print(); // Should be "Empty or Moved Object"
    return 0;
}

/*Copy and Move constructor wid unique pointer*/
#include <iostream>
#include <memory>  // for std::unique_ptr
using namespace std;

class Flight {
    unique_ptr<int> wpt;
    unique_ptr<int> fuel;
    int height;

public:
    // Constructor
    Flight(int a, int b, int c)
        : wpt(make_unique<int>(a)), fuel(make_unique<int>(b)), height(c) {}

    // Copy Constructor (Deep Copy)
    Flight(const Flight& obj)
        : wpt(make_unique<int>(*obj.wpt)),
          fuel(make_unique<int>(*obj.fuel)),
          height(obj.height) {}

    // Copy Assignment (Deep Copy)
    Flight& operator=(const Flight& obj) {
        if (this != &obj) {
            wpt = make_unique<int>(*obj.wpt);
            fuel = make_unique<int>(*obj.fuel);
            height = obj.height;
        }
        return *this;
    }

    // Move Constructor and Assignment are auto-generated and safe with unique_ptr

    void print() const {
        if (wpt && fuel)
            cout << "WPT: " << *wpt << ", Fuel: " << *fuel << ", Height: " << height << endl;
        else
            cout << "Moved-from object" << endl;
    }
};

int main() {
    Flight f1(10, 20, 30);
    Flight f2(5, 6, 8);

    f2 = f1;         // Deep copy assignment
    f2.print();

    Flight f3 = std::move(f1);  // Move constructor
    f3.print();
    f1.print();                 // Moved-from

    return 0;
}

/*Using atomic for threading concept*/

#include <iostream>
#include <atomic>
#include <thread>
#include <chrono>
using namespace std;

atomic<int>number(1);

void oddNum(){
   
   while(number<=100){
      if(number%2==1){
         cout<<"Odd number is : "<<number<<endl;
         number++;
         this_thread::sleep_for(chrono::milliseconds(500));
      }
   }
}

void evenNum(){
   while(number<=100){
      if(number%2==0){
         cout<<"even number is :"<<number<<endl;
         number++;
         this_thread::sleep_for(chrono::milliseconds(500));
      }
   }
}

int main()
{
   thread t1(oddNum);
   thread t2(evenNum);
   t1.join();
   t2.join();
    return 0;
}

/*Friend class*/
#include <iostream>
using namespace std;

class B;  // Forward declaration

class A {
    int x;

public:
    void fun(B& b);  // Declare with B reference
};

class B : public A {
    int y;

public:
    B(int val) : y(val) {}
    friend class A;  // Allow A to access B's private parts
};

void A::fun(B& b) {
    x = b.y;  // Now legal due to friendship
    cout << "x = " << x << endl;
}

int main() {
    B obj(42);
    A a;
    a.fun(obj);  // Outputs: x = 42
    return 0;
}