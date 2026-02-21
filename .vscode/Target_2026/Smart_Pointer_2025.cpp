#include <iostream>
#include <set> // For set
using namespace std;

void removeDuplicates(int nums[], int size) {
    set<int> uniqueElements(nums, nums + size); // Store unique values in a set
    
    int Total_Count;
   for(int nums : uniqueElements ){
       
      cout<<nums;
   }
}

int main() {
    int nums[] = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4}; // Input array
    int size = sizeof(nums) / sizeof(nums[0]);

 removeDuplicates(nums, size);

    return 0;
}

/*Unique pointer */

class Engine{
   int A;
   
   public:
   Engine() {}
   Engine(int x) : A{x} {}
   int & operator *(){
    return A;
   }
};

int main(){
/* p1 gives you the Engine&.
*(*p1) invokes your overloaded operator*() which returns a reference to A.
So cout << *(*p1); prints the value of A.
This point is for below Engine code
*/

std::unique_ptr<Engine>p(new Engine(10));
std::unique_ptr<Engine>p1 = std::move(p);
cout<<*(*p1);  //

/*   std::unique_ptr<int>p(new int(10));
std::unique_ptr<int>p1 = std::move(p);
cout<<(*p1);*/

return 0;
}

/*superb unique pointer*/
#include <iostream>
#include <memory>
using namespace std;

class Parts{
  int A; 
  
  public:
  
  Parts(int c) : A{c} {}
       int& operator *(){
       return A;
      }
   
};


class Engine{
      Parts B;
      
      public:
      Engine() : B{0} {}
      Engine(int x) : B{x} {}
      Parts & operator *(){
       return B;
      }
};

int main(){

   std::unique_ptr<Engine>p(new Engine(10));
   std::unique_ptr<Engine>p1 = std::move(p);
   cout<<*(*(*p1));  //
   
   return 0;
}

/*1 Correct way to use smart pointer*/
#include <iostream>
#include <memory> // include memory for unique_ptr and make_unique
using namespace std;

class Runway {
    int runway_size;

public:
    Runway() : runway_size{0} {}
    Runway(int size) : runway_size{size} {}
};

int main() {
    unique_ptr<Runway> flight1 = make_unique<Runway>(2); // ✅ clean way
    return 0;
}

/*2 Correct way to use smart pointer*/
#include <iostream>
#include <memory>
using namespace std;

class Runway {
    int runway_size;

public:
    Runway() : runway_size{0} {}
    Runway(int size) : runway_size{size} {}
};

int main() {
    unique_ptr<Runway> flight1(new Runway(2)); // ✅ manually passing new Runway(2)
    return 0;
}

/*3 Correct way to use smart pointer*/
#include <iostream>
#include <memory>
using namespace std;

class Runway {
    int runway_size;

public:
    Runway() : runway_size{0} {}
    Runway(int size) : runway_size{size} {}
};

int main() {
    auto flight1 = make_unique<Runway>(2);
    return 0;
}

/*-Unique ptr inside structor -*/

#include <iostream>
using namespace std;

class MyUniquePtr {
    int* ptr; // Raw pointer (to simulate heap memory)

public:
    // Constructor
    MyUniquePtr(int value) {
        ptr = new int(value);
        cout << "Constructor called: " << *ptr << endl;
    }

    // Destructor
    ~MyUniquePtr() {
        delete ptr;
        cout << "Destructor called." << endl;
    }

    // Delete the copy constructor
    MyUniquePtr(const MyUniquePtr&) = delete;

    // Delete the copy assignment operator
    MyUniquePtr& operator=(const MyUniquePtr&) = delete;

    // Move constructor
    MyUniquePtr(MyUniquePtr&& other) {
        ptr = other.ptr;
        other.ptr = nullptr; // Remove ownership from other
        cout << "Move Constructor called." << endl;
    }

    // Move assignment operator
    MyUniquePtr& operator=(MyUniquePtr&& other) {
        if (this != &other) {
            delete ptr;          // delete current
            ptr = other.ptr;     // steal pointer
            other.ptr = nullptr; // remove ownership
        }
        cout << "Move Assignment called." << endl;
        return *this;
    }

    // Display function
    void show() {
        if (ptr)
            cout << "Value: " << *ptr << endl;
        else
            cout << "Null pointer!" << endl;
    }
};

int main() {
    MyUniquePtr p1(10); // Create p1
    // MyUniquePtr p2 = p1; // ❌ Error: copy constructor deleted

    MyUniquePtr p3 = std::move(p1); // ✅ Move constructor
    p3.show();
    p1.show(); // p1 becomes nullptr

    return 0;
}

