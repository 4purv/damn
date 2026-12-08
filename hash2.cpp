#include <iostream>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty {
    int id;
    const char* name;
    const char* department;
};

struct Slot {
    Faculty faculty{};  // ID 0 means the slot is empty.
    int next = -1;      // -1 means the chain ends here.
};

Slot table[TABLE_SIZE];

int hashIndex(int id) {
    return id % TABLE_SIZE;
}

bool insertFaculty(Faculty faculty) {
    if (faculty.id <= 0) {
        return false;
    }

    int home = hashIndex(faculty.id);

    if (table[home].faculty.id == 0) {
        table[home].faculty = faculty;
        return true;
    }

    // Follow the chain to its last slot and check for a duplicate ID.
    int last = home;
    while (true) {
        if (table[last].faculty.id == faculty.id) {
            return false;
        }
        if (table[last].next == -1) {
            break;
        }
        last = table[last].next;
    }

    // Probe for an empty slot, starting just after the home index.
    for (int step = 1; step < TABLE_SIZE; step++) {
        int index = (home + step) % TABLE_SIZE;

        if (table[index].faculty.id == 0) {
            table[index].faculty = faculty;
            table[last].next = index;
            return true;
        }
    }

    return false;  // Table is full.
}

int searchFaculty(int id) {
    int index = hashIndex(id);

    while (index != -1 && table[index].faculty.id != 0) {
        if (table[index].faculty.id == id) {
            return index;
        }
        index = table[index].next;
    }

    return -1;
}

int main() {
    insertFaculty({101, "Anjali Patil", "Computer Engineering"});
    insertFaculty({111, "Rahul Joshi", "Information Technology"});
    insertFaculty({121, "Sneha Kulkarni", "Electronics Engineering"});
    insertFaculty({102, "Amit Deshmukh", "Mechanical Engineering"});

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
        cout << "ID: " << table[index].faculty.id << '\n';
        cout << "Name: " << table[index].faculty.name << '\n';
        cout << "Department: " << table[index].faculty.department << '\n';
    }

    return 0;
}