#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of data points: ";
    cin >> n;

    double x[20], diff[20][20];

    cout << "Enter x values:\n";
    for (int i = 0; i < n; i++)
        cin >> x[i];

    cout << "Enter corresponding y values:\n";
    for (int i = 0; i < n; i++)
        cin >> diff[i][0];


    // Construct forward difference table
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            diff[i][j] = diff[i + 1][j - 1] - diff[i][j - 1];
        }
    }

    // Display forward difference table
    cout << "\nForward Difference Table:\n\n";

    cout << setw(10) << "x"
         << setw(10) << "y";

    for (int i = 1; i < n; i++) {
        cout << setw(10) << ("D" + to_string(i));
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(10) << x[i];

        for (int j = 0; j < n - i; j++) {
            cout << setw(10) << diff[i][j];
        }
        cout << endl;
    }

    double value;
    cout << "\nEnter value of x to interpolate: ";
    cin >> value;

    double h = x[1] - x[0];
    double u = (value - x[0]) / h;

    double result = diff[0][0];
    double uTerm = 1.0, fact = 1.0;

    for (int i = 1; i < n; i++) {
        uTerm *= (u - (i - 1));
        fact *= i;
        result += (uTerm * diff[0][i]) / fact;
    }

    cout << "\nInterpolated value = " << result << endl;

    return 0;
}
