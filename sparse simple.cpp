#include <iostream>
using namespace std;

// Prints the triplet representation.
// t[0] is the header row: {rows, columns, non-zero count},
// so there are t[0][2] + 1 rows in total.
void display(int t[][3]) {
    cout << "Rows  Columns  Value" << endl;
    for (int i = 0; i <= t[0][2]; i++) {   // fixed: <= instead of <
        cout << t[i][0] << "  " << t[i][1] << "  " << t[i][2] << endl;
    }
}

int main() {
    int a[10][10], r, c;
    int nz = 0;

    cout << "Enter the no of rows and columns" << endl;
    cin >> r >> c;

    // fixed: guard against overflowing a[10][10]
    if (r < 1 || c < 1 || r > 10 || c > 10) {
        cout << "Rows and columns must be between 1 and 10" << endl;
        return 1;
    }

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cout << "Enter the element" << endl;
            cin >> a[i][j];
            if (a[i][j] != 0) nz++;
        }
    }

    // fixed: fixed-size array instead of a non-standard variable-length array
    // (max 10x10 = 100 non-zero elements + 1 header row)
    int sp[101][3];
    int k = 1;
    sp[0][0] = r;
    sp[0][1] = c;
    sp[0][2] = nz;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (a[i][j] != 0) {
                sp[k][0] = i;
                sp[k][1] = j;
                sp[k][2] = a[i][j];
                k++;
            }
        }
    }

    display(sp);


    int tr[101][3];
    tr[0][0]=c;
    tr[0][1]=r;
    tr[0][2]=nz;

    int t=1;
    //simple transpose
    for(int col=0;col<=c;col++){
        for(int i=1;i<=nz;i++){
            if(sp[i][1]==col){
                tr[t][0]=sp[i][1];
                tr[t][1]=sp[i][0];
                tr[t][2]=sp[i][2];
                t++;
            }
        }
    }
    display(tr);
    return 0;
}