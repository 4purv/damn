#include <iostream>
#include <queue>
#include <stack>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

bool createTree(Node*& root) {
    int value;
    cout << "Enter root value (-1 for empty tree): ";
    if (!(cin >> value)) {
        return false;
    }
    if (value == -1) {
        return true;
    }

    root = new Node(value);
    queue<Node*> pending;
    pending.push(root);

    while (!pending.empty()) {
        Node* current = pending.front();
        pending.pop();

        int leftValue, rightValue;
        cout << "Enter left and right children of " << current->data
             << " (-1 for no child): ";

        if (!(cin >> leftValue >> rightValue)) {
            return false;
        }

        if (leftValue != -1) {
            current->left = new Node(leftValue);
            pending.push(current->left);
        }

        if (rightValue != -1) {
            current->right = new Node(rightValue);
            pending.push(current->right);
        }
    }

    return true;
}

void inorder(Node* root) {
    stack<Node*> pending;
    Node* current = root;

    while (current != nullptr || !pending.empty()) {
        while (current != nullptr) {
            pending.push(current);
            current = current->left;
        }

        current = pending.top();
        pending.pop();
        cout << current->data << " ";

        current = current->right;
    }

    cout << '\n';
}

void preorder(Node* root) {
    if (root == nullptr) {
        cout << '\n';
        return;
    }

    stack<Node*> pending;
    pending.push(root);

    while (!pending.empty()) {
        Node* current = pending.top();
        pending.pop();
        cout << current->data << " ";

        // Push right first so the left child is visited first.
        if (current->right != nullptr) {
            pending.push(current->right);
        }
        if (current->left != nullptr) {
            pending.push(current->left);
        }
    }

    cout << '\n';
}

int countLeaves(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    int leaves = 0;
    queue<Node*> pending;
    pending.push(root);

    while (!pending.empty()) {
        Node* current = pending.front();
        pending.pop();

        if (current->left == nullptr && current->right == nullptr) {
            leaves++;
        }

        if (current->left != nullptr) {
            pending.push(current->left);
        }
        if (current->right != nullptr) {
            pending.push(current->right);
        }
    }

    return leaves;
}

void mirror(Node* root) {
    if (root == nullptr) {
        return;
    }

    queue<Node*> pending;
    pending.push(root);

    while (!pending.empty()) {
        Node* current = pending.front();
        pending.pop();

        Node* temp = current->left;
        current->left = current->right;
        current->right = temp;

        if (current->left != nullptr) {
            pending.push(current->left);
        }
        if (current->right != nullptr) {
            pending.push(current->right);
        }
    }
}

void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    stack<Node*> pending;
    pending.push(root);

    while (!pending.empty()) {
        Node* current = pending.top();
        pending.pop();

        if (current->left != nullptr) {
            pending.push(current->left);
        }
        if (current->right != nullptr) {
            pending.push(current->right);
        }

        delete current;
    }
}

int main() {
    Node* root = nullptr;

    if (!createTree(root)) {
        cout << "Invalid input.\n";
        deleteTree(root);
        return 1;
    }

    if (root == nullptr) {
        cout << "Tree is empty.\nNumber of leaf nodes: 0\n";
        return 0;
    }

    cout << "Inorder: ";
    inorder(root);

    cout << "Preorder: ";
    preorder(root);

    cout << "Number of leaf nodes: " << countLeaves(root) << '\n';

    mirror(root);
    cout << "Inorder after mirroring: ";
    inorder(root);
    cout << "Preorder after mirroring: ";
    preorder(root);

    deleteTree(root);
    return 0;
}   