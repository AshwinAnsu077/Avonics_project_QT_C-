#include <iostream>
using namespace std;

template <typename T>
class MyUniquePtr {
    T* ptr;  // Raw pointer

public:
    // Constructor
    explicit MyUniquePtr(T* p = nullptr) : ptr(p) {}

    // Destructor
    ~MyUniquePtr() {
        delete ptr;  // Delete the managed object
    }

    // Disable copy constructor and copy assignment
    MyUniquePtr(const MyUniquePtr&) = delete;
    MyUniquePtr& operator=(const MyUniquePtr&) = delete;

    // Move constructor
    MyUniquePtr(MyUniquePtr&& other) noexcept {
        ptr = other.ptr;
        other.ptr = nullptr;
    }

    // Move assignment
    MyUniquePtr& operator=(MyUniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr;       // Delete current object
            ptr = other.ptr;  // Transfer ownership
            other.ptr = nullptr;
        }
        return *this;
    }

    // Dereference operators
    T& operator*() { return *ptr; }
    T* operator->() { return ptr; }

    // Release ownership
    T* release() {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }

    // Reset pointer
    void reset(T* p = nullptr) {
        delete ptr;
        ptr = p;
    }

    // Get raw pointer
    T* get() { return ptr; }
};

class Engine {
    int power;
public:
    Engine(int p) : power(p) { cout << "Engine created: " << power << endl; }
    ~Engine() { cout << "Engine destroyed: " << power << endl; }

    void start() { cout << "Engine started with power: " << power << endl; }
    int getPower() const { return power; } 
};

int main() {
    MyUniquePtr<Engine> e1(new Engine(100));
    e1->start();             // Using operator->
    cout << "Power: " << (*e1).getPower() << endl;  // Using operator*

    // Transfer ownership
    MyUniquePtr<Engine> e2 = std::move(e1);
    if (!e1.get()) cout << "e1 is null after move" << endl;
    e2->start();

    // Reset pointer
    e2.reset(new Engine(200));
    e2->start();

    // Release pointer
    Engine* raw = e2.release();
    if (!e2.get()) cout << "e2 is null after release" << endl;
    delete raw;  // Must delete manually

    return 0;
}

---------------------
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

---------------------------
#include<iostream>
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
------------------
#include<iostream>
using namespace std;

class Engine{
   int power;
   
   public:
    explicit Engine(int a) : power(a) {}

   int show() const{
      return power;
   }
};

int main(){
  Engine e(10);
  Engine e1(20);
  Engine e2 =e1=e;

   return 0;
}