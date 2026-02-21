#include <iostream>
#include <memory>

int main() {
    int x = 42;
    int *p = &x;
    std::cout << "p points to " << *p << '\n';

    auto up = std::make_unique<int>(100);
    std::cout << "unique_ptr value: " << *up << '\n';
    return 0;
}
