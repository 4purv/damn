#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ROWS = 8;
const int SEATS = 8;

struct Node {
    int seat;
    Node* prev;
    Node* next;

    Node(int number) {
        seat = number;
        prev = this;
        next = this;
    }
};

Node* findSeat(Node* head, int seat) {
    if (head == nullptr) {
        return nullptr;
    }

    Node* current = head;
    do {
        if (current->seat == seat) {
            return current;
        }
        current = current->next;
    } while (current != head);

    return nullptr;
}

void insertSeat(Node*& head, int seat) {
    Node* newNode = new Node(seat);

    if (head == nullptr) {
        head = newNode;
        return;
    }

    // Find the first seat greater than the new seat.
    Node* current = head;
    do {
        if (current->seat > seat) {
            break;
        }
        current = current->next;
    } while (current != head);

    // Insert before current. At the end of the row, current is head.
    newNode->prev = current->prev;
    newNode->next = current;
    current->prev->next = newNode;
    current->prev = newNode;

    if (seat < head->seat) {
        head = newNode;
    }
}

void removeSeat(Node*& head, Node* node) {
    if (node->next == node) {
        head = nullptr;
    } else {
        node->prev->next = node->next;
        node->next->prev = node->prev;

        if (head == node) {
            head = node->next;
        }
    }

    delete node;
}

void displayAvailable(Node* const head[]) {
    for (int row = 0; row < ROWS; row++) {
        cout << "Row " << row + 1 << ": ";

        if (head[row] == nullptr) {
            cout << "No seats available\n";
            continue;
        }

        Node* current = head[row];
        do {
            cout << current->seat << " ";
            current = current->next;
        } while (current != head[row]);

        cout << '\n';
    }
}

int main() {
    Node* head[ROWS] = {};

    // Initially, add all seats to their row lists.
    for (int row = 0; row < ROWS; row++) {
        for (int seat = 1; seat <= SEATS; seat++) {
            insertSeat(head[row], seat);
        }
    }

    // Randomly book 10 distinct seats.
    srand(static_cast<unsigned>(time(nullptr)));
    int booked = 0;

    while (booked < 10) {
        int row = rand() % ROWS;
        int seat = rand() % SEATS + 1;

        Node* node = findSeat(head[row], seat);
        if (node != nullptr) {
            removeSeat(head[row], node);
            booked++;
        }
    }

    int choice;
    while (true) {
        cout << "\n1. Display available seats\n"
             << "2. Book seats\n"
             << "3. Cancel a booking\n"
             << "4. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 4) {
            break;
        }

        if (choice == 1) {
            displayAvailable(head);
        } else if (choice == 2) {
            int count;
            cout << "How many seats do you want to book? ";
            if (!(cin >> count)) {
                break;
            }

            if (count < 1 || count > ROWS * SEATS) {
                cout << "Invalid number of seats.\n";
                continue;
            }

            for (int i = 0; i < count; i++) {
                int row, seat;
                cout << "Enter row and seat number: ";
                if (!(cin >> row >> seat)) {
                    break;
                }

                if (row < 1 || row > ROWS || seat < 1 || seat > SEATS) {
                    cout << "Invalid row or seat number.\n";
                    continue;
                }

                Node* node = findSeat(head[row - 1], seat);
                if (node == nullptr) {
                    cout << "Seat is already booked.\n";
                } else {
                    removeSeat(head[row - 1], node);
                    cout << "Seat booked successfully.\n";
                }
            }
        } else if (choice == 3) {
            int row, seat;
            cout << "Enter row and seat number to cancel: ";
            if (!(cin >> row >> seat)) {
                break;
            }

            if (row < 1 || row > ROWS || seat < 1 || seat > SEATS) {
                cout << "Invalid row or seat number.\n";
            } else if (findSeat(head[row - 1], seat) != nullptr) {
                cout << "This seat is already available.\n";
            } else {
                insertSeat(head[row - 1], seat);
                cout << "Booking cancelled successfully.\n";
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }

    // Free all remaining nodes.
    for (int row = 0; row < ROWS; row++) {
        while (head[row] != nullptr) {
            removeSeat(head[row], head[row]);
        }
    }

    return 0;
}