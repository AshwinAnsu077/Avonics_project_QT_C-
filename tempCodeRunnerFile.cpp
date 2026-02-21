#include <iostream>
#include <vector>
using namespace std;

int findDuplicate(int arr[], int n) {
    int xor_arr = 0, xor_full = 0;

    // XOR all elements in the array
    for (int i = 0; i < n; i++) {
        xor_arr ^= arr[i];
    }

    // XOR numbers from 1 to n-1 (because 1 duplicate exists)
    for (int i = 1; i <= n - 1; i++) {
        xor_full ^= i;
    }

    // The remaining XOR result is the duplicate
    return xor_arr ^ xor_full;
}

int main() {
    int arr[5] = {1, 8, 3, 8, 2};  // Example array with duplicate 8
    int duplicate = findDuplicate(arr, 5);
    cout << "Duplicate value: " << duplicate << endl;
    return 0;
}