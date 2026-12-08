#include <iostream>
using namespace std;

const int CAPACITY = 100;
int heap[CAPACITY];
int n = 0;  // Number of elements currently in the heap.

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

    // Move the new element up until the heap property holds.
    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap[parent] >= heap[i]) {
            break;
        }

        swapValues(heap[i], heap[parent]);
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

    // Move the replacement down by swapping with the larger child.
    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < n && heap[left] > heap[largest]) {
            largest = left;
        }
        if (right < n && heap[right] > heap[largest]) {
            largest = right;
        }

        if (largest == i) {
            break;
        }

        swapValues(heap[i], heap[largest]);
        i = largest;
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

    cout << "Maximum element: " << heap[0] << '\n';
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