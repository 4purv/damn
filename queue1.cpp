#include <iostream>
using namespace std;

class PizzaQueue {
private:
    long long* orders;
    int capacity;
    int front;
    int rear;
    int count;
    long long nextOrderId;

public:
    PizzaQueue(int n) {
        capacity = n;
        orders = new long long[n];
        front = 0;
        rear = 0;
        count = 0;
        nextOrderId = 1;
    }

    PizzaQueue(const PizzaQueue&) = delete;
    PizzaQueue& operator=(const PizzaQueue&) = delete;

    ~PizzaQueue() {
        delete[] orders;
    }

    void placeOrder() {
        if (count == capacity) {
            cout << "Queue is full. Try again after an order is served.\n";
            return;
        }

        orders[rear] = nextOrderId;
        cout << "Order #" << nextOrderId << " placed.\n";
        nextOrderId++;

        rear = (rear + 1) % capacity;
        count++;
    }

    void serveOrder() {
        if (count == 0) {
            cout << "No pending orders.\n";
            return;
        }

        cout << "Order #" << orders[front] << " served.\n";
        front = (front + 1) % capacity;
        count--;
    }

    void displayOrders() const {
        if (count == 0) {
            cout << "No pending orders.\n";
            return;
        }

        cout << "Pending orders (oldest first): ";
        int index = front;

        for (int i = 0; i < count; i++) {
            cout << "#" << orders[index] << " ";
            index = (index + 1) % capacity;
        }

        cout << '\n';
    }
};

int main() {
    int n;
    cout << "Enter maximum number of pending orders: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Enter a positive queue capacity.\n";
        return 1;
    }

    PizzaQueue queue(n);
    int choice;

    while (true) {
        cout << "\n1. Place order\n"
             << "2. Serve next order\n"
             << "3. Display pending orders\n"
             << "4. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 4) {
            break;
        }

        switch (choice) {
            case 1:
                queue.placeOrder();
                break;
            case 2:
                queue.serveOrder();
                break;
            case 3:
                queue.displayOrders();
                break;
            default:
                cout << "Invalid choice.\n";
        }
    }

    return 0;
}