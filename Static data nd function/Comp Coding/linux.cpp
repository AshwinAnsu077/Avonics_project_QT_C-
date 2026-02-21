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