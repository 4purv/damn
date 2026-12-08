#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

Node* insertIntoBST(Node* root, int value) {
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = insertIntoBST(root->left, value);
    } else {
        root->right = insertIntoBST(root->right, value);
    }

    return root;
}

const Node* findMinimum(const Node* root) {
    if (root == nullptr) {
        return nullptr;
    }

    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

const Node* findMaximum(const Node* root) {
    if (root == nullptr) {
        return nullptr;
    }

    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}

void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int n;

    cout << "Enter the number of values: ";
    if (!(cin >> n) || n < 0) {
        cout << "Enter a nonnegative number.\n";
        return 1;
    }

    cout << "Enter the values: ";
    for (int i = 0; i < n; i++) {
        int value;
        if (!(cin >> value)) {
            cout << "Invalid value.\n";
            deleteTree(root);
            return 1;
        }

        root = insertIntoBST(root, value);
    }

    if (root == nullptr) {
        cout << "The BST is empty.\n";
    } else {
        cout << "Minimum value: " << findMinimum(root)->data << '\n';
        cout << "Maximum value: " << findMaximum(root)->data << '\n';
    }

    deleteTree(root);
    return 0;
}