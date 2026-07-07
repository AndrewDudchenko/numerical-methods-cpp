#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <string>

using namespace std;

// Задані функції з диференціального рівняння y'' + xy' + y = x + 1
double p(double x) { return x; }
double q(double x) { return 1.0; }
double f(double x) { return x + 1.0; }

// Метод прогонки
vector<double> Progonka(int n, double a_val, double b_val, double alpha1, double alpha2, double A, double beta1, double beta2, double B) {
    double h = (b_val - a_val) / n;

    vector<double> x(n + 1), y(n + 1);
    vector<double> a(n + 1), b(n + 1), c(n + 1), d(n + 1);

    for (int i = 0; i <= n; i++) x[i] = a_val + i * h;

    // Крайові умови та апроксимація
    b[0] = h * alpha1 - alpha2;
    c[0] = alpha2;
    d[0] = h * A;

    for (int i = 1; i < n; i++) {
        a[i] = 1.0 - (h * p(x[i])) / 2.0;
        b[i] = h * h * q(x[i]) - 2.0;
        c[i] = 1.0 + (h * p(x[i])) / 2.0;
        d[i] = h * h * f(x[i]);
    }

    a[n] = -beta2;
    b[n] = h * beta1 + beta2;
    d[n] = h * B;

    // Прямий хід прогонки
    vector<double> P(n + 1), Q(n + 1);
    P[0] = -c[0] / b[0];
    Q[0] = d[0] / b[0];

    for (int i = 1; i < n; i++) {
        double denominator = b[i] + a[i] * P[i - 1];
        P[i] = -c[i] / denominator;
        Q[i] = (d[i] - a[i] * Q[i - 1]) / denominator;
    }

    // Зворотний хід прогонки
    y[n] = (d[n] - a[n] * Q[n - 1]) / (b[n] + a[n] * P[n - 1]);
    for (int i = n - 1; i >= 0; i--) {
        y[i] = P[i] * y[i + 1] + Q[i];
    }

    return y;
}

int main() {
    double a_val, b_val, h;
    double alpha1, alpha2, A;
    double beta1, beta2, B;
    int choice;

    // Меню вибору введення даних
    cout << "1. Use default task data" << endl;
    cout << "2. Enter custom data manually" << endl;
    cout << "Your choice: ";
    cin >> choice;

    if (choice == 1) {
        a_val = 0.5; b_val = 0.8; h = 0.1;
        alpha1 = 1.0; alpha2 = 2.0; A = 1.0;
        beta1 = 0.0; beta2 = 1.0; B = 1.2;
    }
    else if (choice == 2) {
        cout << "--- Custom Data Entry ---" << endl;
        cout << "Enter start of interval (a): "; cin >> a_val;
        cout << "Enter end of interval (b): "; cin >> b_val;
        cout << "Enter initial step (h): "; cin >> h;
        cout << "Enter alpha1: "; cin >> alpha1;
        cout << "Enter alpha2: "; cin >> alpha2;
        cout << "Enter A: "; cin >> A;
        cout << "Enter beta1: "; cin >> beta1;
        cout << "Enter beta2: "; cin >> beta2;
        cout << "Enter B: "; cin >> B;
        cout << "-------------------------" << endl;
    }
    else {
        cout << "Invalid choice. Exiting." << endl;
        return 1;
    }

    // Перевірка на коректність введених даних
    if (h <= 0 || b_val <= a_val) {
        cout << "Invalid interval or step size parameters. Exiting." << endl;
        return 1;
    }

    int n = round((b_val - a_val) / h);

    // ДОДАТКОВИЙ ЗАХИСТ: метод скінченних різниць вимагає хоча б 2 кроки (n >= 2)
    if (n < 2) {
        cout << "Error: Step size (h) is too large for this interval! n must be >= 2." << endl;
        return 1;
    }

    //Результати для базового кроку(h)
    vector<double> y = Progonka(n, a_val, b_val, alpha1, alpha2, A, beta1, beta2, B);
    vector<double> y2 = Progonka(n * 2, a_val, b_val, alpha1, alpha2, A, beta1, beta2, B);

    cout << endl << "Table 1. Results for the initial step (h = " << h << ") and error estimation" << endl;
    cout << "------------------------------------------------------------------------" << endl;
    cout << left << setw(10) << "x" << " | "
        << setw(16) << "y (step h)" << " | "
        << setw(16) << "y (step h/2)" << " | "
        << "Runge Error" << endl;
    cout << "------------------------------------------------------------------------" << endl;

    cout << fixed << setprecision(5);
    double initial_max_err = 0;

    for (int i = 0; i <= n; i++) {
        double current_x = a_val + i * h;
        double error = abs(y[i] - y2[i * 2]);
        if (error > initial_max_err) initial_max_err = error;

        cout << left << setw(10) << current_x << " | "
            << setw(16) << y[i] << " | "
            << setw(16) << y2[i * 2] << " | "
            << error << endl;
    }
    cout << "------------------------------------------------------------------------" << endl;
    cout << "Maximum error for the initial step: " << initial_max_err << endl << endl;

    // Автоматичне уточнення сітки
    double eps = 0.001;
    cout << "Table 2. Automatic refinement (Target eps = " << eps << ")" << endl;
    cout << "------------------------------------------------------------------------" << endl;
    cout << left << setw(18) << "Base Grid (N)" << " | "
        << setw(20) << "Double Grid (2N)" << " | "
        << setw(20) << "Max Error" << " | "
        << "Condition (<= 0.001)" << endl;
    cout << "------------------------------------------------------------------------" << endl;

    int n_curr = n;
    double max_err = 1.0;
    vector<double> final_y;
    int final_n = n_curr;

    while (true) {
        int n_double = n_curr * 2;
        vector<double> y_curr = Progonka(n_curr, a_val, b_val, alpha1, alpha2, A, beta1, beta2, B);
        vector<double> y_half = Progonka(n_double, a_val, b_val, alpha1, alpha2, A, beta1, beta2, B);

        max_err = 0.0;
        for (int i = 0; i <= n_curr; i++) {
            double err = abs(y_curr[i] - y_half[i * 2]);
            if (err > max_err) max_err = err;
        }

        string condition = (max_err <= eps) ? "Yes" : "No";

        cout << left << setw(18) << n_curr << " | "
            << setw(20) << n_double << " | "
            << setw(20) << max_err << " | "
            << condition << endl;

        if (max_err <= eps) {
            final_y = y_curr;
            final_n = n_curr;
            break;
        }
        else {
            n_curr = n_double;
        }
    }
    cout << "------------------------------------------------------------------------" << endl;

    cout << "=== FINAL COORDINATES (x, y) FOR N = " << final_n << " ===" << endl;
    cout << left << setw(10) << "x" << " | " << "y" << endl;
    cout << "------------------------" << endl;

    double final_h = (b_val - a_val) / final_n;
    for (int i = 0; i <= final_n; i++) {
        double current_x = a_val + i * final_h;
        cout << left << setw(10) << current_x << " | " << final_y[i] << endl;
    }
    cout << "------------------------" << endl;

    return 0;
}