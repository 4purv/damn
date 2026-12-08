#include <iostream>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty {
    int id;
    const char* name;
    const char* department;
};

// An ID of 0 marks an empty slot. Faculty IDs are positive.
Faculty table[TABLE_SIZE] = {};

int hashIndex(int id) {
    return id % TABLE_SIZE;
}

bool insertFaculty(Faculty faculty) {
    if (faculty.id <= 0) {
        return false;
    }

    int index = hashIndex(faculty.id);

    for (int step = 0; step < TABLE_SIZE; step++) {
        if (table[index].id == faculty.id) {
            return false;  // Duplicate ID
        }

        if (table[index].id == 0) {
            table[index] = faculty;
            return true;
        }

        index = (index + 1) % TABLE_SIZE;
    }

    return false;  // Table is full
}

int searchFaculty(int id) {
    int index = hashIndex(id);

    for (int step = 0; step < TABLE_SIZE; step++) {
        if (table[index].id == id) {
            return index;
        }

        if (table[index].id == 0) {
            return -1;
        }

        index = (index + 1) % TABLE_SIZE;
    }

    return -1;
}

int main() {
    insertFaculty({101, "Anjali Patil", "Computer Engineering"});
    insertFaculty({111, "Rahul Joshi", "Information Technology"});
    insertFaculty({121, "Sneha Kulkarni", "Electronics Engineering"});
    insertFaculty({104, "Amit Deshmukh", "Mechanical Engineering"});

    int id;
    cout << "Enter faculty ID to search: ";
    if (!(cin >> id) || id <= 0) {
        cout << "Enter a positive faculty ID.\n";
        return 1;
    }

    int index = searchFaculty(id);

    if (index == -1) {
        cout << "Faculty record not found.\n";
    } else {
        cout << "Faculty found at index " << index << '\n';
        cout << "ID: " << table[index].id << '\n';
        cout << "Name: " << table[index].name << '\n';
        cout << "Department: " << table[index].department << '\n';
    }

    return 0;
}