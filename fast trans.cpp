#include <iostream>
using namespace std;

int main() {
    int triplet[401][3], transpose[401][3], columnCount[20] = {}, nextPosition[20];
    int rows, columns, value, k = 1;
    cout << "Rows and columns (1 to 20): ";
    cin >> rows >> columns;
    if (rows < 1 || rows > 20 || columns < 1 || columns > 20) {
        return 0;
    }
    cout << "Enter matrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            cin >> value;
            if (value != 0) {
                triplet[k][0] = i;
                triplet[k][1] = j;
                triplet[k][2] = value;
                k++;
            }
        }
    }
    int nonzero = k -1;
    triplet[0][0] = rows;
    triplet[0][1] = columns;
    triplet[0][2] = nonzero;
    for (int i = 1; i <= nonzero; i++) {
        columnCount[triplet[i][1]]++;
    }
    nextPosition[0] = 1;
    for (int j = 1; j < columns; j++) {
        nextPosition[j] = nextPosition[j -1] + columnCount[j -1];
    }
    transpose[0][0] = columns;
    transpose[0][1] = rows;
    transpose[0][2] = nonzero;
    for (int i = 1; i <= nonzero; i++) {
        int col = triplet[i][1];
        int position = nextPosition[col];
        transpose[position][0] = col;
        transpose[position][1] = triplet[i][0];
        transpose[position][2] = triplet[i][2];
        nextPosition[col]++;
        // Next value in this column needs the next position.
    }
    cout << "Transpose: header, then row column value\n";
    for (int i = 0; i <= nonzero; i++) {
        cout << transpose[i][0] << ' ' << transpose[i][1] << ' ' << transpose[i][2] << '\n';
    }
}