#include <iostream>
using namespace std;

const int CAPACITY = 100;
int heap[CAPACITY];
int n = 0;

void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void insert(int value) {
    if (n == CAPACITY) {
        cout << "Heap is full.\n";
        return;
    }

    int i = n;
    heap[i] = value;
    n++;

    // Move the new element up while it is smaller than its parent.
    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap[parent] <= heap[i]) {
            break;
        }

        swapValues(heap[parent], heap[i]);
        i = parent;
    }

    cout << "Element inserted.\n";
}

void deleteRoot() {
    if (n == 0) {
        cout << "Heap is empty.\n";
        return;
    }

    cout << "Deleted root: " << heap[0] << '\n';
    heap[0] = heap[n - 1];
    n--;

    // Move the replacement down by swapping with the smaller child.
    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < n && heap[left] < heap[smallest]) {
            smallest = left;
        }
        if (right < n && heap[right] < heap[smallest]) {
            smallest = right;
        }

        if (smallest == i) {
            break;
        }

        swapValues(heap[i], heap[smallest]);
        i = smallest;
    }
}

void display() {
    if (n == 0) {
        cout << "Heap is empty.\n";
        return;
    }

    cout << "Heap elements: ";
    for (int i = 0; i < n; i++) {
        cout << heap[i] << " ";
    }
    cout << '\n';
}

void findMaximum() {
    if (n == 0) {
        cout << "Heap is empty.\n";
        return;
    }

    int firstLeaf = n / 2;
    int maximum = heap[firstLeaf];

    for (int i = firstLeaf + 1; i < n; i++) {
        if (heap[i] > maximum) {
            maximum = heap[i];
        }
    }

    cout << "Maximum element: " << maximum << '\n';
}

int main() {
    while (true) {
        cout << "\n1. Insert an element\n"
             << "2. Delete the root element\n"
             << "3. Display heap elements\n"
             << "4. Find the maximum element\n"
             << "5. Exit\n"
             << "Enter choice: ";

        int choice;
        if (!(cin >> choice) || choice == 5) {
            break;
        }

        switch (choice) {
            case 1: {
                int value;
                cout << "Enter the element: ";
                if (!(cin >> value)) {
                    return 1;
                }
                insert(value);
                break;
            }
            case 2:
                deleteRoot();
                break;
            case 3:
                display();
                break;
            case 4:
                findMaximum();
                break;
            default:
                cout << "Invalid choice.\n";
        }
    }

    return 0;
}