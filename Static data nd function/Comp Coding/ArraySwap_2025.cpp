#include<iostream>
using namespace std;

int main(){
   int n=5;
   int A[n]={2,4,1,6,7};
//  // int largest;
//    int largest=INT_MIN;
//    for(int i=0; i<5;i++){
//       if (A[i]>larger)
//       larger=A[i];
      
   // }
   // cout<<larger;
   
   int s=0;
   int e=n-1;
   for(s=0; s<e ; e--){
      swap(A[s], A[e]);
      s++;
   }
   for(int i=0; i<n;i++){
      cout<<A[i];
      
   }
   
   return 0;
}

//
#include<iostream>
using namespace std;

int main(){
   int n=5;
   int A[n]={2,4,1,6,7};
   int s=0;
   int e=n-1;
   for(s=0; s<e ; e--){
      int temp=A[s];
      A[s]=A[e];
      A[e]=temp;
      s++;
   }
   for(int i=0; i<n;i++){
      cout<<A[i];
      
   }
   
   return 0;
}
/*Date 21 March 2025 ---------------------------*/

#include <iostream>
using namespace std;
int main()
{
char fpln[] = {'v','i','n','\0'};
char cdu[] = "ashwini";
int a[] = {1,2,3};
//if()
cout << fpln << endl;
cout << a[2] << endl;
cout << cdu[6] << endl;
   return 0;
}

/*Find the duplicate value in array(Bosch)*/

#include <iostream>
#include <vector>
using namespace std;
int aa(vector<int> &arr)
{
int r = 0;
   vector<int> arr = {1,2,3,4};
   for(int q=0; q<arr.size(); q++){
      r = r ^ arr[q];
   }
   for(int i=0; i<arr.size();i++){
      r=r^i;
   }
   return r;
}

int main()
{
  cout << aa(); 
}

---

#include <iostream>
#include <vector>
using namespace std;

int findDuplicate(int arr[], int n) {
    int xor_arr = 0;

    // XOR all elements in the array
    for (int i = 0; i < n; i++) {
        xor_arr ^= arr[i];
    }

    // XOR numbers from 1 to n-1 (because 1 duplicate exists)
    for (int i = 1; i <= n - 1; i++) {
        xor_arr ^= i;
    }

    // The remaining XOR result is the duplicate
    return xor_arr;
}

int main() {
    int arr[5] = {1, 8, 3, 8, 2};  // Example array with duplicate 8
    int duplicate = findDuplicate(arr, 5);
    cout << "Duplicate value: " << duplicate << endl;
    return 0;
}

/*Find min and max in and array using STL*/
#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
   int arr[]={1,2,3,5,7,9};
   int size=sizeof(arr)/sizeof(0);
   int ActualSize=0;
   int min = *min_element(arr,arr+size);
   int max = *max_element(arr,arr+size);
   cout<<min<<" "<<max;
}

/*Number of missing element in an integer array*/ 

#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
   int arr[]={9,2,3,5,22,100};
   int size=sizeof(arr)/sizeof(arr[0]);
   int ActualSize=0;
   int min = *min_element(arr,arr+size);
   int max = *max_element(arr,arr+size);
   cout<<min<<" "<<max<<endl;
   for(int i=min; i<max+1; i++){
      ActualSize++;
   }
   int missSze=ActualSize-size;
   cout<<"no. of missing elenents is  "<<missSze;
    return 0;
}

/*find the missing character in a char array*/
#include <iostream>
using namespace std;

char findMissingChar(char arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i+1] - arr[i] != 1) {
            return arr[i] + 1;  // missing character
        }
    }
    return '\0';  // no missing character
}

int main() {
    char arr[] = {'a', 'b', 'c', 'e'};
    int size = sizeof(arr) / sizeof(arr[0]);

    char missing = findMissingChar(arr, size);

    if (missing != '\0') {
        cout << "Missing character is: " << missing << endl;
    } else {
        cout << "No missing character." << endl;
    }

    return 0;
}
/*find the multiple missing character in a char array*/
#include <iostream>
#include <vector>
using namespace std;

vector<char> findMissingChars(char arr[], int size) {
    vector<char> missingChars;

    for (int i = 0; i < size - 1; i++) {
        // Check difference between current and next character
        int diff = arr[i + 1] - arr[i];
        
        // If difference is more than 1, characters are missing in between
        while (diff > 1) {
            missingChars.push_back(arr[i] + 1);
            arr[i]++; // Increment current character to move towards next one
            diff--;
        }
    }

    return missingChars;
}

