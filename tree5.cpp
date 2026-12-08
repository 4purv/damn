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

Node* findMinimum(Node* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

Node* deleteFromBST(Node* root, int value, bool& deleted) {
    if (root == nullptr) {
        return nullptr;
    }

    if (value < root->data) {
        root->left = deleteFromBST(root->left, value, deleted);
    } else if (value > root->data) {
        root->right = deleteFromBST(root->right, value, deleted);
    } else {
        deleted = true;

        // Leaf node or a node with only a right child.
        if (root->left == nullptr) {
            Node* child = root->right;
            delete root;
            return child;
        }

        // Node with only a left child.
        if (root->right == nullptr) {
            Node* child = root->left;
            delete root;
            return child;
        }

        // Node with two children.
        Node* successor = findMinimum(root->right);
        root->data = successor->data;
        root->right = deleteFromBST(root->right, root->data, deleted);
    }

    return root;
}

void inorder(const Node* root) {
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

    int choice;
    while (true) {
        cout << "\n1. Delete a value\n"
             << "2. Display BST in inorder\n"
             << "3. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 3) {
            break;
        }

        if (choice == 1) {
            int value;
            cout << "Enter value to delete: ";
            if (!(cin >> value)) {
                break;
            }

            bool deleted = false;
            root = deleteFromBST(root, value, deleted);
            cout << (deleted ? "Value deleted.\n" : "Value not found.\n");
        } else if (choice == 2) {
            if (root == nullptr) {
                cout << "Tree is empty.\n";
            } else {
                cout << "Inorder: ";
                inorder(root);
                cout << '\n';
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }

    deleteTree(root);
    return 0;
}