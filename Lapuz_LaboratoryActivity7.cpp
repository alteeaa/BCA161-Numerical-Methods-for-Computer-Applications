// Laboratory Exercise 7
// Gauss-Jordan Method
//
// Solves an n x n system of linear algebraic equations [A]{x} = {b}.
// Gauss-Jordan is a variation of Gauss elimination:
//   - each pivot row is NORMALIZED (divided by its pivot element), and
//   - the pivot's unknown is eliminated from ALL the other rows,
//     not just the rows below it.
// The coefficient matrix therefore becomes the identity matrix, and the
// solution is read directly from the right-hand-side column, so no back
// substitution is needed.
//
// This is "naive": there is no pivoting, so a zero pivot stops the program,
// Gauss-Jordan takes about 50 percent more operations than Gauss elimination.
//
// Assumes n <= 100 (as stated in the lab sheet).

#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
using namespace std;

typedef vector< vector<double> > Matrix;

// Print the n x (n+1) augmented matrix with 5 decimal places.
void printMatrix(const Matrix &a, int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n + 1; j++) {
            cout << fixed << setprecision(5) << setw(11) << a[i][j];
        }
        cout << "\n";
    }
}

int main() {
    int n;

    cout << "Gauss-Jordan Method:\n\n";
    cout << "Enter size of n> "; cin >> n;
    cout << "\n";

    if (n < 1 || n > 100) {
        cout << "n must be between 1 and 100.\n";
        return 1;
    }

    // Augmented matrix [A | b], indexed 1..n (row 0 and column 0 unused)
    Matrix a(n + 1, vector<double>(n + 2, 0.0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << "Enter a[" << i << "][" << j << "]> ";
            cin >> a[i][j];
        }
        cout << "Enter b[" << i << "]> ";
        cin >> a[i][n + 1];
    }

    cout << "\n\nInitial Augmented Matrix:\n";
    printMatrix(a, n);

    // ---- Gauss-Jordan elimination ----
    for (int k = 1; k <= n; k++) {
        double d = a[k][k];
        if (d == 0.0) {
            cout << "\nZero pivot at a[" << k << "][" << k
                 << "]. This program has no pivoting, so it cannot continue.\n";
            return 1;
        }

        // Normalize the pivot row: divide it by the pivot element.
        // Start this loop at j = 1; starting at j = k gives the
        // same result, because the entries left of the pivot are already 0.
        // (It also avoids printing -0.00000 when the pivot is negative.)
        for (int j = k; j <= n + 1; j++) {
            a[k][j] = a[k][j] / d;
        }

        // Eliminate x[k] from every OTHER row
        for (int i = 1; i <= n; i++) {
            if (i != k) {
                d = a[i][k];
                for (int j = k; j <= n + 1; j++) {
                    a[i][j] = a[i][j] - d * a[k][j];
                }
            }
        }
    }

    cout << "\n\nFinal Augmented Matrix:\n";
    printMatrix(a, n);

    // The solution is the last column of the final matrix
    cout << "\n\n";
    for (int k = 1; k <= n; k++) {
        cout << "x[" << k << "] = " << fixed << setprecision(5) << a[k][n + 1] << "\n";
    }

    return 0;
}