/*Different 3 ways to declearation a smart pointer
make_unique<Runway>(2) internally does:
Allocates memory
Constructs the Runway(2)
Gives you a unique_ptr automatically.
No need for new manually.
*/
#include <iostream>
#include <memory> // include memory for unique_ptr and make_unique
using namespace std;

class Runway {
    int runway_size;

public:
    Runway() : runway_size{0} {}
    Runway(int size) : runway_size{size} {}
};

int main() {
    unique_ptr<Runway> flight1 = make_unique<Runway>(2); // ✅ clean way
    return 0;
}

/*2nd way*/
#include <iostream>
#include <memory>
using namespace std;

class Runway {
    int runway_size;

public:
    Runway() : runway_size{0} {}
    Runway(int size) : runway_size{size} {}
};

int main() {
    unique_ptr<Runway> flight1(new Runway(2)); // ✅ manually passing new Runway(2)
    return 0;
}

/*3rd way*/
#include <iostream>
#include <memory>
using namespace std;

class Runway {
    int runway_size;

public:
    Runway() : runway_size{0} {}
    Runway(int size) : runway_size{size} {}
};

int main() {
    auto flight1 = make_unique<Runway>(2);
    return 0;
}

/*4th way*/
#include <iostream>
#include <memory>
using namespace std;

int main() {
    unique_ptr<int> flight;
    flight.reset(new int(10));  // correct way
    cout << *flight << endl;    // will print 10
    return 0;
}

/*Weak Ptr*/
/*weak_ptr<int>k = make_shared<int>(20);
is wrong, because:
make_shared<int>(20) creates a temporary shared_ptr<int>.
You immediately assign it to a weak_ptr.
BUT that temporary shared_ptr gets destroyed immediately after the line ends!
So weak_ptr k will point to nothing (dangling pointer!).

Short Answer: ❌ You cannot directly write cout << *k2;
Because weak_ptr cannot be directly dereferenced.
because--
weak_ptr is a non-owning pointer.
It does not control the lifetime of the object.

*/
#include <iostream>
#include <memory>
using namespace std;

int main(){
  shared_ptr<int>p = make_shared<int>(20);
  weak_ptr<int>k2=p;
 // weak_ptr<int>k=make_shared<int>(20); //wrong
 //cout<<*k2; //wrong becoz weak_ptr cannot be directly dereferenced.
 cout<<*(k2.lock())<<endl;
 cout<<p.use_count()<<", ";
 cout<<k2.use_count();
 k2.reset();
 cout<<p.use_count()<<endl;
 p.reset();
 cout<<p.use_count();

   return 0;
};

========================@Smart_Pointer_2026_Jan============================
1. Unique_ptr:-

#include<iostream>
using namespace std;
template<typename T>

class MyUnique{
   private:
   T* m_ptr;
   
   public:
   
   MyUnique(T* ptr=nullptr) : m_ptr(ptr) {}
   ~MyUnique() {
    delete m_ptr;
}

   
   MyUnique(const MyUnique& ) = delete;
   MyUnique& operator=(const MyUnique& ) = delete;
   
   T& operator*(){return *m_ptr;}
   T* operator->(){return m_ptr;}
   
   T* get()const {return m_ptr;}
   void reset(T* ptr = nullptr) {delete m_ptr; m_ptr = ptr;}
   T* release(){T* temp = m_ptr;m_ptr = nullptr; return temp;}
   
   MyUnique(MyUnique&& obj) noexcept {
    m_ptr = obj.m_ptr;
    obj.m_ptr = nullptr;
}

   
   MyUnique& operator=(MyUnique&& obj){
      if(this!=&obj){
         delete m_ptr;
         m_ptr = obj.m_ptr;
         obj.m_ptr = nullptr;
      }
      return *this;
   }

};

class Engine{
   int m_power;
   
   public:
   Engine(int power) : m_power(power){}
   
   int show()const{
      return m_power;
   }
};

int main(){
   MyUnique<Engine>e(new Engine(10));
   //cout<<e->show();
   MyUnique<Engine>e1=std::move(e);
   //cout<<e->show();
   cout<<e1->show();
   
   
   
   return 0;
}

2.Below as you can see this code ,,here also nor initializer list constructor
but here{} is working?? why

#include<iostream>
using namespace std;

class Engine{
   int power;
   
   public:
   Engine(int a) : power(a) {}
 
};

int main(){
   Engine e(10);
   Engine e1{e};
   return 0;
}

3. 
#include<iostream>
using namespace std;