int main() {
    char arr[] = {'a', 'b', 'c', 'z'}; // Input array
    int size = sizeof(arr) / sizeof(arr[0]);

    vector<char> missing = findMissingChars(arr, size);

    if (!missing.empty()) {
        cout << "Missing characters: ";
        for (char ch : missing) {
            cout << ch << ",";
        }
        cout << endl;
    } else {
        cout << "No missing characters." << endl;
    }

    return 0;
}

/*find Missing character number*/
#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
   char arr[]= {'e', 'c', 'h', 'b'};
   int size=sizeof(arr)/sizeof(arr[0]);
   int ActualSize=0;
   char min = *min_element(arr,arr+size);
   char max = *max_element(arr,arr+size);
   cout<<min<<" "<<max<<endl;
   for(int i=min; i<max+1; i++){
      ActualSize++;
   }
   int missSze=ActualSize-size;
   cout<<"no. of missing elenents is  "<<missSze;
    return 0;
}

/*Array as a member data*/
#include <iostream>
using namespace std;
class Fuel{
   int a[10];
   public:
   Fuel(int arr[]){
      for(int i=0; i<10; i++){
         a[i]=arr[i];
      }
      print();
   }
   
   void print(){
      for(int i=0; i<10; i++){
         cout<<a[i]<<", ";
      }
   }
};


int main() {
   
    int inputArray[10] = {11, 22, 33, 44, 55, 66, 77, 88, 99, 100};
   Fuel f(inputArray);
    return 0;
}

/*
find the size row and colon size of a 2D array, 
int arr[3][4] = {{1, 2, 3, 4},{5, 6, 7, 8},{9, 10, 11, 12}};
*/

int main()
{
      int arr[3][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}};
   int row = sizeof(arr)/sizeof(arr[0]);
   int col = sizeof(arr[0])/sizeof(arr[0][0]);
   cout<<row<<" ,"<<col;
    return 0;
}

/**
convert the 2D array into 1D array.
 */

 #include <iostream>
 using namespace std;
 
 void singleArray(int arr[][4], int r, int c){
    int arr1[(r*c)];
    int size=0;
    
    for(int i=0; i<r; i++){
       for(int j=0; j<c; j++){
          
         arr1[size++] =arr[i][j];
        // size++; or above one also can apply
       }
    }
    cout<<"{";
    for(int k : arr1){
       cout<<k<<" ,";
    }
    cout<<"}";
 }

 int main()
 {
       int arr[3][4] = {
         {1, 2, 3, 4},
         {5, 6, 7, 8},
         {9, 10, 11, 12}};
    int row = sizeof(arr)/sizeof(arr[0]);
    int col = sizeof(arr[0])/sizeof(arr[0][0]);
    
    singleArray(arr,row,col);
     return 0;
 }

 /*Have one matrix, so find the 7th smallest element in that
 Ans-1st convert this 2d array to 1d array 
 and then use priority_queue.
 */

#include <iostream>
#include <queue>
using namespace std;

void singleArray(int arr[][4], int r, int c, int kth){
   int arr1[(r*c)];
   int size=0;
   
   for(int i=0; i<r; i++){
      for(int j=0; j<c; j++){
         
        arr1[size] =arr[i][j];
        size++;
      }
   }
   cout<<"{";
   for(int k : arr1){
      cout<<k<<" ,";
   }
   cout<<"}"<<endl;
   
priority_queue<int>p;
for(int i=0; i<kth; i++){
   p.push(arr1[i]);
}

for(int i=kth; i<size;i++){
   if(arr1[i]<p.top()){
      p.pop();
      p.push(arr1[i]);
   }
}
   cout<<"7th smallest element is - "<<p.top();
  
}

int main()
{
      int arr[3][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}};
   int row = sizeof(arr)/sizeof(arr[0]);
   int col = sizeof(arr[0])/sizeof(arr[0][0]);
   int kth_size = 7;
   
   singleArray(arr,row,col,kth_size);

    return 0;
}

/*Short a array in ascending order*/

#include <iostream>
#include <queue>
using namespace std;

int main()
{
  int arr[]={7,11,4,9,15,2,1,18};
  int size = sizeof(arr)/sizeof(arr[0]);
  
  priority_queue<int,vector<int>,greater<int>>p;
  for(int i=0; i<size; i++){
     p.push(arr[i]);
  }
  
  for(int i=0; i<size; i++){
     cout<<p.top()<<", ";
     p.pop();
     
  }

    return 0;
}
/*OR below one*/
#include <iostream>
#include <queue>
using namespace std;

