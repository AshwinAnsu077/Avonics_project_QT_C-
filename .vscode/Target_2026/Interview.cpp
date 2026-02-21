what is namespace , why used if not used what will happen,
explain with code in C++??

A namespace is a logical container used to group related identifiers such as:

variables
functions
classes
👉 Its main purpose is to avoid name conflicts.

❌ Problem WITHOUT namespace (Name Conflict)
#include <iostream>
using namespace std;

int add(int a, int b) {
    return a + b;
}

int add(int a, int b) {   // ❌ ERROR: redefinition
    return a - b;
}

int main() {
    cout << add(5, 3);
}

Solution USING namespace:--- Function
#include <iostream>
using namespace std;

namespace Math {
    int add(int a, int b) {
        return a + b;
    }
}

namespace Physics {
    int add(int a, int b) {
        return a - b;
    }
}

int main() {
    cout << Math::add(5, 3) << endl;      // 8
    cout << Physics::add(5, 3) << endl;  // 2
}

Variable namespace:---
namespace Company {
    namespace Project {
        int version = 1;
    }
}

int main() {
    cout << Company::Project::version;
}

Class Inside a Namespace:---
#include <iostream>
using namespace std;

namespace Vehicle {

    class Car {
    public:
        void run() {
            cout << "Car is running" << endl;
        }
    };

}

int main() {
    Vehicle::Car c;
    c.run();
    return 0;
}


🔷 What happens if we DON’T use namespaces?
❌ Without namespace:

Name collision
Compilation errors
Hard to maintain code
Libraries cannot coexist safely

✅ With namespace:

Clear ownership
Safer integration
Scalable codebase
