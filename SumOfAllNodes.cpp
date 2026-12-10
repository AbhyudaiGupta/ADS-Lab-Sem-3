#include <iostream>
using namespace std;

class Tree {
    struct Node {
        int data;
        Node *left, *right;

        Node(int data) {
            this->data = data;
            left = right = nullptr;
        }
    };

public:
    Node* Root;

    Tree() {
        Root = new Node(10);
        Root->left = new Node(20);
        Root->right = new Node(30);

        Root->left->left = new Node(40);
        Root->left->right = new Node(50);
        Root->right->left = new Node(60);
    }

    int sum(Node* ptr) {
        if (ptr == nullptr)
            return 0;

        return ptr->data + sum(ptr->left)
                         + sum(ptr->right);
    }
};

int main() {
    Tree tree;

    cout << "Sum of all nodes: "
         << tree.sum(tree.Root);

    return 0;
}