int main()
{
  int arr[]={7,11,4,9,15,2,1,18};
  int size = sizeof(arr)/sizeof(arr[0]);
  
  priority_queue<int,vector<int>,greater<int>>p(arr,arr+size);
  
  for(int i=0; i<size; i++){
     cout<<p.top()<<", ";
     p.pop();
  }
    return 0;
}

/*Have a matrix (row=4,colon=3), arrange this on either in ascending or desending order.
(use this p.push(arr[i][j]);)
*/
#include <iostream>
#include <queue>
using namespace std;

void singleArray(int arr[][4], int r, int c){
   //priority_queue<int>p;
   priority_queue<int,vector<int>,greater<int>>p;

   for(int i=0; i<r; i++){
      for(int j=0; j<c; j++){
         p.push(arr[i][j]);
      }
   }
   cout<<"Matrix is in ascending order = ";
   while(!p.empty()){
      cout<<p.top()<<", ";
      p.pop();
   }
}
   
int main()
{
      int arr[3][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}};
   int row = sizeof(arr)/sizeof(arr[0]);
   int col = sizeof(arr[0])/sizeof(arr[0][0]);
   int kth_size = 7;
   singleArray(arr,row,col);
    return 0;
}

/*
 i have the height then how many nodes we need ,,write code.
 Minimum nodes in a complete binary tree of height h:- min_nodes=pow(2,h)
 Maximum nodes in a complete binary tree of height h:- pow(2, h+1)-1
 */

#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int height;
    cout << "Enter the height of the binary tree: ";
    cin >> height;

    int min_nodes = pow(2, height);           // Minimum nodes with that height
    int max_nodes = pow(2, height + 1) - 1;   // Maximum nodes in full tree

    cout << "Minimum number of nodes: " << min_nodes << endl;
    cout << "Maximum number of nodes: " << max_nodes << endl;

    return 0;
}

/*Given Ksorted array arranged inthe form of a matrix of size k*k. the task is to merge them 
into onr sorted array. arr[][] = {{1,2,3},{4,5,6},{7,8,9}};
*/

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// Define a structure to hold the heap elements along with row and col
struct HeapElement {
    int val;
    int row;
    int col;

    bool operator>(const HeapElement &other) const {
        return val > other.val;
    }
};

vector<int> mergeKSortedMatrix(int arr[][3], int k) {
    priority_queue<HeapElement, vector<HeapElement>, greater<HeapElement>> minHeap;
    vector<int> result;

    // Step 1: Push first element of each row into the heap
    for (int i = 0; i < k; i++) {
        minHeap.push({arr[i][0], i, 0});
    }

    // Step 2: Extract min and push the next element from the same row
    while (!minHeap.empty()) {
        HeapElement current = minHeap.top();
        minHeap.pop();

        result.push_back(current.val);

        // If the row has more elements, push next element
        if (current.col + 1 < k) {
            minHeap.push({arr[current.row][current.col + 1], current.row, current.col + 1});
        }
    }

    return result;
}

int main() {
    int arr[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int k = 3;

    vector<int> sortedArray = mergeKSortedMatrix(arr, k);

    cout << "Merged Sorted Array: ";
    for (int val : sortedArray) {
        cout << val << " ";
    }

    return 0;
}

/*Given Ksorted array arranged inthe form of a matrix of size k*k. the task is to merge them 
into onr sorted array. arr[][] = {{1,2,3},{4,5,6},{7,8,9}};
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int arr[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    int k = 3;

    vector<int> result;

    // Copy all elements to 1D array
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            result.push_back(arr[i][j]);
        }
    }

    // Sort the array
    sort(result.begin(), result.end());

    // Print
    for (int num : result)
        cout << num << " ";
    return 0;
}

/*Given Ksorted array arranged inthe form of a matrix of size k*k. the task is to merge them 
into onr sorted array. arr[][] = {{1,2,9},{3,35,99},{5,88,100}};
*/
#include <iostream>
#include <queue>
using namespace std;

int main() {
    int arr[3][3] = {{1,2,9},{3,35,99},{5,88,100}};
    int k = 3;
    
    priority_queue<int,vector<int>,greater<int>>p;

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            p.push(arr[i][j]);
        }
    }
    
    while(!p.empty()){
       cout<<p.top()<<", ";
       p.pop();
    }

    return 0;
}

/*Find median of int arr[]={7,11,4,9,15,2,1,18};*/

#include <iostream>
#include <queue>
using namespace std;

