#include <iostream>
#include <algorithm>
using namespace std;

class AVL {
    struct Node {
        int data, height;
        Node *left, *right;

        Node(int data) {
            this->data = data;
            height = 1;
            left = right = nullptr;
        }
    };

public:
    Node* Root;

    AVL() {
        Root = nullptr;
    }

    int height(Node* ptr) {
        if (ptr == nullptr)
            return 0;

        return ptr->height;
    }

    int balance(Node* ptr) {
        if (ptr == nullptr)
            return 0;

        return height(ptr->left)
             - height(ptr->right);
    }

    // Right Rotation
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* t = x->right;

        x->right = y;
        y->left = t;

        y->height = 1 + max(height(y->left),
                            height(y->right));

        x->height = 1 + max(height(x->left),
                            height(x->right));

        return x;
    }

    // Left Rotation
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* t = y->left;

        y->left = x;
        x->right = t;

        x->height = 1 + max(height(x->left),
                            height(x->right));

        y->height = 1 + max(height(y->left),
                            height(y->right));

        return y;
    }

    // AVL Insertion
    Node* insert(Node* ptr, int data) {
        if (ptr == nullptr)
            return new Node(data);

        if (data < ptr->data)
            ptr->left = insert(ptr->left, data);

        else if (data > ptr->data)
            ptr->right = insert(ptr->right, data);

        else
            return ptr;

        ptr->height = 1 + max(height(ptr->left),
                              height(ptr->right));

        int bf = balance(ptr);

        // LL Case
        if (bf > 1 && data < ptr->left->data)
            return rightRotate(ptr);

        // RR Case
        if (bf < -1 && data > ptr->right->data)
            return leftRotate(ptr);

        // LR Case
        if (bf > 1 && data > ptr->left->data) {
            ptr->left = leftRotate(ptr->left);
            return rightRotate(ptr);
        }

        // RL Case
        if (bf < -1 && data < ptr->right->data) {
            ptr->right = rightRotate(ptr->right);
            return leftRotate(ptr);
        }

        return ptr;
    }

    // Preorder Traversal
    void preorder(Node* ptr) {
        if (ptr == nullptr)
            return;

        cout << ptr->data << " ";

        preorder(ptr->left);
        preorder(ptr->right);
    }

    // Inorder Traversal
    void inorder(Node* ptr) {
        if (ptr == nullptr)
            return;

        inorder(ptr->left);
        cout << ptr->data << " ";
        inorder(ptr->right);
    }
};

int main() {
    AVL tree;

    tree.Root = tree.insert(tree.Root, 10);
    tree.Root = tree.insert(tree.Root, 20);
    tree.Root = tree.insert(tree.Root, 30);
    tree.Root = tree.insert(tree.Root, 40);
    tree.Root = tree.insert(tree.Root, 50);
    tree.Root = tree.insert(tree.Root, 25);

    cout << "Preorder: ";
    tree.preorder(tree.Root);

    cout << endl;

    cout << "Inorder: ";
    tree.inorder(tree.Root);

    return 0;
}