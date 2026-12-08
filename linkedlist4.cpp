#include <iostream>
using namespace std;

struct Node {
    long long coefficient;
    int power;
    Node* next;
};

void insertTerm(Node*& head, long long coefficient, int power) {
    if (coefficient == 0) {
        return;
    }

    if (head == nullptr || power > head->power) {
        head = new Node{coefficient, power, head};
    } else if (power == head->power) {
        head->coefficient += coefficient;

        if (head->coefficient == 0) {
            Node* old = head;
            head = head->next;
            delete old;
        }
    } else {
        insertTerm(head->next, coefficient, power);
    }
}

bool readPolynomial(Node*& head) {
    int terms;
    cout << "Enter number of terms: ";
    if (!(cin >> terms) || terms < 0) {
        return false;
    }

    cout << "Enter each term as coefficient and power:\n";
    for (int i = 0; i < terms; i++) {
        int coefficient, power;
        if (!(cin >> coefficient >> power) || power < 0) {
            return false;
        }
        insertTerm(head, coefficient, power);
    }
    return true;
}

Node* addPolynomials(const Node* a, const Node* b) {
    Node dummy{0, 0, nullptr};
    Node* tail = &dummy;

    while (a != nullptr || b != nullptr) {
        long long coefficient;
        int power;

        if (b == nullptr || (a != nullptr && a->power > b->power)) {
            coefficient = a->coefficient;
            power = a->power;
            a = a->next;
        } else if (a == nullptr || b->power > a->power) {
            coefficient = b->coefficient;
            power = b->power;
            b = b->next;
        } else {
            coefficient = a->coefficient + b->coefficient;
            power = a->power;
            a = a->next;
            b = b->next;
        }

        if (coefficient != 0) {
            tail->next = new Node{coefficient, power, nullptr};
            tail = tail->next;
        }
    }

    return dummy.next;
}

void display(const Node* head) {
    if (head == nullptr) {
        cout << "0\n";
        return;
    }

    for (const Node* term = head; term != nullptr; term = term->next) {
        long long coefficient = term->coefficient;

        if (coefficient < 0) {
            cout << (term == head ? "-" : " - ");
            coefficient = -coefficient;
        } else if (term != head) {
            cout << " + ";
        }

        if (coefficient != 1 || term->power == 0) {
            cout << coefficient;
        }
        if (term->power > 0) {
            cout << "x";
        }
        if (term->power > 1) {
            cout << "^" << term->power;
        }
    }

    cout << '\n';
}

void deleteList(Node* head) {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    Node* first = nullptr;
    Node* second = nullptr;

    cout << "First polynomial\n";
    bool valid = readPolynomial(first);

    if (valid) {
        cout << "\nSecond polynomial\n";
        valid = readPolynomial(second);
    }

    if (valid) {
        Node* sum = addPolynomials(first, second);

        cout << "\nFirst polynomial: ";
        display(first);
        cout << "Second polynomial: ";
        display(second);
        cout << "Sum: ";
        display(sum);

        deleteList(sum);
    } else {
        cout << "Invalid input. Enter integer coefficients and nonnegative powers.\n";
    }

    deleteList(first);
    deleteList(second);
    return valid ? 0 : 1;
}