class Engine{
   int power;
   
   public:
   explicit Engine(int a) : power(a) {}

};

int main(){
   Engine e(10);
   Engine e1 = (20); //throw error
   Engine e1 = static_cast<Engine>(20);
   
   return 0;
}

4.
#include<iostream>
using namespace std;

class Engine{
   int power;
   
   public:
   explicit Engine(int a) : power(a) {}
   
   explicit Engine(const Engine& obj){
      power = obj.power;
   }

};

int main(){
   Engine e(10);
   Engine e1 = e;  // throw error because of explicit copy constructor
   Engine e1(e);
   
   return 0;
}

5. #include<iostream>
using namespace std;

class Engine{
   int power;
   
   public:
   explicit Engine(int a) : power(a) {}
   
   explicit Engine(const Engine& obj){
      power = obj.power;
   }
   
   explicit Engine(Engine&& obj2){
      power = obj2.power;
      obj2.power = 0;
   }
   
   int show() const{
      return power;
   }

};

int main(){
   Engine e(10);
  // Engine e1 = e;  // throw error because of explicit copy constructor
   //Engine e1(e);
   //Engine e2 = std::move(e); // throw error because of explicit move constructor
   Engine e2(std::move(e));
   cout<<e.show();
   cout<<e2.show();
   return 0;
}

6. 
#include<iostream>
#include<memory>
using namespace std;

class Engine{
  size_t m_Power;
  
  public:
  explicit Engine(size_t Power) : m_Power(Power){}
  
};

int main(){
   unique_ptr<Engine>p(new Engine(10));
   //unique_ptr<Engine>p1 = std::move(p); //copy initialization
   //unique_ptr<Engine>p1(std::move(p)); //direct initialization
   unique_ptr<Engine>p1 = {std::move(p)}; //copy initialization_list
   //unique_ptr<Engine>p1{std::move(p)};//direct initialization
   return 0;
}

Shared Pointer:=========================

#include <iostream>
using namespace std;

template<typename T>
class SharedPtr {
    T* ptr;
    size_t* refCount;

public:
    SharedPtr(T* p = nullptr) : ptr(p) {
        refCount = new size_t(1);
    }

    // Copy constructor
    SharedPtr(const SharedPtr& other) {
        ptr = other.ptr;
        refCount = other.refCount;
        ++(*refCount);
    }

    // Copy assignment
    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            refCount = other.refCount;
            ++(*refCount);
        }
        return *this;
    }

    // Destructor
    ~SharedPtr() {
        release();
    }

    // Operators
    T& operator*() { return *ptr; }
    T* operator->() { return ptr; }

    size_t use_count() const { return *refCount; }

private:
    void release() {
        if (--(*refCount) == 0) {
            delete ptr;
            delete refCount;
        }
    }
};

// ---------------- MAIN FUNCTION ----------------
int main() {
    SharedPtr<int> p1(new int(10));
    cout << "p1 value: " << *p1 << endl;
    cout << "p1 count: " << p1.use_count() << endl;

    {
        SharedPtr<int> p2 = p1;   // copy constructor
        cout << "After p2 copy\n";
        cout << "p1 count: " << p1.use_count() << endl;
        cout << "p2 count: " << p2.use_count() << endl;

        SharedPtr<int> p3;
        p3 = p1;                 // copy assignment
        cout << "After p3 assignment\n";
        cout << "p1 count: " << p1.use_count() << endl;
        cout << "p3 count: " << p3.use_count() << endl;
    } // p2 and p3 destroyed here

    cout << "After scope exit\n";
    cout << "p1 count: " << p1.use_count() << endl;

    return 0;
}

-------------with get() and reset()--------------------

#include <iostream>
using namespace std;

template<typename T>
class SharedPtr {
    T* ptr;
    size_t* refCount;

public:
    // Constructor
    SharedPtr(T* p = nullptr) : ptr(p) {
        refCount = new size_t(1);
    }

    // Copy constructor
    SharedPtr(const SharedPtr& other) {
        ptr = other.ptr;
        refCount = other.refCount;
        ++(*refCount);
    }

    // Copy assignment
    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            refCount = other.refCount;
            ++(*refCount);
        }
        return *this;
    }

    // Destructor
    ~SharedPtr() {
        release();
    }

    // Dereference operators
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }

    // ✅ get(): observe raw pointer (no ownership change)
    T* get() const {
        return ptr;
    }

    // ✅ reset(): release current ownership and optionally take new one
    void reset(T* p = nullptr) {
        release();           // decrement old ref count
        ptr = p;
        refCount = new size_t(1);
    }

    size_t use_count() const {
        return *refCount;
    }

