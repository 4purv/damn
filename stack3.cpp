#include <iostream>
using namespace std;

const int MAX_LENGTH = 100;

bool evaluatePostfix(const char expression[], long long& result) {
    long long stack[MAX_LENGTH];
    int top = -1;

    for (int i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];

        if (ch == ' ' || ch == '\t') {
            continue;
        }

        if (ch >= '0' && ch <= '9') {
            stack[++top] = ch - '0';
            continue;
        }

        if (top < 1) {
            return false;  // An operator needs two operands.
        }

        long long right = stack[top--];
        long long left = stack[top--];

        switch (ch) {
            case '+':
                stack[++top] = left + right;
                break;
            case '-':
                stack[++top] = left - right;
                break;
            case '*':
                stack[++top] = left * right;
                break;
            case '/':
                if (right == 0) {
                    return false;
                }
                stack[++top] = left / right;
                break;
            default:
                return false;
        }
    }

    if (top != 0) {
        return false;
    }

    result = stack[top];
    return true;
}

int main() {
    char expression[MAX_LENGTH];
    long long result;

    cout << "Enter a postfix expression: ";
    if (!cin.getline(expression, MAX_LENGTH) ||
        !evaluatePostfix(expression, result)) {
        cout << "Invalid expression or division by zero.\n";
        return 1;
    }

    cout << "Result: " << result << '\n';
    return 0;
}