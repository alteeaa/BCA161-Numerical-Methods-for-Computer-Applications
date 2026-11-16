// Laboratory Exercise 6
// Naive Gauss Elimination Method
//
// Solves an n x n system of linear algebraic equations [A]{x} = {b} in
// two phases:
//   1. Forward elimination: use pivot row k to eliminate x[k] from the rows
//      below it (factor = a[i][k] / a[k][k]), producing an upper triangular
//      system (Eq. 9.15).
//   2. Back substitution: x[n] = b[n] / a[n][n] (Eq. 9.16), then work upward
//      with x[i] = (b[i] - sum of a[i][j]*x[j]) / a[i][i] (Eq. 9.17).
//
// "Naive" means there is no pivoting (no row swapping), so the method fails
// when a pivot is zero. Like the book's Fig. 9.6, this program
// detects a zero diagonal element and stops with a message.
//
// Differences from the book's pseudocode, to match the sample output:
//   - the column loop starts at j = k (not k+1), so the eliminated entries
//     below the pivot are computed and shown in the Final Matrix. Tiny
//     rounding leftovers print as -0.00000, exactly like the sample;
//     std::fma makes that identical on any compiler.
//   - the solution x[i] values do not change because of this.

#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
using namespace std;

int main() {
    int n;

    cout << "Naive Gauss Elimination Method:\n\n";
    cout << "Enter size of matrix> "; cin >> n;
    cout << "\n";

    // Augmented matrix [A | b], indexed 1..n (row 0 and column 0 unused)
    vector< vector<double> > a(n + 1, vector<double>(n + 2, 0.0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << "Enter a[" << i << "][" << j << "]> ";
            cin >> a[i][j];
        }
        cout << "Enter b[" << i << "]> ";
        cin >> a[i][n + 1];
    }

    // ---- Forward elimination ----
    for (int k = 1; k <= n - 1; k++) {
        if (a[k][k] == 0.0) {   //zero pivot, stop with a message
            cout << "\nZero pivot at a[" << k << "][" << k
                 << "]. Naive Gauss elimination cannot continue.\n";
            return 1;
        }
        for (int i = k + 1; i <= n; i++) {
            double factor = a[i][k] / a[k][k];
            for (int j = k; j <= n + 1; j++) {      // j = n+1 is the b column
                a[i][j] = fma(-factor, a[k][j], a[i][j]);   // a[i][j] - factor*a[k][j]
            }
        }
    }

    if (a[n][n] == 0.0) {
        cout << "\nZero pivot at a[" << n << "][" << n
             << "]. The system has no unique solution.\n";
        return 1;
    }

    cout << "\nFinal Matrix:\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n + 1; j++) {
            cout << fixed << setprecision(5) << setw(11) << a[i][j];
        }
        cout << "\n";
    }

    // ---- Back substitution (Eqs. 9.16 and 9.17) ----
    vector<double> x(n + 1, 0.0);
    x[n] = a[n][n + 1] / a[n][n];
    for (int i = n - 1; i >= 1; i--) {
        double sum = a[i][n + 1];
        for (int j = i + 1; j <= n; j++) {
            sum = sum - a[i][j] * x[j];
        }
        x[i] = sum / a[i][i];
    }

    cout << "\n";
    for (int i = 1; i <= n; i++) {
        cout << "x[" << i << "] = " << fixed << setprecision(5) << x[i] << "\n";
    }

    return 0;
}