private:
    // Internal ownership management
    void release() {
        if (--(*refCount) == 0) {
            delete ptr;
            delete refCount;
        }
    }
};

// ---------------- MAIN FUNCTION ----------------
int main() {
    SharedPtr<int> p1(new int(10));
    cout << "p1 value: " << *p1 << endl;
    cout << "p1 count: " << p1.use_count() << endl;

    {
        SharedPtr<int> p2 = p1;
        cout << "After p2 copy\n";
        cout << "p1 count: " << p1.use_count() << endl;
        cout << "p2 count: " << p2.use_count() << endl;

        SharedPtr<int> p3;
        p3 = p1;
        cout << "After p3 assignment\n";
        cout << "p1 count: " << p1.use_count() << endl;
        cout << "p3 count: " << p3.use_count() << endl;

        // Using get()
        cout << "Raw value via get(): " << *p1.get() << endl;
    }

    cout << "After scope exit\n";
    cout << "p1 count: " << p1.use_count() << endl;

    // Using reset()
    p1.reset(new int(50));
    cout << "After reset, p1 value: " << *p1 << endl;
    cout << "p1 count: " << p1.use_count() << endl;

    return 0;
}

--------------------
Shared pointer:---

#include <iostream>
using namespace std;

template<typename T>
class SharedPtr {
    T* ptr;
    size_t* refCount;

public:
    SharedPtr(T* p = nullptr) : ptr(p) {
        refCount = new size_t(1);
    }

    // Copy constructor
    SharedPtr(const SharedPtr& other) {
        ptr = other.ptr;
        refCount = other.refCount;
        ++(*refCount);
    }

    // Copy assignment
    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            refCount = other.refCount;
            ++(*refCount);
        }
        return *this;
    }

    // Destructor
    ~SharedPtr() {
        release();
    }

    // Operators
    T& operator*() { return *ptr; }
    T* operator->() { return ptr; }

    size_t use_count() const { return *refCount; }

private:
    void release() {
        if (--(*refCount) == 0) {
            delete ptr;
            delete refCount;
        }
    }
};

// ---------------- MAIN FUNCTION ----------------
int main() {
    SharedPtr<int> p1(new int(10));
    cout << "p1 value: " << *p1 << endl;
    cout << "p1 count: " << p1.use_count() << endl;

    {
        SharedPtr<int> p2 = p1;   // copy constructor
        cout << "After p2 copy\n";
        cout << "p1 count: " << p1.use_count() << endl;
        cout << "p2 count: " << p2.use_count() << endl;

        SharedPtr<int> p3;
        p3 = p1;                 // copy assignment
        cout << "After p3 assignment\n";
        cout << "p1 count: " << p1.use_count() << endl;
        cout << "p3 count: " << p3.use_count() << endl;
    } // p2 and p3 destroyed here

    cout << "After scope exit\n";
    cout << "p1 count: " << p1.use_count() << endl;

    return 0;
}

====================Shared_Pointer_Coustumize=======================

#include<iostream>
using namespace std;
template<typename T>

class RunwayShared{
   
   private:
  T* m_ptr;
  size_t* refCount;
  
  public:
  RunwayShared(T* ptr) : m_ptr(ptr) {
     refCount = new size_t(1);
     
  }
  
  RunwayShared(const RunwayShared& obj){
     m_ptr = obj.m_ptr;
     refCount = obj.refCount;
     ++(*refCount);
  }
  
  RunwayShared& operator=(const RunwayShared& obj){
     if(this!=&obj){
        release();
        m_ptr = obj.m_ptr;
        refCount = obj.refCount;
        ++(*refCount);
     }
     return *this;
  }
  
  T& operator*() const {return *m_ptr;}
  T* operator->() const {return m_ptr;}
  
  ~RunwayShared(){
     release();
  }
  
  T* get() const {return m_ptr;}
  
  void reset(T* p = nullptr){
     release();
     m_ptr = p;
     refCount = new size_t(1);
     
  }
  
  size_t use_count(){ return *refCount ;}
  
  private:
  
  void release(){
     if(--(*refCount)==0){
        delete m_ptr;
        delete refCount;
     }
     
  }
  
};

int main(){
   RunwayShared<int>R1(new int(10));
   RunwayShared<int>R2(R1);
   cout<<R1.use_count()<<endl;
   R1.reset(new int(50));
   cout<<*R1<<" "<<*R2<<endl;
   cout<<"Address"<<R1.get();
   return 0;
}



