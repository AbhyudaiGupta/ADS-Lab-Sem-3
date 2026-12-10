#include <iostream>
#include <queue>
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

    bool isComplete(Node* ptr) {
        queue<Node*> q;
        q.push(ptr);

        bool flag = false;

        while (!q.empty()) {
            Node* temp = q.front();
            q.pop();

            if (temp == nullptr) {
                flag = true;
            }
            else {
                if (flag == true)
                    return false;

                q.push(temp->left);
                q.push(temp->right);
            }
        }

        return true;
    }
};

int main() {
    Tree tree;

    if (tree.isComplete(tree.Root))
        cout << "Complete Binary Tree";
    else
        cout << "Not a Complete Binary Tree";

    return 0;
}