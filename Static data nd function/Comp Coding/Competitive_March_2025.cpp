/*Find the duplicate value in array(Bosch)*/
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
    int arr[5] = {1, 4, 3, 2, 2};  // Example array with duplicate 8
    int duplicate = findDuplicate(arr, 5);
    cout << "Duplicate value: " << duplicate << endl;
    return 0;
}

//above wid some change//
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
    int arr[5] = {1, 3, 3, 4, 2};  // Example array with duplicate 8
    //int duplicate = findDuplicate(arr, 5);
    //cout << "Duplicate value: " << duplicate << endl;
    cout << findDuplicate(arr, 5);
    return 0;
}  

/*find common number or intersection in arr={1,2,5,5,7} and arr1={7,5,8};*/

#include <iostream>
#include <vector>
using namespace std;
int fun(vector<int>arr,int n,vector<int> arr1, int n1){
   vector<int>final;
   for(int i=0; i<arr.size(); i++){
      int element = arr.at(i);
      //cout<<element<<"--"<<endl;
      for(int j=0; j<arr1.size(); j++){
         if(element==arr1.at(j)){
            final.push_back(element);
            arr1.at(j)=-1;
            break;
         }
        // cout << element <<endl;
      }
   }
   for(int s: final){
      cout<<s;
   }
   return 0;
}
int main(){
   vector<int> arr={1,2,5,5,7};
   vector<int> arr1={7,5,8};
   fun(arr,arr.size(),arr1,arr1.size());
   return 0;
}

/*Leap Year Check*/
#include <iostream>
using namespace std;

bool isLeapYear(int year) {
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        return true;
    }
    return false;
}

int main() {
    int year;
    cout << "Enter a year: ";
    cin >> year;
    
    if (isLeapYear(year)) {
        cout << year << " is a leap year." << endl;
        cout << "Example: 2024 is a leap year because it is divisible by 4 but not by 100." << endl;
        cout << "Another example: 2016 is also a leap year for the same reason." << endl;
    } else {
        cout << year << " is not a leap year." << endl;
    }
    
    return 0;
}
/* leap year*/
#include <iostream>
#include <cstdint>
using namespace std;
bool isdivisible(uint16_t value){
   if((value%4==0 && value%100 !=0) || (value % 400 ==0)){
      return true;
      }
      return false;
   }
   
int main()
{
   uint16_t value;
   cin>> value;
   cout<< isdivisible(value);
    return 0;
}

/* function returing  two variables*/

#include <iostream>
#include <cstdint>
using namespace std;

pair<int, int> fun(int a, int b) {
   a = 10;
   b = 20;
   return pair<int, int>(a, b); // Explicit pair initialization
}

int main() {
   int a = 90;
   int b = 50;
   pair<int, int> result = fun(a, b);
   cout << "a: " << result.first << ", b: " << result.second;
   return 0;
}

/*---*/
#include <iostream>
#include <cstdint>
using namespace std;
pair<int,int> fun(int a, int b){
   a = 10;
   b = 20;
   return pair<int,int> (a,b);
}

int main()
{
   int a=90;
   int b=50;
   cout<<"org--- " <<a<< "  and  " <<b <<endl;
   pair<int,int> v= fun(a,b);
   cout<<v.first<< endl<< v.second;
   return 0;
}
/*---*/

#include <iostream>
#include <cstdint>
using namespace std;
pair<int,int> fun(int* a, int* b){
   *a = 10;
   *b = 20;
   return pair<int,int> (*a,*b);
}

int main()
{
   int a=90;
   int b=50;
   cout<<"org--- " <<a<< "  and  " <<b <<endl;
   pair<int,int> v= fun(&a,&b);
   cout<<v.first<< endl<< v.second;
   return 0;
}

/*call by value*/
#include <iostream>
#include <cstdint>
using namespace std;
void fun(int a, int b){
   int temp = a;
    a = b;
    b = temp;
}

int main()
{
   int a=90;
   int b=50;
   cout<<"org---"<<a<<" & "<<b<<endl;
   fun(a,b);
   cout<<"after change---"<<a<<" & "<<b<<endl;
   return 0;
}

/*call by pointer*/
#include <iostream>
#include <cstdint>
using namespace std;
void fun(int *a, int *b){
   int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
   int a=90;
   int b=50;
   cout<<"org---"<<a<<" & "<<b<<endl;
   fun(&a,&b);
   cout<<"after change---"<<a<<" & "<<b<<endl;
   return 0;
}

/*call by reference*/

/*Switch case */
#include <iostream>
using namespace std;
int main() {
    char A;
    cin >> A;  // Read a single character input

    switch (A) {
        case 'M':
            cout << "Monday" << endl;
            break;
        case 'T':
            cout << "Tuesday" << endl;
            break;
        default:
            cout << "Sunday" << endl;
            break;
    }

    return 0;
}
/*SWITCH RETURN*/
#include <iostream>
using namespace std;
int fun(char A){
switch(A) {
   case 'M':
        return 1;
        break;
   case 'T':
        return 2;
        break;
   default:
        return 3;
        break;
     }
   }

int main()
{
char A;
cin>>A;
cout<<fun(A);

    return 0;
}
/* while and if condition use*/
#include <iostream>
using namespace std;
int main()
{
   int a = 10;
while(a>2){
   int b;
   cin>>b;
   if(b<3){
   cout<<b;
   break;
   cout<<b;
   }else{
      while(a>3){
         cout<<"wrong";
      }
   }
}
return 0;
}

/* array with pointer*/

#include <iostream>
using namespace std;

int main() {
    int *a = new int[6]; // Dynamically allocated array

    // Assigning values to the array
    for (int i = 0; i < 6; i++) {
        a[i] = i * 10; // Storing multiples of 10 for demonstration
    }

    // Printing the values
    cout << "Array elements: ";
    for (int i = 0; i < 6; i++) {
        cout << a[i] << " ";
    }
    cout << endl;

    // Free the allocated memory to avoid memory leaks
    /*Using delete instead of delete[] will only free the first element of the array, 
    leading to a memory leak or crash. */
    delete[] a;

    return 0;
}
/* pointer array with array*/
#include <iostream>
using namespace std;

