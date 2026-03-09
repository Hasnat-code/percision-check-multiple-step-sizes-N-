#include <iostream>
#include <iomanip>
#include <cmath>
#include <chrono>

using namespace std;

// ============================================================
// Function to integrate
// Example function: f(x) = x^2
// Exact integral from 0 to 1 is 1/3
// ============================================================
double f(double x)
{
    return x * x;
}

// ============================================================
// Exact value of the integral
// Used to compute the error of numerical approximation
// ============================================================
double exactIntegral()
{
    return 1.0 / 3.0;
}

// ============================================================
// Naive summation (normal floating-point addition)
// This can accumulate rounding errors
// ============================================================
double normalSum(double* values, int n)
{
    double sum = 0.0;

    for(int i = 0; i < n; i++)
    {
        sum += values[i];
    }

    return sum;
}

// ============================================================
// Kahan Summation Algorithm
// Reduces floating-point error by keeping compensation
// ============================================================
double kahanSum(double* values, int n)
{
    double sum = 0.0;
    double c = 0.0; // compensation term

    for(int i = 0; i < n; i++)
    {
        double y = values[i] - c;
        double t = sum + y;
        c = (t - sum) - y;
        sum = t;
    }

    return sum;
}

// ============================================================
// Numerical integration using rectangle method
// a : lower bound
// b : upper bound
// N : number of steps
// ============================================================
void integrate(double a, double b, int N)
{
    double dx = (b - a) / N;

    double* terms = new double[N];

    // Compute rectangle areas
    for(int i = 0; i < N; i++)
    {
        double x = a + i * dx;
        terms[i] = f(x) * dx;
    }

    // Compute sums
    double normalResult = normalSum(terms, N);
    double kahanResult  = kahanSum(terms, N);

    double exact = exactIntegral();

    double normalError = fabs(normalResult - exact);
    double kahanError  = fabs(kahanResult - exact);

    cout << "Steps (N): " << N << endl;

    cout << "Normal Sum Result : " << normalResult << endl;
    cout << "Kahan Sum Result  : " << kahanResult << endl;

    cout << "Exact Result      : " << exact << endl;

    cout << "Normal Error      : " << normalError << endl;
    cout << "Kahan Error       : " << kahanError << endl;

    if(kahanError < 1e-6)
    {
        cout << "Precision goal achieved with Kahan (<= 1e-6)" << endl;
    }
    else
    {
        cout << "Precision goal NOT achieved yet" << endl;
    }

    cout << "-------------------------------------------" << endl;

    delete[] terms;
}

// ============================================================
// Main Program
// Runs the experiment with different step sizes
// ============================================================
int main()
{
    double a = 0.0;
    double b = 1.0;

    int steps[] =
    {
        100,
        1000,
        10000,
        100000,
        1000000
    };

    cout << fixed << setprecision(10);

    auto start = chrono::high_resolution_clock::now();

    for(int i = 0; i < 5; i++)
    {
        integrate(a, b, steps[i]);
    }

    auto end = chrono::high_resolution_clock::now();

    auto duration =
    chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "Total Execution Time: "
         << duration.count()
         << " ms" << endl;

    return 0;
}