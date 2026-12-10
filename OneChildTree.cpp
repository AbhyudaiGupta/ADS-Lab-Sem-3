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

    int oneNode(Node* ptr) {
        if (ptr == nullptr)
            return 0;

        int count = 0;

        if ((ptr->left == nullptr &&
             ptr->right != nullptr) ||
            (ptr->left != nullptr &&
             ptr->right == nullptr))
        {
            count = 1;
        }

        return count + oneNode(ptr->left)
                     + oneNode(ptr->right);
    }
};

int main() {
    Tree tree;

    cout << "One child nodes: "
         << tree.oneNode(tree.Root);

    return 0;
}