int main() {
    int b[4] = {10, 20, 30, 40};  // Normal integer array
    int *a = b;  // Pointer 'a' points to the first element of 'b'

    // Printing values using pointer 'a'
    cout << "Array elements using pointer: ";
    for (int i = 0; i < 4; i++) {
        cout << a[i] << " "; // Equivalent to *(a + i)
    }
    cout << endl;

    return 0;
}

/*Class clling objects*/
#include <iostream>
using namespace std;

class Update{
  int a;
  int b;
  
  public:
          Update(){cout<<"1"<<endl;}
          Update(int x, int y) : a{x},b{y}{cout<<"2"<<endl;}
          Update(const Update &z) : a{z.a},b{z.b}{cout<<"3"<<endl;}
         ~Update(){cout<<"deconst"<< endl;}
};

int main()
{
    /*Default const- 4,Parametri const -2 times,Copy const-1, econstructor-7 */
    // we can create the objectthis way also- Update u=2,v1(3,8),v2,v3;

    Update u, v1, v2, v3;  // Calls default constructor 4 times
    Update u1(1, 2), u3(1, 8);  // Calls parameterized constructor 2 times
    Update u2 = u1;  // Calls copy constructor 1 time
    u1 = u3;  // Calls the default assignment operator, not the copy constructor
return 0;
}

/*Deconstructor with pointer Data member*/
#include <iostream>
using namespace std;

class Update {
    int *a;
    int *b;

public:
    // Default constructor
    Update() : a{nullptr}, b{nullptr} {
        cout << "1" << endl;
    }

    // Parameterized constructor
    Update(int *x, int *y) : a{x}, b{y} {
        cout << "2" << endl;
    }

    // Destructor
    ~Update() {
        delete a;
        delete b;
        cout << "deconst" << endl;
    }
};

int main() {  
    // Correct object creation
    Update n(new int(10), new int(20));

    return 0;
}

/*Deconstructor with pointer Data member*/
#include <iostream>
using namespace std;

class Update {
    int *a;
    int *b;

public:
    // Default constructor
    Update() : a{nullptr}, b{nullptr} {
        cout << "1" << endl;
    }

    // Parameterized constructor (allocating memory)
    Update(int x, int y) {
        a = new int(x);
        b = new int(y);
        cout << "2" << endl;
    }

    // Destructor (deallocating memory)
    ~Update() {
        delete a;
        delete b;
        cout << "deconst" << endl;
    }

    // Function to display values
    void display() {
        if (a && b)
            cout << "a = " << *a << ", b = " << *b << endl;
        else
            cout << "Pointers not initialized!" << endl;
    }
};

int main() {  
    int *A = new int();
    *A = 10;

    Update m;      // Calls default constructor
    Update m1(5, 7); // Calls parameterized constructor

    m1.display();  // Display values

    delete A; // Clean up dynamically allocated memory

    return 0;
}

/*When Objects Need to Persist Beyond Function Calls*/
#include <iostream>
using namespace std;

class Car {
public:
    string brand;
    Car(string b) : brand(b) {}
    void show() { cout << "Car Brand: " << brand << endl; }
};

int main() {
    Car *c = new Car("Tesla");  // Created on heap
    c->show();
    delete c;  // Free memory
    return 0;
}

/*class-level variable having array, so through a object pass array and display.*/
#include <iostream>
using namespace std;

class FuelMng {
private:
    int a[5];  // Private integer array of size 5

public:
    // Constructor to initialize array elements to 0
    FuelMng() {
        for (int i = 0; i < 5; i++) {
            a[i] = 0;
        }
    }

    // Method to input values into the array
    void inputValues() {
        cout << "Enter 5 fuel readings: ";
        for (int i = 0; i < 5; i++) {
            cin >> a[i];
        }
    }

    // Method to display the values
    void displayValues() {
        cout << "Fuel Readings: ";
        for (int i = 0; i < 5; i++) {
            cout << a[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    FuelMng vehicles[2];  // Creating an array of 2 objects

    // Input and display fuel readings for each vehicle
    for (int i = 0; i < 2; i++) {
        cout << "Vehicle " << i + 1 << ":" << endl;
        vehicles[i].inputValues();
    }

    cout << "\nDisplaying Fuel Readings:\n";
    for (int i = 0; i < 2; i++) {
        cout << "Vehicle " << i + 1 << ": ";
        vehicles[i].displayValues();
    }

    return 0;
}

/*using statis variavle in class level, tell how many objects are created.*/
#include <iostream>
using namespace std;

class FuelMng {
  static int count;
  
 public:
 FuelMng(){count++;}
 void ObjCont(){cout<<count;}
};

int FuelMng :: count = 0;
int main() {
FuelMng f1,f2,f3,f4;
f1.ObjCont();


    return 0;
}

/*using statis variavle in class level, tell how many objects are created.*/
#include <iostream>

class Test {
private:
    static int count;  // Shared by all objects
public:
    Test() { count++; }
    static int getCount() { return count; } // Static function can access static members
};

int Test::count = 0;  // Initialization outside the class

int main() {
    Test t1, t2, t3;
    std::cout << "Total objects created: " << Test::getCount() << std::endl;
    return 0;
}
/*create utility function. or using const variable*/
#include <iostream>
using namespace std;
class CircleArea{
  float b;
  const float a;

  
  public:
  CircleArea(float c, float c1=3.14) : b{c},a{c1} {cout<<c*c*c1;}
};

int main(){
   int v;
   cin>>v;
   CircleArea obj(v);
   
   return 0;
}

/*create utility function using- inline-static function-default parameter*/
#include <iostream>
using namespace std;
class CircleArea{

  public:
  inline static float Area(float c, float c1=3.14) {
     
     return c*c*c1;
     
  }
};

int main(){
   int a;
   cin>>a;
cout<<CircleArea::Area(a);
   
   return 0;
}

/*Class-level variable is reference variable*/

#include <iostream>
using namespace std;

class A{
  int &a;

 public:
 A(int &s) : a{s}{cout<<a;}
  
};

int main(){
int x = 10;
A v(x);
   
   return 0;
}

/*copy and assignment operator*/

#include <iostream>
using namespace std;

class Demo {
       int x;
public:


    // Constructor
    Demo(int val) { x = val;
    
       cout<<"para const"<<endl;
    }
    
    Demo(const Demo& b) : x{b.x} {cout<<" copy const called"<<endl;}

    // Copy Assignment Operator
    Demo& operator=(const Demo &obj) {
        x = obj.x;
        cout << "Assignment Operator Called" << endl;
        return *this;
    }
    ~Demo() {cout<<"dest"<<endl;}
};

int main() {
    Demo obj1(10), obj2(20),bb(30);
    obj2 = obj1;  // ✅ Copy assignment (obj2 is already created)
    //cout << obj2.x << endl;  // Output: 10
    bb = obj1;
    return 0;
}

/*Pointer class level data member*/
#include <iostream>
using namespace std;

class Demo {
       int *x;
       
       public:
       Demo(int a) : x{new int(a)} {}
};

int main() {
    Demo obj1(10);
    return 0;
}

/*3. Given an integer array nums, move all 0's to the end of it while maintaining the relative order of the non-zero elements.

Note that you must do this in-place without making a copy of the array.
Example 1:
Input: nums = [0,1,0,3,12]
Output: [1,3,12,0,0]*/
#include <iostream>
#include <vector>
using namespace std;

void moveZeroes(vector<int>& nums) {
    int j = 0; // Position to place the next non-zero element

    // Move all non-zero elements to the front
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] != 0) {
            swap(nums[i], nums[j]);
            j++;
        }
    }
}

