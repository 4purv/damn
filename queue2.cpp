#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

class PassengerQueue {
private:
    Node* front = nullptr;
    Node* rear = nullptr;
    int count = 0;

public:
    PassengerQueue() = default;
    PassengerQueue(const PassengerQueue&) = delete;
    PassengerQueue& operator=(const PassengerQueue&) = delete;

    void insertPassenger(const string& name) {
        Node* newNode = new Node{name, nullptr};

        if (rear == nullptr) {
            front = newNode;
        } else {
            rear->next = newNode;
        }

        rear = newNode;
        count++;
    }

    void displayFront() const {
        if (front == nullptr) {
            cout << "No passengers are waiting.\n";
            return;
        }

        cout << "Passenger at the front: " << front->name << '\n';
    }

    void removePassenger() {
        if (front == nullptr) {
            cout << "No passengers are waiting.\n";
            return;
        }

        Node* served = front;
        cout << "Passenger served: " << served->name << '\n';

        front = front->next;
        delete served;
        count--;

        if (front == nullptr) {
            rear = nullptr;
        }
    }

    int size() const {
        return count;
    }

    ~PassengerQueue() {
        while (front != nullptr) {
            Node* next = front->next;
            delete front;
            front = next;
        }
    }
};

int main() {
    PassengerQueue queue;
    int choice;

    while (true) {
        cout << "\n1. Insert a passenger\n"
             << "2. Display the front passenger\n"
             << "3. Serve and remove the front passenger\n"
             << "4. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 4) {
            break;
        }

        if (choice == 1) {
            string name;
            cout << "Enter passenger name: ";
            if (!getline(cin >> ws, name)) {
                break;
            }
            queue.insertPassenger(name);
        } else if (choice == 2) {
            queue.displayFront();
        } else if (choice == 3) {
            queue.removePassenger();
        } else {
            cout << "Invalid choice.\n";
        }
    }

    cout << "\nPassengers left in the queue: " << queue.size() << '\n';
    return 0;
}