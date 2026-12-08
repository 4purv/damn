#include <iostream>
using namespace std;

const int MAX_EMPLOYEES = 100;

struct Employee {
    int id;
    double height;
    double weight;
    double average;
};

void merge(Employee employees[], Employee temp[],
           int low, int mid, int high) {
    int left = low;
    int right = mid + 1;
    int next = low;

    while (left <= mid && right <= high) {
        if (employees[left].average <= employees[right].average) {
            temp[next++] = employees[left++];
        } else {
            temp[next++] = employees[right++];
        }
    }

    while (left <= mid) {
        temp[next++] = employees[left++];
    }

    while (right <= high) {
        temp[next++] = employees[right++];
    }

    for (int i = low; i <= high; i++) {
        employees[i] = temp[i];
    }
}

void mergeSort(Employee employees[], Employee temp[], int low, int high) {
    if (low >= high) {
        return;
    }

    int mid = low + (high - low) / 2;

    mergeSort(employees, temp, low, mid);
    mergeSort(employees, temp, mid + 1, high);
    merge(employees, temp, low, mid, high);
}

int main() {
    Employee employees[MAX_EMPLOYEES];
    Employee temp[MAX_EMPLOYEES];
    int n;

    cout << "Enter the number of employees: ";
    if (!(cin >> n) || n < 1 || n > MAX_EMPLOYEES) {
        cout << "Enter a number from 1 to 100.\n";
        return 1;
    }

    cout << "Enter employee ID, height and weight for each employee:\n";
    for (int i = 0; i < n; i++) {
        Employee &employee = employees[i];
        if (!(cin >> employee.id >> employee.height >> employee.weight)) {
            cout << "Invalid employee data.\n";
            return 1;
        }
        employee.average = (employee.height + employee.weight) / 2.0;
    }

    mergeSort(employees, temp, 0, n - 1);

    cout << "\nID\tHeight\tWeight\tAverage\n";
    for (int i = 0; i < n; i++) {
        cout << employees[i].id << '\t'
             << employees[i].height << '\t'
             << employees[i].weight << '\t'
             << employees[i].average << '\n';
    }

    return 0;
}