#include <iostream>
using namespace std;

const int CAPACITY = 100;

struct Stats {
    int comparisons = 0;
    int swaps = 0;
};

void swapValues(int& a, int& b, Stats& stats) {
    int temp = a;
    a = b;
    b = temp;
    stats.swaps++;
}

void heapify(int arr[], int heapSize, int i, Stats& stats) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < heapSize) {
            stats.comparisons++;
            if (arr[left] > arr[largest]) {
                largest = left;
            }
        }

        if (right < heapSize) {
            stats.comparisons++;
            if (arr[right] > arr[largest]) {
                largest = right;
            }
        }

        if (largest == i) {
            break;
        }

        swapValues(arr[i], arr[largest], stats);
        i = largest;
    }
}

void buildMaxHeap(int arr[], int n, Stats& stats) {
    // Start at the last parent and work back to the root.
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i, stats);
    }
}

void printRange(const int arr[], int start, int end) {
    for (int i = start; i < end; i++) {
        cout << arr[i] << " ";
    }
}

void heapSort(int arr[], int n, Stats& stats) {
    for (int end = n - 1; end > 0; end--) {
        // Move the maximum to its final position.
        swapValues(arr[0], arr[end], stats);

        // Restore the heap in indices 0 through end - 1.
        heapify(arr, end, 0, stats);

        cout << "Pass " << n - end << " | Heap: ";
        printRange(arr, 0, end);
        cout << "| Sorted: ";
        printRange(arr, end, n);
        cout << '\n';
    }
}

int main() {
    int arr[CAPACITY];
    int n;

    cout << "Enter number of elements: ";
    if (!(cin >> n) || n < 1 || n > CAPACITY) {
        cout << "Enter a number from 1 to " << CAPACITY << ".\n";
        return 1;
    }

    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid integer.\n";
            return 1;
        }
    }

    Stats buildStats;
    buildMaxHeap(arr, n, buildStats);

    cout << "Initial max heap: ";
    printRange(arr, 0, n);
    cout << '\n';

    Stats sortStats;
    heapSort(arr, n, sortStats);

    cout << "\nSorted array: ";
    printRange(arr, 0, n);
    cout << "\nTotal comparisons: "
         << buildStats.comparisons + sortStats.comparisons;
    cout << "\nTotal swaps: "
         << buildStats.swaps + sortStats.swaps << '\n';

    return 0;
}