void printMedian(int arr[], int size) {
    priority_queue<int> maxHeap; // left half (max heap)
    priority_queue<int, vector<int>, greater<int>> minHeap; // right half (min heap)

    for (int i = 0; i < size; i++) {
        int num = arr[i];

        // Step 1: Push to maxHeap first
        if (maxHeap.empty() || num <= maxHeap.top()) {
            maxHeap.push(num);
        } else {
            minHeap.push(num);
        }

        // Step 2: Balance the heaps
        if (maxHeap.size() > minHeap.size() + 1) {
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        } else if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }

        // Step 3: Get median
        if ((maxHeap.size() + minHeap.size()) % 2 == 0) {
            double median = (maxHeap.top() + minHeap.top()) / 2.0;
            cout << "Median after inserting " << num << " is: " << median << endl;
        } else {
            cout << "Median after inserting " << num << " is: " << maxHeap.top() << endl;
        }
    }
}

int main() {
    int arr[] = {7, 11, 4, 9, 15, 2, 1, 18};
    int size = sizeof(arr) / sizeof(arr[0]);

    printMedian(arr, size);

    return 0;
}

/*Print a char array */

#include <iostream>
#include <cstring>
using namespace std;

int main() {
char arr[]="Ashwini kumar";

int j=0;
while(arr[j]!='\0'){
   cout<<arr[j++];
}
/*
for(int i=0; i<strlen(arr); i++){
   cout<<arr[i];
}*/
    return 0;
}

/*Reverse a array*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> reverse(vector<int>arr1){
   int s=0, e=arr1.size()-1;

while(s<=e){
   swap(arr1[s++],arr1[e--]);
}
return arr1;
}

int main() {
vector<int> arr={2,3,6,50,3,0};
vector<int>v2 =reverse(arr);

for(int i : v2){
 cout<<i<<", ";  
}
    return 0;
}

/*Reverse a string*/
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main()
{
    string str="Hello World";
    reverse(str.begin(), str.end());
    cout<<str;

    return 0;
}

/*Check string is palidrome or not*/

#include <iostream>
#include <string>
using namespace std;

bool check(string str){
      int s=0, e = str.length()-1;
      while(s<e){
         if(str[s]!=str[e])
            return false;
            s++, e--;
      }
   return true;
}

int main()
{
    string str="racecar";
    bool result=check(str);
    cout<<(result ? "string is palidrome" : "String is not palidrome");
    return 0;
}

/*convert a lower case string to upper case and vice versa, (racecar)*/

#include <iostream>
using namespace std;

int main()
{
    string str="racecar";
    int i = 0;
    while(str[i]!='\0'){
       cout<<char(toupper(str[i++]));
    }
    return 0;
}

/*convert a lower case string to upper case and vice versa, (racecar)*/
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main()
{
    string str = "racecar";

    for (char &c : str) {
        c = toupper(c);  // Convert each character to uppercase
    }

    cout << str;  // Output: RACECAR

    return 0;
}

/*convert into lower case string using ASCII concept*/
#include <iostream>
using namespace std;

int main()
{
    string str = "HELLO World123";
    string lowerStr;

    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];
        
        // If uppercase, convert to lowercase using ASCII
       if (ch >= 'A' && ch <= 'Z') {
            ch = ch + 32;
        }

        lowerStr += ch;
    }

    cout << lowerStr;  // Output: hello world123
    return 0;
}

/*Check the string of charactors (AsgwGf12#$&) that how many num, alphabat and special charactors
are there.
*/

#include <iostream>
using namespace std;
int main()
{
   string str = "AsgwGf12#$&";
   int Num=0;
   int Alphabet=0;
   int specChar=0;
   int i=0;
   while(str[i]!='\0'){
      if(str[i]>='0' && str[i]<='9'){
         Num++;
      }else if(tolower(str[i])>='a' && tolower(str[i]<='z')){
         Alphabet++;
      }else
       specChar++;
      
    i++;
   }
   cout<<"Num is-"<<Num<<endl<<"Alphabet is - "<<Alphabet<<endl<<"specChar is -"<<specChar;
   
return 0;
}

/**Used c++ function (isalnum) that give directly the charactor is alpha numeric or not
 * @brief 
 * 
 */
#include <iostream>
using namespace std;
int main()
{
   string str = "AsgwGf12#$&";
   int Num=0;
   int Alphabet=0;
   int specChar=0;
   int i=0;
   while(str[i]!='\0'){
        
        if(isalnum(str[i])){
           Alphabet++;
        }else
         specChar++;
         i++;
}
cout<<"Alpha numeric is - "<<Alphabet<<endl<<"specChar is -"<<specChar;
   
return 0;
}
/* Remove all Occurrences in a string*/
need to write....

/*A subsequence of a string is a new string that is formed from the original string by deleting
some (can be none) of the characters without disturbing the relative positions of the remaining
characters. (i.e., "ace" is a subsequence of "abcde" while "aec" is not).
*/

