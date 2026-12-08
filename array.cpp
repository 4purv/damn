#include <iostream>
using namespace std;

int stringLength(const char str[]) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

void stringCopy(const char source[], char destination[]) {
    int i = 0;
    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

void stringReverse(const char source[], char reversed[]) {
    int length = stringLength(source);

    for (int i = 0; i < length; i++) {
        reversed[i] = source[length - 1 - i];
    }
    reversed[length] = '\0';
}

void stringConcat(const char first[], const char second[], char result[]) {
    stringCopy(first, result);
    int i = stringLength(first);
    int j = 0;

    while (second[j] != '\0') {
        result[i] = second[j];
        i++;
        j++;
    }
    result[i] = '\0';
}

int main() {
    char first[100], second[100];
    char copied[100], reversed[100], concatenated[200];

    cout << "Enter the first string: ";
    cin.getline(first, 100);

    cout << "Enter the second string: ";
    cin.getline(second, 100);

    stringCopy(first, copied);
    stringReverse(first, reversed);
    stringConcat(first, second, concatenated);

    cout << "Length of first string: " << stringLength(first) << '\n';
    cout << "Copied string: " << copied << '\n';
    cout << "Reversed string: " << reversed << '\n';
    cout << "Concatenated string: " << concatenated << '\n';

    return 0;
}