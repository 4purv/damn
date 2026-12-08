#include <iostream>
#include <queue>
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

void displayLevelwise(Node* root) {
    if (root == nullptr) {
        cout << "Tree is empty.\n";
        return;
    }

    queue<Node*> q;
    q.push(root);
    int level = 0;

    while (!q.empty()) {
        auto nodesAtLevel = q.size();
        cout << "Level " << level << ": ";

        while (nodesAtLevel > 0) {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != nullptr) {
                q.push(current->left);
            }
            if (current->right != nullptr) {
                q.push(current->right);
            }

            nodesAtLevel--;
        }

        cout << '\n';
        level++;
    }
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
    int choice;

    while (true) {
        cout << "\n1. Create BST\n"
             << "2. Insert a value\n"
             << "3. Display levelwise\n"
             << "4. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 4) {
            break;
        }

        if (choice == 1) {
            int n;
            cout << "Enter number of values: ";
            if (!(cin >> n)) {
                break;
            }
            if (n < 0) {
                cout << "Enter a nonnegative number.\n";
                continue;
            }

            deleteTree(root);
            root = nullptr;

            cout << "Enter " << n << " values: ";
            for (int i = 0; i < n; i++) {
                int value;
                if (!(cin >> value)) {
                    break;
                }
                root = insertIntoBST(root, value);
            }

            if (!cin) {
                break;
            }
        } else if (choice == 2) {
            int value;
            cout << "Enter value to insert: ";
            if (!(cin >> value)) {
                break;
            }
            root = insertIntoBST(root, value);
        } else if (choice == 3) {
            displayLevelwise(root);
        } else {
            cout << "Invalid choice.\n";
        }
    }

    deleteTree(root);
    return 0;
}