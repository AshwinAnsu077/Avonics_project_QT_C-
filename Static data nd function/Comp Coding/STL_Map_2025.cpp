/*Using Initializer List (C++11 and above)*/
#include <iostream>
#include <map>
using namespace std;

int main() {
    std::map<std::string, int> m = {
        {"apple", 3},
        {"banana", 5},
        {"orange", 2}
    };

    for (const auto& pair : m)
        std::cout << pair.first << ": " << pair.second << '\n';
}

/*Using Insert Method*/
#include <iostream>
#include <map>

int main() {
    std::map<int, std::string> m;
    m.insert(std::make_pair(1, "one"));
    m.insert({2, "two"});
    m.insert(std::pair<int, std::string>(3, "three"));

    for (const auto& [key, value] : m)
        std::cout << key << ": " << value << '\n';
}

/*Using Subscript Operator*/
#include <iostream>
#include <map>

int main() {
    std::map<char, int> m;
    m['a'] = 10;
    m['b'] = 20;
    m['c'] = 30;

    for (const auto& [key, value] : m)
        std::cout << key << ": " << value << '\n';
}

/* Using a Vector of Pairs and Constructor*/
#include <iostream>
#include <map>
#include <vector>

int main() {
    std::vector<std::pair<std::string, int>> vec = {
        {"x", 100}, {"y", 200}, {"z", 300}
    };

    std::map<std::string, int> m(vec.begin(), vec.end());

    for (const auto& [key, value] : m)
        std::cout << key << ": " << value << '\n';
}

/*Using Range Constructor with Array of Pairs*/

#include <iostream>
#include <map>

int main() {
    std::pair<int, std::string> arr[] = {
        {1, "A"}, {2, "B"}, {3, "C"}
    };

    std::map<int, std::string> m(arr, arr + 3);

    for (const auto& [key, value] : m)
        std::cout << key << ": " << value << '\n';
}

/*Find the maximum frequency element*/
#include <iostream>
#include <unordered_map>
#include <vector>

int findMostFrequentElement(const std::vector<int>& nums) {
    std::unordered_map<int, int> freqMap;
    int maxFreq = 0;
    int mostFrequent = 0;   //nums[0];

    for (int num : nums) {
        freqMap[num]++;
        if (freqMap[num] > maxFreq) {
            maxFreq = freqMap[num];
            mostFrequent = num;
        }
    }

    return mostFrequent;
}

int main() {
    std::vector<int> data = {1, 3, 2, 1, 4, 1,1,1,1,1,1,1,1, 3, 3, 3};
    std::cout << "Most frequent element: " << findMostFrequentElement(data) << '\n';
}

/*linked list*/
#include <iostream>
using namespace std;

class Node {
    int val;
    Node* next;

public:
    Node() : val{0}, next{nullptr} {}
    Node(int num) : val{num}, next{nullptr} {}

    // Static function to insert node at the beginning
    static void insertNode(Node*& Head, int val) {
        Node* temp = new Node(val);
        temp->next = Head;
        Head = temp;
    }

    // Static function to print the list
    static void print(Node* Head) {
        Node* temp = Head;
        while (temp != nullptr) {
            cout << temp->val << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    Node* Head = nullptr;  // start with an empty list
    int arr[] = {5, 7, 3, 8, 5, 2, 6, 9};
    int size = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < size; i++) {
        Node::insertNode(Head, arr[i]);
    }

    Node::print(Head);

    return 0;
}


/*--------------------------------Oct_2025---------------------------------------------------------*/

#include <iostream>
#include<utility>
int main()
{
   std::pair<int,std::pair<std::string,std::string>>p;
   p.first= 1, p.second.first = "DEL", p.second.second = "good";
   std::cout<<p->first<<" ,"<<p.second.first<<" ,"<<p.second.second;
    return 0;
}

/*---*/
#include <iostream>
#include<list>

int main()
{
   std::list<int>l;
   
   for(int i=0; i<10; i++){
      l.push_back(i);
   }
   
for(auto it=l.rbegin(); it!=l.rend(); it++)
{
   std::cout<<(*it);
   
}
    return 0;
}

/*---*/
