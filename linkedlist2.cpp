#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int DAY_START = 9 * 60;
const int DAY_END = 17 * 60;
const int MIN_DURATION = 30;
const int MAX_DURATION = 60;

struct Appointment {
    int start;
    int end;
    Appointment* next;
};

void printTime(int time) {
    int hours = time / 60;
    int minutes = time % 60;

    if (hours < 10) cout << '0';
    cout << hours << ':';
    if (minutes < 10) cout << '0';
    cout << minutes;
}

void printSlot(int start, int end) {
    printTime(start);
    cout << " - ";
    printTime(end);
    cout << '\n';
}

int readTime() {
    int hours, minutes;
    char colon;

    if (!(cin >> hours >> colon >> minutes) || colon != ':' ||
        hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
        return -1;
    }

    return hours * 60 + minutes;
}

bool validSlot(int start, int end) {
    int duration = end - start;
    return start >= DAY_START && end <= DAY_END &&
           duration >= MIN_DURATION && duration <= MAX_DURATION;
}

void displayAvailable(const Appointment* head) {
    int current = DAY_START;
    bool found = false;

    while (current < DAY_END) {
        const Appointment* next = nullptr;

        // Find the next appointment in time order.
        for (const Appointment* p = head; p != nullptr; p = p->next) {
            if (p->start >= current &&
                (next == nullptr || p->start < next->start)) {
                next = p;
            }
        }

        int freeUntil = (next == nullptr) ? DAY_END : next->start;

        if (freeUntil - current >= MIN_DURATION) {
            printSlot(current, freeUntil);
            found = true;
        }

        current = (next == nullptr) ? DAY_END : next->end;
    }

    if (!found) {
        cout << "No available slots.\n";
    }
}

void book(Appointment*& head, int start, int end) {
    for (Appointment* p = head; p != nullptr; p = p->next) {
        if (start < p->end && end > p->start) {
            cout << "This time overlaps an existing appointment.\n";
            return;
        }
    }

    head = new Appointment{start, end, head};
    cout << "Appointment booked.\n";
}

void cancel(Appointment*& head, int start, int end) {
    Appointment** link = &head;

    while (*link != nullptr) {
        Appointment* p = *link;

        if (p->start == start && p->end == end) {
            *link = p->next;
            delete p;
            cout << "Appointment cancelled.\n";
            return;
        }

        link = &p->next;
    }

    cout << "No appointment matches those start and end times.\n";
}

void sortBySwappingData(Appointment* head) {
    bool swapped;

    do {
        swapped = false;

        for (Appointment* p = head; p != nullptr && p->next != nullptr;
             p = p->next) {
            Appointment* next = p->next;

            if (p->start > next->start) {
                int start = p->start;
                int end = p->end;

                p->start = next->start;
                p->end = next->end;

                next->start = start;
                next->end = end;
                swapped = true;
            }
        }
    } while (swapped);
}

void sortByChangingPointers(Appointment*& head) {
    Appointment* sorted = nullptr;

    while (head != nullptr) {
        Appointment* node = head;
        head = head->next;

        // Find the pointer that should point to this node.
        Appointment** link = &sorted;
        while (*link != nullptr && (*link)->start <= node->start) {
            link = &(*link)->next;
        }

        node->next = *link;
        *link = node;
    }

    head = sorted;
}

void displayAppointments(const Appointment* head) {
    if (head == nullptr) {
        cout << "No appointments booked.\n";
    }

    for (const Appointment* p = head; p != nullptr; p = p->next) {
        printSlot(p->start, p->end);
    }
}

int main() {
    Appointment* head = nullptr;
    srand(static_cast<unsigned>(time(nullptr)));

    // Use separate windows so the three random bookings cannot overlap.
    for (int i = 0; i < 3; i++) {
        int start = DAY_START + i * 180 + rand() % 61;
        int duration = MIN_DURATION + rand() % (MAX_DURATION - MIN_DURATION + 1);
        head = new Appointment{start, start + duration, head};
    }

    int choice;
    while (true) {
        cout << "\n1. Display available time slots\n"
             << "2. Book an appointment\n"
             << "3. Cancel an appointment\n"
             << "4. Sort by swapping data\n"
             << "5. Sort by changing pointers\n"
             << "6. Display booked appointments\n"
             << "7. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 7) {
            break;
        }

        switch (choice) {
            case 1:
                displayAvailable(head);
                break;

            case 2:
            case 3: {
                cout << "Enter start and end times (e.g. 14:00 14:45): ";
                int start = readTime();
                int end = readTime();

                if (!cin) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                }

                if (!validSlot(start, end)) {
                    cout << "Enter valid times within 09:00 to 17:00 "
                         << "with a duration of 30 to 60 minutes.\n";
                } else if (choice == 2) {
                    book(head, start, end);
                } else {
                    cancel(head, start, end);
                }
                break;
            }

            case 4:
                sortBySwappingData(head);
                displayAppointments(head);
                break;

            case 5:
                sortByChangingPointers(head);
                displayAppointments(head);
                break;

            case 6:
                displayAppointments(head);
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }

    while (head != nullptr) {
        Appointment* next = head->next;
        delete head;
        head = next;
    }

    return 0;
}