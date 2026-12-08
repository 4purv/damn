#include <iostream>
using namespace std;

void display(const int marks[], int n) {
    for (int i = 0; i < n; i++) {
        cout << marks[i] << ' ';
    }
    cout << '\n';
}

int partition(int marks[], int low, int high) {
    int pivot = marks[high];
    int nextSmall = low;

    for (int j = low; j < high; j++) {
        if (marks[j] <= pivot) {
            int temp = marks[nextSmall];
            marks[nextSmall] = marks[j];
            marks[j] = temp;
            nextSmall++;
        }
    }

    marks[high] = marks[nextSmall];
    marks[nextSmall] = pivot;

    return nextSmall;
}

void quickSort(int marks[], int low, int high, int n, int& pass) {
    if (low >= high) {
        return;
    }

    int pivotIndex = partition(marks, low, high);

    cout << "Pass " << ++pass
         << " | Range [" << low << ", " << high << "]"
         << " | Pivot " << marks[pivotIndex]
         << " at index " << pivotIndex << " | ";
    display(marks, n);

    quickSort(marks, low, pivotIndex - 1, n, pass);
    quickSort(marks, pivotIndex + 1, high, n, pass);
}

struct MinMax {
    int minimum;
    int maximum;
};

MinMax findMinMax(const int marks[], int low, int high) {
    if (low == high) {
        return {marks[low], marks[low]};
    }

    int mid = low + (high - low) / 2;

    MinMax left = findMinMax(marks, low, mid);
    MinMax right = findMinMax(marks, mid + 1, high);

    MinMax result;
    result.minimum = (left.minimum < right.minimum)
                     ? left.minimum : right.minimum;
    result.maximum = (left.maximum > right.maximum)
                     ? left.maximum : right.maximum;

    return result;
}

int main() {
    const int MAX_STUDENTS = 100;
    int marks[MAX_STUDENTS];
    int n;

    cout << "Enter the number of students: ";
    if (!(cin >> n) || n < 1 || n > MAX_STUDENTS) {
        cout << "Enter a number from 1 to 100.\n";
        return 1;
    }

    cout << "Enter the marks: ";
    for (int i = 0; i < n; i++) {
        if (!(cin >> marks[i])) {
            cout << "Invalid marks input.\n";
            return 1;
        }
    }

    MinMax result = findMinMax(marks, 0, n - 1);

    cout << "\nOriginal marks: ";
    display(marks, n);

    int pass = 0;
    quickSort(marks, 0, n - 1, n, pass);

    cout << "\nSorted marks: ";
    display(marks, n);

    cout << "Minimum marks: " << result.minimum << '\n';
    cout << "Maximum marks: " << result.maximum << '\n';

    return 0;
}