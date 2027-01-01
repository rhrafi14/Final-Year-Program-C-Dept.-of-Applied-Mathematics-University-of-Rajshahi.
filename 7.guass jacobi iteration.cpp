#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

bool isDiagonallyDominant(double a[10][10], int n)
{
    for(int i = 0; i < n; i++)
    {
        double sum = 0;

        for(int j = 0; j < n; j++)
        {
            if(i != j)
                sum += fabs(a[i][j]);
        }

        if(fabs(a[i][i]) <= sum)
            return false;
    }

    return true;
}

int main()
{
    int n, i, j, iteration;
    double a[10][10], b[10];
    double x[10], old[10];
    double sum, error, maxError, EPS;

    cout << "Enter number of equations: ";
    cin >> n;

    cout << "Enter coefficient matrix:\n";

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
            cin >> a[i][j];
    }

    cout << "Enter constant values:\n";

    for(i = 0; i < n; i++)
        cin >> b[i];

    if(isDiagonallyDominant(a, n))
        cout << "\nMatrix is Diagonally Dominant.\n";
    else{
        cout << "\nMatrix is NOT Diagonally Dominant.\n";
        return 0;
    }
    // Check zero diagonal elements

    for(i = 0; i < n; i++)
    {
        if(a[i][i] == 0)
        {
            cout << "Zero diagonal element found. Cannot continue.";
            return 0;
        }
    }

    cout << "\nEnter initial guesses:\n";

    for(i = 0; i < n; i++)
        cin >> x[i];

    cout << "Enter maximum iterations: ";
    cin >> iteration;

    cout << "Enter error tolerance: ";
    cin >> EPS;

    cout << fixed << setprecision(4);

    cout << "\nIteration\t";

    for(i = 0; i < n; i++)
        cout << "x" << i + 1 << "\t\t";

    cout << "Error\n";

    bool converged = false;

    for(int k = 1; k <= iteration; k++)
    {
        for(i = 0; i < n; i++)
            old[i] = x[i];

        for(i = 0; i < n; i++)
        {
            sum = b[i];

            for(j = 0; j < n; j++)
            {
                if(i != j)
                    sum -= a[i][j] * old[j];
            }

            x[i] = sum / a[i][i];
        }

        maxError = 0;

        for(i = 0; i < n; i++)
        {
            error = fabs(x[i] - old[i]);

            if(error > maxError)
                maxError = error;
        }

        cout << k << "\t\t";

        for(i = 0; i < n; i++)
            cout << x[i] << "\t\t";

        cout << maxError << endl;

        if(maxError < EPS)
        {
            converged = true;

            cout << "\nConverged after "
                 << k << " iterations.\n";

            break;
        }
    }

    if(!converged)
        cout << "\nMethod did not converge within maximum iterations.\n";

    cout << "\nFinal Solution:\n";

    for(i = 0; i < n; i++)
        cout << "x" << i + 1 << " = " << x[i] << endl;

    return 0;
}
