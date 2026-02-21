/*Threading with vector*/


#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
using namespace std;
mutex m;
void fun(vector<int>&t, int d){              //if we do pass by value then need to remove the "&"
   //cout<<d<<endl;
   for(int i =0; i<10; i++){
      m.lock();
      t.push_back(i);
      m.unlock();
   }
   // cout<<d<<endl;
   for(int k : t){
      m.lock();
      cout<<k;
      m.unlock();
   }
   cout<<endl;
}

int main()
{
    vector<int>v;                             // this is pass by reference
    thread t1(fun, std::ref(v), 1);
    thread t2(fun, std::ref(v), 2);
    t1.join();
    t2.join();
    
/*    vector<int>v;                            // this is pass by value
    thread t1(fun, v, 1);
    thread t2(fun, v, 2);
    t1.join();
    t2.join();*/

   for(int i =0; i<10; i++){
      cout<<v[i];           // or below one will also work.
/*     cout<<v.back();
      v.pop_back();*/
   }
    return 0;
}

/* lock_guard--Thread-Safe Multithreaded Vector Push Example*/
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
using namespace std;

mutex m;
vector<int> v;  // shared vector

void push_values(int start) {
    for (int i = 0; i < 10; ++i) {
        lock_guard<mutex> lock(m);
        v.push_back(start + i);  // Each thread pushes a different range
    }
}

int main() {
    thread t1(push_values, 0);   // Pushes 0 to 9
    thread t2(push_values, 100); // Pushes 100 to 109

    t1.join();
    t2.join();

    // Print the final vector content (thread-safe block)
    {
        lock_guard<mutex> lock(m);
        cout << "Final vector content: ";
        for (int x : v) {
            cout << x << " ";
        }
        cout << endl;
    }

    return 0;
}