int main() {
    vector<int> nums = {0, 1, 0, 3, 12};

    moveZeroes(nums);

    // Print modified array
    for (int num : nums) {
        cout << num << " ";
    }
    return 0;
}

/*move all 0's to the end int arr[]={1,9,0,4,0,7,9,6}*/
#include <iostream>
using namespace std;

void Dup(int arr[], int size){
   int currentPost=0;
   for(int i=0; i<size; i++){
        if(arr[i]!=0){
           arr[currentPost] = arr[i];
           currentPost++;
        }
      }
      
      while(currentPost<size){
         arr[currentPost++]=0;
      }
        
     for(int i=0; i<size; i++){
        cout<<arr[i]<<", ";
     }  
}


int main(){
   int arr[]={1,9,0,4,0,7,9,6};
   int size = sizeof(arr)/sizeof(arr[0]);
   Dup(arr,size);
   

   return 0;
}

/*Move all non-zero elements to the front like this
2,5,1,5,9,0,0,0*/
#include <iostream>
using namespace std;

void Rearr(int arr[], int size){
int j=0;
for(int i=0; i<size; i++){
if(arr[i]!=0){
swap(arr[i],arr[j]);
j++;
}
}
}
void print(int arr[], int size){
for(int i=0; i<size; i++){
   cout<<arr[i];
}  
}

int main(){
int arr[]={2,5,0,1,5,0,0,9};
int size=sizeof(arr)/sizeof(arr[0]);
Rearr(arr,size);
print(arr,size);

return 0;
}

/*Move all non-zero elements to end*/
#include <iostream>
using namespace std;

void Dup(int arr[], int size){
   int currentPost=(size-1);
   for(int i=size-1; i>=0; i--){
        if(arr[i]!=0){
           arr[currentPost] = arr[i];
           currentPost--;
        }
      }
      
      while(currentPost>=0){
         arr[currentPost--]=0;
      }
        
     for(int i=0; i<size; i++){
        cout<<arr[i]<<", ";
     }  
}
int main(){
   int arr[]={1,9,0,4,0,7,9,6};
   int size = sizeof(arr)/sizeof(arr[0]);
   Dup(arr,size);
   return 0;
}


/*Move all non-zero elements to the end of array={1,4,0,4,0,3,9}, 
after resutl the array should be like array={0,0,1,4,4,3,9}*/
#include <iostream>
using namespace std;