#include <iostream>
using namespace std;

bool isSubsequence(string sub, string str) {
    int i = 0, j = 0;
    while (i < sub.length() && j < str.length()) {
        if (sub[i] == str[j])
            i++;
        j++;
    }
    return i == sub.length();
}

int main() {
    string sub = "ace";
    string str = "abcde";

    cout << (isSubsequence(sub, str) ? "Yes" : "No") << endl;  // Output: Yes

    return 0;
}

/*Explicit constructor */

#include <iostream>
#include <string>

class A{
  std::string B;
  
  public:
  explicit A(std::string c) : B{c} {}

};

int main()
{
    A a("ashwini");
    A b = std::string ("ashwini");

    return 0;
}

/*Class-Object concept*/
class A{
    int *a;
    
    public:
    A()  : a{nullptr} {cout<<"const"<<endl;}
    A(int *b) :a{b} {cout<<"para"<<endl;}
    A(int m) : a{&m} {cout<<"para wid int"<<endl;}
    //A(int n) : a{new int(n)} {cout<<"para wid int"<<endl;}
    
    void print(){
       cout<<(*a);
    }
  };
  int main()
  {
     int z=50;
      A obj(new int(10));
      A *obj1 = new A();
      A *obj2 = new A(new int(20)); 
      A *obj3 = new A(&z);
      A *obj4 = new A(40);
      obj4->print();
      return 0;
  }

  /*Remove all Occurrences  of string = "daabcbaabcbc", find the target- abc*/

#include <iostream>
#include <vector>

int main()
{
   std::vector<int>num;
   std::string str="daabcbaabcbc";
   std::string target="abc";
   while(str.length()!=0 && str.find("abc")<str.length() ){
   str.erase(str.find("abc"), target.length());
}
std::cout<<str;

    return 0;
}

/*Check the string= "Ac3?e3c&a" is palidrome or not.*/

#include <iostream>
#include <string>
using namespace std;

/*What difference does continue make in this palindrome check code?
It prevents incorrect character comparisons when skipping non-alphanumeric
characters.
If a character is not alphanumeric, we skip the comparison for that loop 
round.
Otherwise, you may compare str[s] or str[e] even when one of them is invalid,
which can lead to wrong results.
*/

bool check(string str){
   int s=0;
   int e=str.length()-1;
   while(s<e){
   if(!isalnum(str[s])){
      s++;continue;
      }
    
    if(!isalnum(str[e])){
       e--;continue;
    } 
   
    if(tolower(str[s])!=tolower(str[e])){
       return false;
    }
   
      s++;
      e--;
   }
   return true;
   
}

int main(){

string str ="Ac3?e3c&&a";
cout<<(check(str) ? "true" : "false");

    return 0;
}

/* Factorial Program in C++*/
#include <iostream>
using namespace std;

int factorial(int n) {
    int result = 1;
    for(int i = 1; i <= n; i++) {
        result *= i; // result = result * i
    }
    return result;
}

int main() {
    int number = 5;
    cout << "Factorial of " << number << " is " << factorial(number);
    return 0;
}

/*sum of each window of size slid_window:*/
#include <iostream>
using namespace std;

void check(int arr[], int size, int slid_window) {
    for (int i = 0; i <= size - slid_window; i++) {
        int current = 0;
        for (int j = 0; j < slid_window; j++) {
            current += arr[i + j];
        }
        cout << "Window starting at index " << i << ": Sum = " << current << endl;
    }
}

int main() {
    int arr[] = {3, 8, 2, 5, 7, 6, 12};
    int size = sizeof(arr) / sizeof(arr[0]);
    int slid_window = 4;

    check(arr, size, slid_window);

    return 0;
}

/*34. we have a int array int arr[]={2,6,2,8,4,6,8,0}; where size of array is equal to the maximum
number in array is 8, then find the frequency of each element and missing element.
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int arr[] = {2, 5, 2, 8, 4, 6, 8, 0};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Create a frequency vector of size 9 (to cover values from 0 to 8)
    vector<int> count(9, 0);

    // Count frequency of each element
    for (int i = 0; i < size; i++) {
        count[arr[i]]++;
    }

    // Print frequency or report missing elements
    for (int i = 0; i < count.size(); i++) {
        if (count[i] > 0) {
            cout << "Element " << i << " appears " << count[i] << " times." << endl;
        } else {
            cout << "Element " << i << " is missing." << endl;
        }
    }

    return 0;
}

/*Break the words and print*/
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

