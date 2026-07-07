#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// Функції вихідної системи рівнянь
double f1(double x, double y, double z) { return x * x + y * y - z - 1.7; }
double f2(double x, double y, double z) { return 2 * x + y * y + 2 * z * z - 3.18; }
double f3(double x, double y, double z) { return 3 * x * x - y + z * z - 2.09; }

// Компоненти градієнта (частинні похідні цільової функції U)
double dUdx(double x, double y, double z) {
    return 2 * (f1(x, y, z) * 2 * x + f2(x, y, z) * 2 + f3(x, y, z) * 6 * x);
}

double dUdy(double x, double y, double z) {
    return 2 * (f1(x, y, z) * 2 * y + f2(x, y, z) * 2 * y + f3(x, y, z) * (-1.0));
}

double dUdz(double x, double y, double z) {
    return 2 * (f1(x, y, z) * (-1.0) + f2(x, y, z) * 4 * z + f3(x, y, z) * 2 * z);
}

int main() {
    double x, y, z, lambda, eps;

    // --- Блок введення даних ---
    cout << "Enter initial guesses (x y z): ";
    cin >> x >> y >> z;
    cout << "Enter step size (lambda, e.g., 0.00001): ";
    cin >> lambda;
    cout << "Enter precision (eps, e.g., 0.0001): ";
    cin >> eps;

    double err = 1.0;
    long long step_count = 0; // Перейменовано з iteration

    cout << fixed << setprecision(6);
    cout << "Starting gradient descent..." << endl;

    while (err > eps) {
        double gx = dUdx(x, y, z);
        double gy = dUdy(x, y, z);
        double gz = dUdz(x, y, z);

        // Критерій зупинки: максимальна за модулем компонента градієнта
        err = max({ abs(gx), abs(gy), abs(gz) });

        // Крок градієнтного спуску
        x = x - lambda * gx;
        y = y - lambda * gy;
        z = z - lambda * gz;

        step_count++;

        // Вивід прогресу кожні 50 000 кроків
        if (step_count % 50000 == 0) {
            cout << "Step: " << step_count << " | x: " << x << " y: " << y << " z: " << z << " | Err: " << err << endl;
        }

        // Захист від нескінченного циклу
        if (step_count > 2000000) {
            cout << "Step limit exceeded!" << endl;
            break;
        }
    }

    cout << "=========================================" << endl;
    cout << "Result found in " << step_count << " steps:" << endl;
    cout << "x = " << x << endl;
    cout << "y = " << y << endl;
    cout << "z = " << z << endl;
    cout << "Final gradient norm: " << err << endl;
    cout << "=========================================" << endl;

    return 0;
}