// Function to move all non-zero elements to the end, keeping their order
void moveNonZeroToEnd(int arr[], int size) {
    int j = size - 1; // Pointer to track where the last non-zero should be placed

    // Traverse from right to left
    for (int i = size - 1; i >= 0; i--) {
        if (arr[i] != 0) {
            arr[j] = arr[i]; // Move non-zero to the last available position
            j--; // Move position backward
        }
    }

    // Fill the remaining elements (from index 0 to j) with 0
    while (j >= 0) {
        arr[j] = 0;
        j--;
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    int arr[] = {1, 4, 0, 4, 0, 3, 9}; // Given array
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Original array: ";
    printArray(arr, size);

    moveNonZeroToEnd(arr, size); // Function call to rearrange elements

    cout << "Modified array: ";
    printArray(arr, size);

    return 0;
}

/*Remove Duplicates from Sorted Array
Input: nums = [0,0,1,1,1,2,2,3,3,4]
Output: 5, nums = [0,1,2,3,4,_,_,_,_,_]*/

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

/*Def const called but not for 
Node(int a){
			      val=a;
			      next = nullptr;
			   }*/
#include <iostream>
using namespace std;

class Node{
            int val;
			   Node * next;
			   
			   public:
			   Node() : val{0}, next{nullptr} {
			      val=0;
			      next=nullptr;
			      cout<<"const";
			   }
			   Node(int a){
			      val=a;
			      next = new Node();
			   }

};

int main(){
   Node *Head = new Node(6);
   return 0;
}
/*Create nodes in Linked list with static*/
#include <iostream>
using namespace std;
class Node{
   int val;
	 Node *next;
	 public:
Node() : val{0}, next{nullptr}{}

Node(int x) : val{x}, next{nullptr}{}

static void insertNode(Node* &Head, int x){
Node *temp = new Node(x);
temp->next=Head;
Head=temp;
}

static void print(Node* &Head){
Node *temp = Head;
while(temp!=nullptr){
cout<<temp->val;
temp=temp->next;
}
}
};

int main(){

Node *Head=new Node(20);
Node::insertNode(Head, 20);
Node::print(Head);
return 0;
}

/*Create nodes in Linked list*/
#include <iostream>
using namespace std;

class Node{
         int val;
			Node * next;
public:
       Node() : val{0}, next{nullptr} {}
       Node(int num){
          val = num;
          next = nullptr;
          //cout<<"const";
       }
       
void insertNode(Node* &Head, int val){
   Node* temp = new Node(val);
   temp->next = Head;
   Head = temp;
}       

void print(Node* &Head){
   Node* temp = Head;
   while(temp!=nullptr){
   temp=temp->next;
   }
      cout<<temp->val;
}
};

int main()
{

   Node* Head = new Node();
   int arr[]={5,7,3,8,5,2,6,9};
   int size = sizeof(arr)/sizeof(arr[0]);
   for(int i=0; i<size; i++){
      n2->insertNode(Head, arr[i]);
   }
      print(Head);
   
    return 0;
}

/* Given an array nums of size n, return the majority element.
Input: nums = [2,2,1,1,1,2,2]
Output: 2 */

#include <iostream>
using namespace std;

int majorityElement(int arr[], int size){
   int majority = arr[0];
   int vote = 1;
   
   for(int i=0; i<size; i++){
      if(vote==0){
         vote++;
         majority = arr[i];
      }else if(majority==arr[i]){
         vote++;
      }else
       vote--;
   }
 return majority;
}

int main(){
int arr[]={2,2,1,1,1,2,2};
int size=sizeof(arr)/sizeof(arr[0]);
cout<<" major num = " << majorityElement(arr,size);
return 0;
}
/*Find the majority element*/

#include <iostream>
#include <unordered_map>
using namespace std;

void Dup(int arr[],int size){
unordered_map<int,int>m;

int max_count=0;
int max_num;

for(int i=0; i<size; i++){
   m[i]++;
   if(m[i]>max_count){
      max_count = m[i];
      max_num = i;
      }
   }
cout<<max_count;
}

int main(){
   int arr[]={2,2,1,1,1,2,2};
   int size = sizeof(arr)/sizeof(arr[0]);
   Dup(arr,size);
   return 0;
}

/*Set uses*/
#include <iostream>
#include <set> // For set
using namespace std;

int removeDuplicates(int nums[], int size) {
    set<int> uniqueElements(nums, nums + size); // Store unique values in a set

    int index = 0;
    for (int num : uniqueElements) {
        nums[index++] = num; // Copy back unique values to array
    }

    return index; // Return new array size
}

int main() {
    int nums[] = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4}; // Input array
    int size = sizeof(nums) / sizeof(nums[0]);

    int newSize = removeDuplicates(nums, size);

    cout << "Updated Array: ";
    for (int i = 0; i < newSize; i++) {
        cout << nums[i] << " ";
    }
    cout << "\nNew Length: " << newSize << endl;

    return 0;
}

/*min,max,mid in a array through set<>*/

#include <iostream>
#include <set>
using namespace std;

void element(int arr[],int size){
   set<int>change(arr, arr+size);
   int i=0;
   for(int num : change){
      arr[i]=num;
      i++;
   }
   cout<<"min is - "<<arr[0]<<endl;
   cout<<"max is - "<<arr[size-1]<<endl;
   cout<<"mid is - "<<arr[size/2]<<endl;
}

int main(){
   int arr[]={3,97,25,5,0,10,39,12};
   int size = sizeof(arr)/sizeof(arr[0]);
   element(arr,size);
   return 0;
}

/*Find the min value in a array*/

#include <iostream>
using namespace std;

void element(int arr[],int size){
int min = arr[0];
for(int i=0; i<size; i++){
 while(min>arr[i]){
    min = arr[i];
 }
}
cout<<min;
}

int main(){
   int arr[]={100,97,25,5,0,-1,39,12};
   int size = sizeof(arr)/sizeof(arr[0]);
   element(arr,size);
   return 0;
}
/*find the max in a array*/
#include <iostream>
using namespace std;

void element(int arr[],int size){
int max = arr[0];
for(int i=0; i<size; i++){
 while(max<arr[i]){
    max = arr[i];
 }
}
cout<<max;
}

int main(){
   int arr[]={100,97,25,5,0,-1,39,12};
   int size = sizeof(arr)/sizeof(arr[0]);
   element(arr,size);
   return 0;
}

/*Given an integer array nums, rotate the array to the right by k=3 steps
Input: nums = [1,2,3,4,5,6,7], k = 3
Output: [5,6,7,1,2,3,4]*/

#include <iostream>
#include <algorithm>
using namespace std;

void rotate(int arr[], int k, int size){
int arr1[size];
for(int i=0; i<size; i++){
arr1[(i+k)%size] = arr[i];
}
copy(arr1, arr1+size, arr);
for(int i=0; i<size; i++){
cout<<arr[i];
}
}

int main(){
int arr[]= {1,2,3,4,5,6,7};
rotate(arr,3,7);
return 0;
}

/*Linked list with inherihance*/
#include <iostream>
using namespace std;

// Base class: defines node structure
class Node {
protected:
    int val;
    Node* next;

public:
    Node() : val{0}, next{nullptr} {}

    Node(int x) : val{x}, next{nullptr} {}

    int getVal() const { return val; }
    Node* getNext() const { return next; }
};

// Derived class: handles list operations
class LinkedList : public Node {
private:
    Node* Head;

public:
    LinkedList() : Head{nullptr} {}

    void insertNode(int x) {
        Node* temp = new Node(x);
        temp->next = Head;
        Head = temp;
    }

    void print() {
        Node* temp = Head;
        while (temp != nullptr) {
            cout << temp->getVal() << " ";
            temp = temp->getNext();
        }
        cout << endl;
    }
};

int main() {
    LinkedList list;
    list.insertNode(10);
    list.insertNode(20);
    list.insertNode(30);
    list.print();  // Output: 30 20 10

    return 0;
}