int main() {
    string text = "ashwini kumar";  // instead of 's'
    stringstream reader(text);      // instead of 'ss'
    vector<string> words;
    string singleWord;

    while (reader >> singleWord) {
        words.push_back(singleWord);
    }

    for (auto w : words) {
        cout << w << endl;
    }

    return 0;
}

/*Swap two numbers without using temp*/


#include <iostream>
using namespace std;

int main()
{
   int a=10, b=15;
    
/*  a=a+b;
    b=a-b;
    a=a-b;
    cout<<a<<" ,"<<b;*/
     
/*  a=a^b;
    b=a^b;
    a=a^b;
    cout<<a<<" ,"<<b;*/
    
/*  [&](){a=15,b=10;}();
    cout<<a<<", "<<b;
*/

/*  swap(a,b);
    cout<<a<<", "<<b;*/
    
    /*Warning: for below code
Will crash if b = 0 (division by zero)
Can also cause overflow if the product is too large
Not safe for floating-point numbers due to precision issues*/
     a = a*b;   
     b = a/b;
     a = a/b;
    cout<<a<<", "<<b;
    return 0;
}

/*What is Variadic Templates.*/

#include <iostream>
using namespace std;

/*
This is the termination condition for recursion.
When there are no arguments left to process, this function gets called.
It just prints a newline and stops recursion.*/
void Ranway(){
   
}


/*
A is the type of the first argument.
Param... is a parameter pack that represents the remaining arguments.
Inside the function:
It prints the current argument n.
Then it recursively calls itself: Ranway(rest...).*/
template<typename k, typename...param>
void Ranway(k n, param...rest){
   cout<<"my no is :- "<<n<<endl;
   Ranway(rest...);
}

int main()
{
    Ranway("abc", 10, 'k'); 
    return 0;
}

/*Variadic Templates with fold expression*/
#include <iostream>
using namespace std;

/*Here we are using fold expression*/
template<typename...param>
void Ranway(param...rest){
  //((cout<<"my no is :- "<<rest<<endl),...); //or
   (cout<<"time is :- "<<...<<rest);
}

int main()
{
    Ranway(10,":00"," am"); 
    return 0;
}

/*Variadic Templates used in log*/
#include <iostream>

template<typename... Args>
void log(Args... args) {
    (std::cout << ... << args) << std::endl;  // Fold expression
}

int main() {
    log("User:", 101, "logged in at", "10:30 AM");
    return 0;
}

/*tuple*/
#include <iostream>
#include <tuple>
#include <variant>
using namespace std;

int main(){
tuple<int,string,char>obj(10,"ash",'c');
cout<<get<0>(obj)<<endl;
cout<<get<1>(obj)<<endl;
cout<<get<2>(obj)<<endl;
return 0;
}

/*Use of Make_tiple*/
tuple<int, string> getUser() {
    return make_tuple(42, "Alice");
} //or

tuple<int, string> getUser() {
    int a=42;
    string b="Alice";
    return make_tuple(a,b);
}

//full code Use of Make_tipleUse of Make_tiple
#include <iostream>
#include <tuple>
#include <string>
using namespace std;

// Function returns a tuple containing user data
tuple<int, string, int> getUserData() {
    int id = 101;
    string name = "Ashwini";
    int age = 28;
    return make_tuple(id, name, age);
}

int main() {
    auto [id, name, age] = getUserData(); // Structured bindings (C++17)

    cout << "User ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;

    return 0;
}

/*Find one duplicate number in an array of int arr[]={1,2,3,4,5,6,7,7,8,9};*/
#include <iostream>
using namespace std;

void Dup(int arr[], int size){
   int common=0;
   for(int i=0; i<size; i++){
      common^=arr[i];
   }
   
   for(int i=1; i<size; i++){
      common^=i;
      
   }
   cout<<"Duplicate no is :- "<<common;
}


int main(){
   int arr[]={1,2,3,4,5,6,7,7,8,9};
   int size = sizeof(arr)/sizeof(arr[0]);
   Dup(arr,size);
   
   
   return 0;
}

/*--------------Preppare_Sept_2025-----------------*/

//1. max in array
#include <iostream>
using namespace std;

int fun(int A[], int size){
    int min = A[0];
   for(int i=0;i<size;i++){
      if(A[i]>=min){
      min = A[i];
      }
   }
   return min;
}

int main()
{
   int A[]={1,2,3,10,5,6,7,100};
   int size = sizeof(A)/sizeof(A[0]);
   int b = fun(A, size);
   cout<< b;
    return 0;
}

//or
#include <iostream>
#include <climits>
using namespace std;

