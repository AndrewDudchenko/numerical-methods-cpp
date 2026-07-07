#include <iostream>
#include <cmath>
#include <iomanip>
#include <windows.h>

using namespace std;

// Функція рівняння
double f(double x) {
    return atan(x) - 1.0 / (3.0 * pow(x, 3));
}

// Похідна для методу Ньютона
double f_prime(double x) {
    return 1.0 / (1.0 + x * x) + 1.0 / pow(x, 4);
}

void runIteration(double x0, double eps, double lambda) {
    double x_old = x0, x_new, delta;
    int iter = 0;
    cout << "\n--- SIMPLE ITERATION METHOD (x0 = " << x0 << ") ---" << endl;
    do {
        iter++;
        x_new = x_old - lambda * f(x_old);
        delta = fabs(x_new - x_old);
        cout << "Step " << iter << ": x = " << fixed << setprecision(6) << x_new << " | d = " << delta << endl;
        x_old = x_new;
    } while (delta > eps);
    cout << "Total iterations: " << iter << endl;
}

void runNewton(double x0, double eps) {
    double x_old = x0, x_new, delta;
    int iter = 0;
    cout << "\n--- NEWTON METHOD (x0 = " << x0 << ") ---" << endl;
    do {
        iter++;
        x_new = x_old - f(x_old) / f_prime(x_old);
        delta = fabs(x_new - x_old);
        cout << "Step " << iter << ": x = " << fixed << setprecision(6) << x_new << " | d = " << delta << endl;
        x_old = x_new;
    } while (delta > eps);
    cout << "Total iterations: " << iter << endl;
}

int main() {
    double a, b, eps, lambda;

    cout << "=== Root Calculation (Optimized) ===" << endl;

    cout << "Enter a: "; cin >> a;
    cout << "Enter b: "; cin >> b;
    cout << "Enter eps: "; cin >> eps;
    cout << "Enter lambda: "; cin >> lambda;

    double x0_mid = (a + b) / 2.0;
    runIteration(x0_mid, eps, lambda);

    double x0_left = a;
    runNewton(x0_left, eps);

    return 0;
}