/*Linked list-inherihance-friend class*/
#include <iostream>
using namespace std;

// Base class: defines node structure
class Node {
protected:
    int val;
    Node* next;

public:
    Node() : val{0}, next{nullptr} {}

    Node(int x) : val{x}, next{nullptr} {}

    friend class LinkedList;  // Grant access to LinkedList class
};

// Derived class: contains list operations
class LinkedList : public Node {
private:
    Node* Head;

public:
    LinkedList() : Head{nullptr} {}

    void insertNode(int x) {
        Node* temp = new Node(x);
        temp->next = Head;
        Head = temp;
    }

    void print() {
        Node* temp = Head;
        while (temp != nullptr) {
            cout << temp->val << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    LinkedList list;
    list.insertNode(10);
    list.insertNode(20);
    list.insertNode(30);
    list.print();  // Output: 30 20 10

    return 0;
}

/*find unique number in an Array having odd length */

#include <iostream>
#include <algorithm>  // For std::sort, std::min
using namespace std;

void findUnique(int arr[],int k){
   int a=0;
   for(int i=0; i<k; i++){
      a =a^arr[i];
   }
   cout<<a;
}

int main() {
    int arr[] = {3,4,0,0,4,8,8};
    int n = sizeof(arr) / sizeof(arr[0]);

    findUnique(arr,n);
    return 0;
}

/*Object slicing*/

#include <iostream>
using namespace std;

class A {
public:
    virtual void fun() {
        cout << "base";
    }
};

class B : public A {
public:
    void fun() override {
        cout << "derived";
    }

    void cal(A obj) {
        obj.fun();  // Call the function correctly
    }
};

int main() {
    A obj1;
    B obj2;

    obj2.cal(obj1);  // Will call base::fun (because of object slicing)

    return 0;
}

/*Linked list with inheritance correct*/
#include <iostream>
using namespace std;

// Base class for Node
class Node {
protected:
    int val;
    Node* next;

public:
    Node() : val{0}, next{nullptr} {}
    Node(int x) : val{x}, next{nullptr} {}

    int getval() const { return val; }
    Node* getnode() const { return next; }
    void setnode(Node* ptr) { next = ptr; }
};

// Derived class for list operations
class Linked : public Node {
public:
    void insertNode(Node*& Head, int val1) {
        Node* temp = new Node(val1);
        temp->setnode(Head);  // Set next to current Head
        Head = temp;          // Update Head
    }

    void print(Node* Head) {
        Node* temp = Head;
        while (temp != nullptr) {
            cout << temp->getval() << " ";
            temp = temp->getnode();
        }
        cout << endl;
    }
};

int main() {
    Node* Head = nullptr;   // Head defined in main()

    Linked list;
    list.insertNode(Head, 10);
    list.insertNode(Head, 20);
    list.insertNode(Head, 30);

    list.print(Head);  // Output: 30 20 10

    return 0;
}

/*constructor will call destructure for base class only*/

#include <iostream>
using namespace std;
class A{
   protected:
   int a;
   public:
        virtual void fun(){cout<<"base fun"<<endl;}
        A(){cout<<"base const"<<endl;}
        // ~A(){cout<<"base dest"<<endl;}
};

class B : public A{
          public:
          void fun() {cout<<"derive fun"<<endl;}
          B() {cout<<"derive const"<<endl;}
         //~B(){cout<<"derive dest"<<endl;}
};
        
int main(){
    
       A* a = new B();
       delete a;

   return 0;
}

/*shallow copy*/
#include <iostream>
using namespace std;
class A{
   protected:
   int *a;
   public:
   A(int x) : a{new int (x)} {}
   
   A(const A& obj){
      a = obj.a;
      cout<<"copy";
   }
   
   void fun(int y){
      *a = y;
   }
   void print(){
      cout<<*a;
   }
   
};
        
int main(){
    
       A c(10);
       c.print();
       A b(c);
       b.fun(20);
       c.print();
       b.print();

   return 0;
}

/*deep copy*/

#include <iostream>
using namespace std;
class A{
   protected:
   int *a;
   public:
   A(int x) : a{new int (x)} {}
   
   A(const A& obj){
      a = new int();
      *a = *(obj.a);
      cout<<"copy";
   }
   
   void fun(int y){
      *a = y;
   }
   void print(){
      cout<<*a;
   }
   
};
        
int main(){
    
       A c(10);
       c.print();
       A b(c);
       b.fun(20);
       c.print();
       b.print();

   return 0;
}

/*count of string*/
#include <iostream>
using namespace std;
 
        
int main(){
char str[]="ashwini kumar";

int count=0;

for(int i=0; i<str[i] !='\0'; i++){
   count++;
}
cout<<count;

   return 0;
}

/* print string*/
#include <iostream>
using namespace std;
 
        
int main(){
char str[]="ashwini              kumar";

int count=0;

for(int i=0; i<str[i] !='\0'; i++){
   cout<<str[i];
   count++;
}
cout<<count;

   return 0;
}

/*Change the bit */
#include <iostream>
using namespace std;

int main(){
   
int A[]= {1,1,1,1,1,1,1,1};
int B = sizeof(A)/sizeof(A[0]);
for(int i=0; i<B; i++){
   if(i<5){
     A[i] = ~ A[i] &1;
   }
}
for(int j=0; j<B; j++){
cout<<A[j];
}
return 0;
}

/*change the bit using XOR*/

#include <iostream>
using namespace std;

void bitChange(int arr[], int size){
   for(int i = 0; i < size; i++){
      if(i == 2){
         arr[i] = arr[i] ^ 1;  // Flip the bit at index 2
      }
   }
}

int main(){
   int arr[] = {1, 1, 1, 1};
   int size = sizeof(arr) / sizeof(arr[0]);

   bitChange(arr, size);

   for(int i = 0; i < size; i++){
      cout << arr[i];  // Output will be: 1111 -> 1101
   }

   return 0;
}

/*change the bit without "~"*/
#include <iostream>
using namespace std;

int main(){
   
int A[]= {1,1,1,1,1,1,1,1};
int B = sizeof(A)/sizeof(A[0]);
for(int i=0; i<B; i++){
   if(i<5){
     A[i] = 1- A[i];
   }
}
for(int j=0; j<B; j++){
cout<<A[j];
}
return 0;
}

/*Putting data in Stack */

#include <iostream>
#include <stack>
using namespace std;

int main()
{
   stack<int>s;
   for(int i=0; i<10; i++){
      s.push(i);
   }
   
   while(!s.empty()){
      cout<<s.top()<<endl;
      s.pop();
   }
   //cout<<s.top();
   

    return 0;
}

/*Change in stack element*/
#include <iostream>
#include <stack>
using namespace std;

int main() {
    stack<int> s;
    s.push(10);
    s.push(20);
    s.push(30); // Stack: top → 30, 20, 10

    if (s.size() >= 2) {
        int first = s.top(); s.pop();   // 30
        int second = s.top(); s.pop();  // 20

        s.push(first);  // 30 pushed second
        s.push(second); // 20 pushed on top
    }

    // Output after swap
    cout << "Top after swap: " << s.top() << endl;  // Should be 20

    return 0;
}

/*
-Push 0 to 9 onto stack s.
-Move the top 5 elements to s1, leaving the bottom 5 in s.
-Insert 98 in the middle of the stack.
-Push back the elements from s1 to s.
-This effectively inserts 98 in the middle of the original stack 
*/

#include <iostream>
#include <stack>
using namespace std;
int main()
{
   
   stack<int>s,s1;
   for(int i=0; i<10; i++){
      s.push(i);
   }
   
   while(s.size()!=5){
   s1.push(s.top()),s.pop();
   }
   s.push(98);
   while(s.size()!=11){
     s.push(s1.top()),s1.pop();
   }
   cout<<"Top element in stack s- "<<s.top()<<endl;
   
   while(!s.empty()){
      cout<<s.top();s.pop();
   }
    return 0;
}

/*Max Heap*/

#include <iostream>
using namespace std;

class MaxHeap {
    int* arr;
    int size;
    int totalSize;

public:
    MaxHeap(int x) {
        arr = new int[x];
        size = 0;
        totalSize = x;
    }

    void insertHeap(int z) {
        if (size == totalSize) {
            cout << "Heap is full" << endl;
            return;
        }

        arr[size] = z;
        int index = size;
        size++;

        while (index > 0 && arr[(index - 1) / 2] < arr[index]) {
            swap(arr[index], arr[(index - 1) / 2]);
            index = (index - 1) / 2;
        }
    }

    void print() {
        cout << "Heap elements: ";
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    ~MaxHeap() {
        delete[] arr;
    }
};

int main() {
    int y = 30;
    MaxHeap h1(10);

    for (int i = 0; i < 11; i++) {
        h1.insertHeap(y);
        y++;
    }

    h1.print();

    return 0;
}

/*Heap delete by my way*/

/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/
#include <iostream>
using namespace std;

class MaxHeap{
  int *arr;
  int size;
  int totalSize;
  
  public:
  
  MaxHeap(int x){
     arr=new int[x];
     size = 0;
     totalSize = x;
  }
  
  void insertHeap(int z){
     if(size==totalSize){
        cout<<"Heap is full";
        return;
     }
      
      arr[size]=z;
      int index = size;
      size++;
      
      while(index>0 && arr[(index-1)/2]<arr[index]){
         swap(arr[index], arr[(index-1)/2]);
         index = (index-1)/2;
         
      }
  }
  
  void print(){
     for(int i=0; i<totalSize; i++){
        cout<<arr[i]<<" ";
        
     }
     
  }
  
  void Heapify(int index){
     int large = index;
     int left = (2*index)+1;
     int right = (2*index)+2;
     
     if(left<size && arr[left]>arr[large]){
        large = left;
     }
     
     if(right<size && arr[right]>arr[large]){
        large = right;
     }
     
     if(large!=index){
        swap(arr[large], arr[index]);
        Heapify(large);
        
     }
  }
  
  void Delete(){
     if(size==0){
        cout<<"Heap has no element";
        return;
     }
     
     cout<<endl<<"Delete the root value - "<<arr[0];
     arr[0] = arr[size-1];
     size--;
     
     if(size==0){
        return;
     }
     
     Heapify(0);
     
 }
  
   
};

int main(){
   int y=30;
   MaxHeap h1(10);
   for(int i=0; i<11; i++){
   h1.insertHeap(y);
   y++;
   }
   h1.print();
   for(int j=0; j<11; j++){
   h1.Delete();
   
   }
   
   return 0;
}

/*Heape delete my Chatgpt*/

#include <iostream>
using namespace std;

class MaxHeap {
    int* arr;
    int size;
    int totalSize;

public:
    MaxHeap(int x) {
        arr = new int[x];
        size = 0;
        totalSize = x;
    }

    void insertHeap(int z) {
        if (size == totalSize) {
            cout << "Heap is full" << endl;
            return;
        }

        arr[size] = z;
        int index = size;
        size++;

        while (index > 0 && arr[(index - 1) / 2] < arr[index]) {
            swap(arr[index], arr[(index - 1) / 2]);
            index = (index - 1) / 2;
        }
    }

    void print() {
        cout << "\nCurrent Heap: ";
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    void Heapify(int index) {
        int large = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && arr[left] > arr[large]) {
            large = left;
        }

        if (right < size && arr[right] > arr[large]) {
            large = right;
        }

        if (large != index) {
            swap(arr[large], arr[index]);
            Heapify(large);
        }
    }

    void Delete() {
        if (size == 0) {
            cout << "\nHeap has no element" << endl;
            return;
        }

        cout << "\nDeleting root: " << arr[0];
        arr[0] = arr[size - 1];
        size--;

        if (size > 0) {
            Heapify(0);
        }

        print(); // show heap after each delete
    }

    ~MaxHeap() {
        delete[] arr;
    }
};

int main() {
    int y = 30;
    MaxHeap h1(10);

    for (int i = 0; i < 11; i++) {  // Will insert 10, then print "Heap is full"
        h1.insertHeap(y++);
    }

    h1.print();

    for (int j = 0; j < 11; j++) {  // Will delete all and then say "Heap has no element"
        h1.Delete();
    }

    return 0;
}

/*heapify of an array*/
#include <iostream>
using namespace std;

void buildMaxHeap(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int child = i;
        while (child > 0 && arr[(child - 1) / 2] < arr[child]) {
            swap(arr[child], arr[(child - 1) / 2]);
            child = (child - 1) / 2;
        }
    }
}

int main() {
    int arr[] = {14, 15, 12, 22, 17, 20, 18, 24, 23, 30, 19};
    int size = sizeof(arr) / sizeof(arr[0]);

    buildMaxHeap(arr, size);

    cout << "Heapified array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}

/*we have an array- 1st convert this in max heap
and 2nd arrange this in ascending order*/

using namespace std;

void Heapify(int arr[], int index, int n){
int large = index;
int left = (2*index+1);
int right = (2*index+2);

if(left<n && arr[left]>arr[large]){
large = left;
}

if(right<n && arr[right]>arr[large]){
large = right;
}

if(large!=index){
swap(arr[index], arr[large]);
Heapify(arr, large, n);
}
}

void print(int arr[], int n){
for(int i=0; i<n; i++){
cout<<arr[i]<<" ";
}
cout<<endl;
}



void maxHeap(int arr[], int n){
for(int i=n/2-1; i>=0; i--){
Heapify(arr, i, n);
}
}

void Heapsort(int arr[], int n){
   for(int i=n-1; i>0; i--){
      swap(arr[0], arr[i]);
      Heapify(arr, 0, i);
    
   }
   
   
}

int main(){
int arr[]={14,15,12,22,17,20,18,24,23,30,19};
int size = sizeof(arr)/sizeof(arr[0]);
maxHeap(arr,size);
print(arr,size);
Heapsort(arr, size);
print(arr,size);

return 0;
}

/*Bit field*/

#include <iostream>
using namespace std;
#pragma pack(1)


   
   struct A{
     unsigned int a :4;
     unsigned int b :5;
     //unsigned c;
      
   };

int main(){
  cout<<sizeof(A);

   return 0;
}

/*bit field related concept*/
#include <iostream>
using namespace std;
//#pragma pack(1)

   struct A{
     unsigned int a :4;
     unsigned int b :5;
     //unsigned c;
   };

int main(){
A obj;
cout<<(obj.a=17);

   return 0;
}

/*Height of Heap array*/
#include <iostream>
using namespace std;

int heightOfHeap(int arr[], int n){
   
   if(n==1)
   return 1;
   
   int Height = 0;
   
   while(n>1){
      Height++;
      n/=2;
   }
   return Height;
}


int main(){
   int arr[]={1};
   int size = sizeof(arr)/sizeof(arr[0]);
   int Height = heightOfHeap(arr,size);
   cout<<"Height of array is - "<<Height;
   return 0;
} 

/*kth smallest element  in an array*/

#include <iostream>
#include <set>
using namespace std;

void fun(int arr[], int n, int k){
    set<int> s1(arr, arr + n);  // Sorted, unique elements

    // Check if k is valid
    if (k <= 0 || k > s1.size()) {
        cout << "Invalid k";
        return;
    }

    // Iterate to kth element
    int count = 1;
    for (int val : s1) {
        if (count == k) {
            cout << k << "th smallest element is: " << val << endl;
            return;
        }
        count++;
    }
}

int main() {
    int arr[] = {14, 15, 12, 22, 17, 20, 18, 24, 23, 30, 19, 1, 2, 3, 4, 3};
    int size = sizeof(arr) / sizeof(arr[0]);
    int k = 5;  // Example: find 5th smallest

    fun(arr, size, k);

    return 0;
}

/*kth highest element is
*/

#include <iostream>
#include <set>
using namespace std;

void fun(int arr[], int n, int k){
    set<int> s1(arr, arr + n);  // Sorted, unique elements
    int size = s1.size();

    // Check if k is valid
    if (k <= 0 || k > size) {
        cout << "Invalid k";
        return;
    }

    int target = size - k + 1;  // Convert to kth smallest position
    int count = 1;

    for (int val : s1) {
        if (count == target) {
            cout << k << "th highest element is: " << val << endl;
            return;
        }
        count++;
    }
}

int main() {
    int arr[] = {14, 15, 12, 22, 17, 20, 18, 24, 23, 30, 19, 1, 2, 3, 4, 3};
    int size = sizeof(arr) / sizeof(arr[0]);
    int k = 7;  // Find 7th highest

    fun(arr, size, k);

    return 0;
}

/*find kth smallest element in an array using priority_queue
*/

#include <iostream>
#include <queue>
using namespace std;

int findValue(int arr[], int size, int n){
priority_queue<int>p;

for(int i=0; i<n; i++){
p.push(arr[i]);
}

for(int j=n; j<size; j++){
if(p.top()>arr[j]){
p.pop();
p.push(arr[j]);
}
}
return p.top();

}

int main(){
int arr[]={14,15,12,22,17,20,18,24,23,30,19};
int size  = sizeof(arr)/sizeof(arr[0]);
int kth = 7;
int kth_element = findValue(arr,size,kth);
cout<<kth_element;
 

return 0;
}

/*Final Code 5th Largest Element in a Stream
*/
#include <iostream>
#include <queue>
using namespace std;

void findKthLargestInStream(int arr[], int size, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int i = 0; i < size; i++) {
        minHeap.push(arr[i]);

        // Keep only k elements in the heap
        if (minHeap.size() > k) {
            minHeap.pop();
        }

        // Only show result once we have at least k elements
        if (minHeap.size() == k) {
            cout << "After inserting " << arr[i] << ", " << k << "th largest is: " << minHeap.top() << endl;
        } else {
            cout << "After inserting " << arr[i] << ", not enough elements yet." << endl;
        }
    }
}

int main() {
    int arr[] = {14, 15, 12, 22, 17, 20, 18, 24, 23, 30, 19};
    int size = sizeof(arr) / sizeof(arr[0]);
    int k = 5;

    findKthLargestInStream(arr, size, k);

    return 0;
}

/* Adding two array*/

#include <iostream>
using namespace std;
void add(int a[],int b[],int size1, int size2){
int size = size1+size2;
int arr[size];

for(int i=0; i<size; i++){
if(i<size1){
arr[i] = a[i];
}else{
arr[i]= b[i-size1];
}
}

for(int j : arr){
   cout<<j<<", ";
}
}

int main(){

int a[]={10,5,6,2,70,5,3};
int b[]={12,7,9};
int size1 = sizeof(a)/sizeof(a[0]);
int size2 = sizeof(b)/sizeof(b[0]);

add(a,b,size1,size2);

return 0;
}

/* Adding two array with 2 for*/
#include <iostream>
using namespace std;

int main() {
    int a[] = {10, 5, 6, 2};
    int b[] = {12, 7, 9};

    int sizeA = sizeof(a) / sizeof(a[0]);
    int sizeB = sizeof(b) / sizeof(b[0]);

    int merged[sizeA + sizeB];  // New array to hold both

    // Copy elements of a[]
    for (int i = 0; i < sizeA; i++) {
        merged[i] = a[i];
    }

    // Copy elements of b[]
    for (int i = 0; i < sizeB; i++) {
        merged[sizeA + i] = b[i];
    }

    // Print merged array
    cout << "Merged array: ";
    for (int i = 0; i < sizeA + sizeB; i++) {
        cout << merged[i] << " ";
    }

    return 0;
}

/*Mearge the two array and create a final max Heap 
    int a[] = {10, 5, 6, 2};
    int b[] = {12, 7, 9};
*/

#include <iostream>
using namespace std;

void Heapify(int arr[], int index, int n){
   int large = index;
   int left = (2*index+1);
   int right = (2*index+2);
   
if(left<n && arr[left]>arr[large]){
   large = left;
}

if(right<n && arr[right]>arr[large]){
   large = right;
}

if(large!=index){
   swap(arr[index], arr[large]);
   Heapify(arr,large,n);
}
  
}
void maxheap(int arr[], int size){
   for(int i=size/2-1; i>=0; i--){
      Heapify(arr,i,size);
      
   }
   cout<<"sorted array in ascending order - ";
   for(int j=0; j<size; j++){
      cout<<arr[j]<<", ";
   }
   
}

int main() {
    int a[] = {10, 5, 6, 2};
    int b[] = {12, 7, 9};

    int sizeA = sizeof(a) / sizeof(a[0]);
    int sizeB = sizeof(b) / sizeof(b[0]);

    int merged[sizeA + sizeB];  // New array to hold both

    // Copy elements of a[]
    for (int i = 0; i < sizeA; i++) {
        merged[i] = a[i];
    }

    // Copy elements of b[]
    for (int i = 0; i < sizeB; i++) {
        merged[sizeA + i] = b[i];
    }

    // Print merged array
    cout << "Merged array: ";
    for (int i = 0; i < sizeA + sizeB; i++) {
        cout << merged[i] << " ";
    }
    
    cout<<endl;
    int size = (sizeA + sizeB);
    
    maxheap(merged,size);
    return 0;
}

/*Find the kth smallest element in a stream_array*/

#include <iostream>
#include <queue>
using namespace std;

void kthSmallestInStream(int arr[], int n, int k) {
    priority_queue<int> maxHeap; // Max heap to keep track of k smallest elements

    for (int i = 0; i < n; i++) {
        maxHeap.push(arr[i]);

        // If heap size exceeds k, remove the largest to maintain k smallest elements
        if (maxHeap.size() > k) {
            maxHeap.pop();
        }

        // Print kth smallest so far if available
        if (maxHeap.size() == k) {
            cout << "After inserting " << arr[i] << ", " << k << "th smallest: " << maxHeap.top() << endl;
        } else {
            cout << "After inserting " << arr[i] << ", not enough elements for " << k << "th smallest.\n";
        }
    }
}

int main() {
    int stream[] = {1, 3, 6, 5, 9, 8};
    int k = 3; // You can change k to any value
    int size = sizeof(stream) / sizeof(stream[0]);

    kthSmallestInStream(stream, size, k);

    return 0;
}

/*Find the another way for kth smallest element in a stream_array*/
#include <iostream>
#include <queue>
using namespace std;

void kthSmallestInStream(int arr[], int n, int k) {
    priority_queue<int> maxHeap;

    for (int i = 0; i < n; i++) {
        if (maxHeap.size() < k) {
            maxHeap.push(arr[i]);
        } else if (arr[i] < maxHeap.top()) {
            maxHeap.pop();
            maxHeap.push(arr[i]);
        }

        // Print kth smallest so far if k elements are available
        if (maxHeap.size() == k) {
            cout << "After inserting " << arr[i] << ", " << k << "th smallest: " << maxHeap.top() << endl;
        } else {
            cout << "After inserting " << arr[i] << ", not enough elements for " << k << "th smallest.\n";
        }
    }
}

int main() {
    int stream[] = {1, 3, 6, 5, 9, 8};
    int k = 3; // Change k as needed
    int size = sizeof(stream) / sizeof(stream[0]);

    kthSmallestInStream(stream, size, k);

    return 0;
}

/*Overloading the -> Operator and pointer*/
#include <iostream>
using namespace std;

class Data {
public:
    void display() { cout << "Hello from Data!" << endl; }
};

class Wrapper {
    Data* ptr;
public:
    Wrapper(Data* p) : ptr(p) {}
    
    // Overload operator->
    Data* operator->() {
        return ptr;
    }

    // Overload operator*
    Data& operator*() {
        return *ptr;
    }

    ~Wrapper() {
        delete ptr;
    }
};

int main() {
    Wrapper obj(new Data());
    obj->display();    // Uses overloaded operator->()
    (*obj).display();  // Uses overloaded operator*()
    return 0;
}