int fun(int A[], int size){
    int smallest = INT_MAX;
   for(int i=0;i<size;i++){
      if(A[i]<smallest){
      smallest = A[i];
      }
   }
   return smallest;
}

int main()
{
   int A[]={1,2,3,10,0,6,7,100};
   int size = sizeof(A)/sizeof(A[0]);
   int b = fun(A, size);
   cout<< b;
    return 0;
}

//2. Large number in array

#include <iostream>
#include <climits>
using namespace std;

int fun(int A[], int size){
    int Big = INT_MIN;
   for(int i=0;i<size;i++){
      if(A[i]>Big){
      Big = A[i];
      }
   }
   return Big;
}

int main()
{
   int A[]={1,2,3,10,0,6,7,100};
   int size = sizeof(A)/sizeof(A[0]);
   int b = fun(A, size);
   cout<< b;
    return 0;
}

//3. write code for checking min and max both in an array (3 way to check)
//need to write index for above min and max both in an array 
//https://www.youtube.com/watch?v=8wmn7k1TTcI 

#include <iostream>
#include <climits>
using namespace std;

void fun(int A[], int size) {
    int smallest = INT_MAX;
    int larg = INT_MIN;

    for(int i = 0; i < size; i++) {
        if(A[i] < smallest) smallest = A[i];
        if(A[i] > larg)     larg = A[i];
    }

    cout << "Smallest: " << smallest << "  Largest: " << larg << endl;
}

int main() {
    int A[] = {1, 2, 3, 10, 0, 6, 7, 100};
    int size = sizeof(A)/sizeof(A[0]);
    fun(A, size);
    return 0;
}

//4. Find the index of a value is equal to 6 in an array 
//   int A[] = {1, 2, 3, 10, 0, 6, 7, 100}, if not find return -1.
#include <iostream>
#include <climits>
using namespace std;

void fun(int A[], int size) {
    int target=6;
for(int i =0; i<size; i++){
   if(target == A[i]){ 
   cout<<"Target index is :"<<i;
   }
}
}

int main() {
    int A[] = {1, 2, 3, 10, 0, 6, 7, 100};
    int size = sizeof(A)/sizeof(A[0]);
    fun(A, size);
    return 0;
}

//or
int fun(int A[], int size) {
    int target = 6;
    for(int i = 0; i < size; i++) {
        if(target == A[i]) { 
            return i;   // ✅ returns index if found
        }
    }
}  // ❌ what if target is NOT found?

//correct way is below
#include <iostream>
#include <climits>
using namespace std;

int fun(int A[], int size) {
    int target=6;
for(int i =0; i<size; i++){
   if(target == A[i]){ 
   return i;
   }
}
return -1;
}

int main() {
    int A[] = {1, 2, 3, 10, 0, 6, 9, 100};
    int size = sizeof(A)/sizeof(A[0]);
    int find = fun(A, size);
    cout<<find;
    return 0;
}

//5.Swap the next value to each other of 
//vector<int>v = {1, 2, 3, 10, 0, 6, 9, 100} having even element

#include <iostream>
#include <vector>
using namespace std;

void fun(vector<int>b) {
   for(int i=0; i<b.size();i=i+2){
      if((i+1)<b.size()){
      swap(b[i],b[i+1]);
      }
   }
   for(auto value : b){
      cout<<value<<", ";
   }
}

int main() {
    vector<int>v = {1, 2, 3, 10, 0, 6, 9, 100};
    fun(v);
    return 0;
}

//or having odd element
#include <iostream>
#include <vector>
using namespace std;

void fun(vector<int>b) {
   for(int i=0; i<b.size();i=i+2){
      if((i+1)<b.size()){
      swap(b[i],b[i+1]);
      }
   }
   for(auto value : b){
      cout<<value<<", ";
   }
}

int main() {
    vector<int>v = {1, 2, 3, 10, 0, 6, 9};
    fun(v);
    return 0;
}

//or
#include <iostream>
#include <vector>
using namespace std;

 void findInt(vector<int>&v) {
  int i=0, j=v.size()-1;
  while(i<j){
   /*  v[i]=v[i]^v[j];
     v[j]=v[i]^v[j];
     v[i]=v[i]^v[j];*/
     
     v[i]=v[i]+v[j];  //We can use swap function or tenp also for swaping.
     v[j]=v[i]-v[j];
     v[i]=v[i]-v[j];
   i++,j--;
  }
  for(auto t: v){
     cout<<t<<",";
  }
}

int main() {
    vector<int> v = {0,1,5,0,12,0,};
    findInt(v);
    return 0;
}

