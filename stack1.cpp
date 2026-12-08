#include <iostream>
#include <stdexcept>
using namespace std;

class Node {
public:
    int price;
    Node* next;

    Node(int value) {
        price = value;
        next = nullptr;
    }
};

class StockTracker {
private:
    Node* top;

public:
    StockTracker() {
        top = nullptr;
    }

    StockTracker(const StockTracker&) = delete;
    StockTracker& operator=(const StockTracker&) = delete;

    bool isEmpty() const {
        return top == nullptr;
    }

    void record(int price) {
        Node* newNode = new Node(price);
        newNode->next = top;
        top = newNode;
    }

    int latest() const {
        if (isEmpty()) {
            throw underflow_error("No prices recorded.");
        }

        return top->price;
    }

    int remove() {
        int price = latest();

        Node* oldTop = top;
        top = top->next;
        delete oldTop;

        return price;
    }

    ~StockTracker() {
        while (!isEmpty()) {
            remove();
        }
    }
};

int main() {
    StockTracker tracker;

    while (true) {
        cout << "\n1. Record a price\n"
             << "2. Remove the latest price\n"
             << "3. View the latest price\n"
             << "4. Check if empty\n"
             << "5. Exit\n"
             << "Enter choice: ";

        int choice;
        if (!(cin >> choice) || choice == 5) {
            break;
        }

        try {
            switch (choice) {
                case 1: {
                    int price;
                    cout << "Enter the stock price: ";
                    if (!(cin >> price)) {
                        cout << "Enter an integer price.\n";
                        return 1;
                    }
                    tracker.record(price);
                    cout << "Price recorded.\n";
                    break;
                }

                case 2: {
                    int price = tracker.remove();
                    cout << "Removed price: " << price << '\n';
                    break;
                }

                case 3: {
                    int price = tracker.latest();
                    cout << "Latest price: " << price << '\n';
                    break;
                }

                case 4:
                    cout << (tracker.isEmpty() ? "The stack is empty.\n"
                                              : "Prices are recorded.\n");
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        } catch (const underflow_error& error) {
            cout << error.what() << '\n';
        }
    }

    return 0;
}