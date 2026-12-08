#include <iostream>
using namespace std;

struct Node {
    int roll;
    Node* next;
};

bool contains(const Node* head, int roll) {
    while (head != nullptr) {
        if (head->roll == roll) {
            return true;
        }
        head = head->next;
    }
    return false;
}

bool readSet(Node*& head, int n) {
    int count;
    cout << "Enter number of students in this set: ";
    if (!(cin >> count) || count < 0 || count > n) {
        return false;
    }

    cout << "Enter their roll numbers: ";
    Node* tail = nullptr;

    for (int i = 0; i < count; i++) {
        int roll;
        if (!(cin >> roll) || roll < 1 || roll > n) {
            return false;
        }

        if (contains(head, roll)) {
            continue;
        }

        Node* newNode = new Node{roll, nullptr};
        if (head == nullptr) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
    }

    return true;
}

void displayResults(const Node* cricket, const Node* football, int n) {
    int both = 0;
    int exactlyOne = 0;

    cout << "\nStudents who like both Cricket and Football: ";
    for (const Node* p = cricket; p != nullptr; p = p->next) {
        if (contains(football, p->roll)) {
            cout << p->roll << " ";
            both++;
        }
    }
    if (both == 0) {
        cout << "None";
    }

    cout << "\nStudents who like exactly one sport: ";
    for (const Node* p = cricket; p != nullptr; p = p->next) {
        if (!contains(football, p->roll)) {
            cout << p->roll << " ";
            exactlyOne++;
        }
    }

    for (const Node* p = football; p != nullptr; p = p->next) {
        if (!contains(cricket, p->roll)) {
            cout << p->roll << " ";
            exactlyOne++;
        }
    }
    if (exactlyOne == 0) {
        cout << "None";
    }

    cout << "\nNumber of students who like neither sport: "
         << n - both - exactlyOne << '\n';
}

void deleteList(Node* head) {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    int n;
    cout << "Enter the total number of students: ";
    if (!(cin >> n) || n < 1) {
        cout << "Invalid class size.\n";
        return 1;
    }

    Node* cricket = nullptr;
    Node* football = nullptr;

    cout << "\nSet A - Cricket\n";
    bool valid = readSet(cricket, n);

    if (valid) {
        cout << "\nSet B - Football\n";
        valid = readSet(football, n);
    }

    if (valid) {
        displayResults(cricket, football, n);
    } else {
        cout << "Invalid set size or roll number.\n";
    }

    deleteList(cricket);
    deleteList(football);
    return valid ? 0 : 1;
}