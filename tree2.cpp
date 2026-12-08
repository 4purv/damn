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

int countNodes(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + countNodes(root->left) + countNodes(root->right);
}

int height(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void mirror(Node* root) {
    if (root == nullptr) {
        return;
    }

    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirror(root->left);
    mirror(root->right);
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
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

    cout << "Enter number of values: ";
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

    cout << "Total nodes: " << countNodes(root) << '\n';
    cout << "Height: " << height(root) << '\n';

    cout << "Inorder before mirroring: ";
    inorder(root);

    mirror(root);

    cout << "\nInorder after mirroring: ";
    inorder(root);
    cout << '\n';

    deleteTree(root);
    return 0;
}