//6. find unique number in an Array having odd length in which other 
//numbers available 2 times in vector<int>v={2,1,9,3,2,9,3}(need to do)
//find the duplicate number in vector<int>v={1,2,4,3,2}

#include <iostream>
#include <vector>
using namespace std;

void fun(vector<int>b) {
   int miss_num=0;
   
   for(int i=0; i<b.size(); i++){
      miss_num = miss_num^b[i];
   }
   
   for(int i=0; i<b.size(); i++){
      miss_num=miss_num^i;
   }
   cout<<miss_num;
}

int main() {
    vector<int>v = {1,2,4,3,2};
    fun(v);
    return 0;
}

//Find all duplicate in an vector

#include <iostream>
#include <vector>
using namespace std;

vector<int> Dup(vector<int>&b){
   vector<int>result;
   
   for(auto a : b){
      int indx = abs(a)-1;
      if(b[indx]>0){
         b[indx] = -b[indx];
         
      }else{
         result.push_back(abs(a));
      }
   }
   return result;
}
int main() {
vector<int>v={1,4,2,2,4,6};
vector<int>ru = Dup(v);
for(auto i : ru){
   cout<<i<<" ,";
}
    return 0;
}
//7. Find the intersection elements between two array.
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

vector<int> findInt(vector<int>&b, vector<int>&b1){
   vector<int>result;
   
   for(int i=0; i<b.size(); i++){
      
      for(int j=0; j<b1.size(); j++){
        if(b1[i]<b[j]){  //if both array is shorted then only add this line
            break;
         }
         if(b[i]==b1[j]){
            result.push_back(b[i]);
            b1[j] = INT_MIN;
            break;
         }
      }
   }
   return result;
}

int main(){
   vector<int>v = {1,2,3,4,3,4};
   vector<int>v1 = {2,2,3,3,4};
   vector<int>result = findInt(v,v1);
   for(auto t : result){
      cout<<t<<" ,";
   }
   return 0;
}

//Find the pair if sum is equal to 5.

#include <iostream>
#include <vector>
using namespace std;

vector<pair<int,int>> findInt(vector<int>& b, int sum) {
    vector<pair<int,int>> result;
    int i = 0, j = b.size() - 1;

    while (i < j) {
        int s = b[i] + b[j];
        if (s == sum) {
            result.push_back({b[i], b[j]});
            i++;
            j--;
        } else if (s < sum) {
            i++;   // need a bigger sum
        } else {
            j--;   // need a smaller sum
        }
    }
    return result;
}

int main() {
    vector<int> v = {1,2,3,4,5};
    int sum = 5;
    vector<pair<int,int>> result = findInt(v, sum);

    for (auto &t : result) {
        cout << "(" << t.first << "," << t.second << ") ";
    }
    return 0;
}

// Find the triple element sum is 8 of vector<int> v = {1,2,3,4,5};

#include <iostream>
#include <vector>
using namespace std;

 void findInt(vector<int>&v, int sum) {
    
    bool find=false;
    for(int i=0; i<v.size(); i++){
       for(int j=i+1; j<v.size(); j++){
          for(int k=j+1; k<v.size(); k++){
             if(v[i]+v[j]+v[k]==8){
              cout<<"("<<v[i]<<","<<v[j]<<","<<v[k]<<") ,";
                find = true;
             }
          }
       }
    }
    
    if(!find){
       cout<<"not find triple sum";
    }
}

int main() {
    vector<int> v = {1,2,3,4,5};
    int sum = 8;
    findInt(v, sum);
    return 0;
}

// move non-zero to left
#include <iostream>
#include <vector>
using namespace std;

 void findInt(vector<int>&v) {
    int i=0,j=0;
    
    while(j<v.size()){
       if(v[j]!=0){
          v[i]=v[j];
          i++;
          j++;
       }else{
          j++;
       }
    }
    while(i<v.size()){
       v[i++]=0;
    }
    for(auto t: v){
       cout<<t<<",";
    }
    
 }

int main() {
    vector<int> v = {0,1,5,0,12,0,9};
    findInt(v);
    return 0;
}

// Find the maximum subarray of v = {1, 2, -3, -10, 0, 6, -7, -4}
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

 void findInt(vector<int>&v) {
     int maxnum=INT_MIN;
    for(int st=0; st<v.size(); st++){
         int cursum=0;
       for(int end=st; end<v.size(); end++){
            cursum+=v[end];
            maxnum = max(maxnum,cursum);
       }
    }
   cout<<maxnum;
}

int main() {
    vector<int> v = {1, 2, -3, -10, 0, 6, -7, -4};
    findInt(v);
    return 0;
}


