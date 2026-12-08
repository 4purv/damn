#include <iostream>
using namespace std;

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

bool isOperand(char ch) {
    return (ch >= 'a' && ch <= 'z') ||
           (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9');
}

bool infixToPostfix(const char infix[], char postfix[]) {
    char stack[100];
    int top = -1;
    int k = 0;
    bool needOperand = true;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (ch == ' ' || ch == '\t') {
            continue;
        }

        if (isOperand(ch)) {
            if (!needOperand) return false;
            postfix[k++] = ch;
            needOperand = false;
        } else if (ch == '(') {
            if (!needOperand) return false;
            stack[++top] = ch;
        } else if (ch == ')') {
            if (needOperand) return false;

            while (top >= 0 && stack[top] != '(') {
                postfix[k++] = stack[top--];
            }

            if (top < 0) return false;
            top--;  // Discard '('.
        } else if (precedence(ch) > 0) {
            if (needOperand) return false;

            // Equal precedence pops for left-associative operators.
            // '^' is right-associative.
            while (top >= 0 && stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(ch) ||
                    (precedence(stack[top]) == precedence(ch) && ch != '^'))) {
                postfix[k++] = stack[top--];
            }

            stack[++top] = ch;
            needOperand = true;
        } else {
            return false;
        }
    }

    if (needOperand) return false;

    while (top >= 0) {
        if (stack[top] == '(') return false;
        postfix[k++] = stack[top--];
    }

    postfix[k] = '\0';
    return true;
}

int main() {
    char infix[100];
    char postfix[100];

    cout << "Enter an infix expression: ";
    if (!cin.getline(infix, 100) || !infixToPostfix(infix, postfix)) {
        cout << "Invalid expression.\n";
        return 1;
    }

    cout << "Postfix expression: " << postfix << '\n';
    return 0;
}