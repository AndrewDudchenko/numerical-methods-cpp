#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    int choice;
    int n, m;

    // Використовуємо звичайні масиви
    double x[100];
    double y[100];

    cout << "1 - My data (Variant 3)" << endl;
    cout << "2 - Manual input" << endl;
    cout << "Choice: ";
    cin >> choice;

    if (choice == 1) {
        n = 9;
        m = 1;
        // Заповнюємо масив вручну
        double temp_x[9] = { 1, 10, 20, 30, 40, 50, 60, 70, 80 };
        double temp_y[9] = { 33.5, 37, 41.2, 46.1, 50, 52.9, 56.8, 64.3, 69.9 };
        for (int i = 0; i < n; i++) {
            x[i] = temp_x[i];
            y[i] = temp_y[i];
        }
        cout << "Data loaded." << endl;
    }
    else {
        cout << "Enter n: ";
        cin >> n;
        cout << "Enter x values:" << endl;
        for (int i = 0; i < n; i++) cin >> x[i];
        cout << "Enter y values:" << endl;
        for (int i = 0; i < n; i++) cin >> y[i];
        m = 1;
    }

    // --- КРОК 1: Середні значення ---
    double sum_x = 0, sum_ln_x = 0, sum_1_x = 0;
    double sum_y = 0, sum_ln_y = 0, sum_1_y = 0;

    for (int i = 0; i < n; i++) {
        sum_x += x[i];
        sum_ln_x += log(x[i]);
        sum_1_x += 1.0 / x[i];

        sum_y += y[i];
        sum_ln_y += log(y[i]);
        sum_1_y += 1.0 / y[i];
    }

    double x_ap = sum_x / n;
    double x_geom = exp(sum_ln_x / n);
    double x_garm = n / sum_1_x;

    double y_ap = sum_y / n;
    double y_geom = exp(sum_ln_y / n);
    double y_garm = n / sum_1_y;

    // Розрахунок загальної дисперсії для R^2 (використовується для всіх функцій)
    double ss_tot = 0;
    for (int i = 0; i < n; i++) {
        ss_tot += pow(y[i] - y_ap, 2);
    }

    // --- КРОК 2: Перевірка 9 функцій та розрахунок R^2 для кожної ---
    int best_func = 1;
    double min_k = 1000000;

    // Масиви для збереження коефіцієнтів, щоб не рахувати їх двічі
    double a0_all[10], a1_all[10];

    cout << fixed << setprecision(5);
    cout << endl;
    cout << left << setw(4) << "No"
        << setw(10) << "x_cp"
        << setw(10) << "y_cp"
        << setw(10) << "y_hat"
        << setw(12) << "K"
        << setw(12) << "R^2" << endl;
    cout << "----------------------------------------------------------" << endl;

    for (int i = 1; i <= 9; i++) {
        double x_cp = 0, y_cp = 0;

        // 1. Вибір середнього значення
        if (i == 1) { x_cp = x_ap;   y_cp = y_ap; }
        else if (i == 2) { x_cp = x_geom; y_cp = y_ap; }
        else if (i == 3) { x_cp = x_garm; y_cp = y_ap; }
        else if (i == 4) { x_cp = x_ap;   y_cp = y_geom; }
        else if (i == 5) { x_cp = x_geom; y_cp = y_geom; }
        else if (i == 6) { x_cp = x_garm; y_cp = y_geom; }
        else if (i == 7) { x_cp = x_ap;   y_cp = y_garm; }
        else if (i == 8) { x_cp = x_geom; y_cp = y_garm; }
        else if (i == 9) { x_cp = x_garm; y_cp = y_garm; }

        // 2. Лінійна інтерполяція для K
        double y_hat = 0;
        for (int j = 0; j < n - 1; j++) {
            if (x_cp >= x[j] && x_cp <= x[j + 1]) {
                y_hat = y[j] + (y[j + 1] - y[j]) * (x_cp - x[j]) / (x[j + 1] - x[j]);
                break;
            }
        }
        double k = abs((y_cp - y_hat) / y_hat);

        // 3. Лінеаризація та МНК для обчислення R^2
        double X_lin[100], Y_lin[100];
        for (int j = 0; j < n; j++) {
            if (i == 1) { X_lin[j] = x[j];        Y_lin[j] = y[j]; }
            else if (i == 2) { X_lin[j] = log(x[j]);   Y_lin[j] = y[j]; }
            else if (i == 3) { X_lin[j] = 1.0 / x[j];  Y_lin[j] = y[j]; }
            else if (i == 4) { X_lin[j] = x[j];        Y_lin[j] = log(y[j]); }
            else if (i == 5) { X_lin[j] = log(x[j]);   Y_lin[j] = log(y[j]); }
            else if (i == 6) { X_lin[j] = 1.0 / x[j];  Y_lin[j] = log(y[j]); }
            else if (i == 7) { X_lin[j] = x[j];        Y_lin[j] = 1.0 / y[j]; }
            else if (i == 8) { X_lin[j] = log(x[j]);   Y_lin[j] = 1.0 / y[j]; }
            else if (i == 9) { X_lin[j] = 1.0 / x[j];  Y_lin[j] = 1.0 / y[j]; }
        }

        double sum_X = 0, sum_Y = 0, sum_XY = 0, sum_X2 = 0;
        for (int j = 0; j < n; j++) {
            sum_X += X_lin[j];
            sum_Y += Y_lin[j];
            sum_XY += X_lin[j] * Y_lin[j];
            sum_X2 += X_lin[j] * X_lin[j];
        }

        double A1 = (n * sum_XY - sum_X * sum_Y) / (n * sum_X2 - sum_X * sum_X);
        double A0 = (sum_Y - A1 * sum_X) / n;

        double a0 = 0, a1 = 0;
        if (i == 1 || i == 2 || i == 3) { a0 = A0;      a1 = A1; }
        else if (i == 4) { a0 = exp(A0); a1 = exp(A1); }
        else if (i == 5) { a0 = exp(A0); a1 = A1; }
        else if (i == 6 || i == 7 || i == 8) { a0 = A0;      a1 = A1; }
        else if (i == 9) { a0 = A1;      a1 = A0; }

        a0_all[i] = a0;
        a1_all[i] = a1;

        // 4. Обчислення для R^2
        double ss_res = 0;
        for (int j = 0; j < n; j++) {
            double y_pred = 0;
            if (i == 1)      y_pred = a0 + a1 * x[j];
            else if (i == 2) y_pred = a0 + a1 * log(x[j]);
            else if (i == 3) y_pred = a0 + a1 / x[j];
            else if (i == 4) y_pred = a0 * pow(a1, x[j]);
            else if (i == 5) y_pred = a0 * pow(x[j], a1);
            else if (i == 6) y_pred = exp(a0 + a1 / x[j]);
            else if (i == 7) y_pred = 1.0 / (a0 + a1 * x[j]);
            else if (i == 8) y_pred = 1.0 / (a0 + a1 * log(x[j]));
            else if (i == 9) y_pred = x[j] / (a0 + a1 * x[j]);

            ss_res += pow(y[j] - y_pred, 2);
        }

        double R2 = 1.0 - (ss_res / ss_tot);

        cout << left << setw(4) << i
            << setw(10) << x_cp
            << setw(10) << y_cp
            << setw(10) << y_hat
            << setw(12) << k
            << setw(12) << R2 << endl;

        // Пошук найкращої (за найменшим K)
        if (k < min_k) {
            min_k = k;
            best_func = i;
        }
    }

    // --- КРОК 3: Рекомендація та вибір користувача ---
    cout << "----------------------------------------------------------" << endl;
    cout << "RECOMMENDATION: Function No " << best_func << " is the best! (Min K = " << min_k << ")" << endl;
    cout << "----------------------------------------------------------" << endl;

    int chosen_func;
    cout << "Enter the number of the function you want to use (1-9): ";
    cin >> chosen_func;

    // Беремо коефіцієнти для обраної функції
    double a0 = a0_all[chosen_func];
    double a1 = a1_all[chosen_func];

    // --- КРОК 4: Детальний розрахунок для обраної функції ---
    double ss_res_final = 0;

    cout << "\nDetailed calculation for Function " << chosen_func << ":" << endl;
    cout << left << setw(10) << "x"
        << setw(10) << "y"
        << setw(12) << "y_pred"
        << setw(16) << "(y-y_pred)^2"
        << setw(16) << "(y-y_mean)^2" << endl;
    cout << "----------------------------------------------------------------" << endl;

    for (int i = 0; i < n; i++) {
        double y_pred = 0;

        if (chosen_func == 1)      y_pred = a0 + a1 * x[i];
        else if (chosen_func == 2) y_pred = a0 + a1 * log(x[i]);
        else if (chosen_func == 3) y_pred = a0 + a1 / x[i];
        else if (chosen_func == 4) y_pred = a0 * pow(a1, x[i]);
        else if (chosen_func == 5) y_pred = a0 * pow(x[i], a1);
        else if (chosen_func == 6) y_pred = exp(a0 + a1 / x[i]);
        else if (chosen_func == 7) y_pred = 1.0 / (a0 + a1 * x[i]);
        else if (chosen_func == 8) y_pred = 1.0 / (a0 + a1 * log(x[i]));
        else if (chosen_func == 9) y_pred = x[i] / (a0 + a1 * x[i]);

        double dev_res = pow(y[i] - y_pred, 2);
        double dev_tot = pow(y[i] - y_ap, 2);

        ss_res_final += dev_res;

        cout << left << setw(10) << x[i]
            << setw(10) << y[i]
            << setw(12) << y_pred
            << setw(16) << dev_res
            << setw(16) << dev_tot << endl;
    }

    // Фінальні критерії
    double final_R2 = 1.0 - (ss_res_final / ss_tot);
    double F = (final_R2 / (1.0 - final_R2)) * ((n - m - 1.0) / m);

    cout << endl << "Results:" << endl;
    cout << "a0 = " << a0 << endl;
    cout << "a1 = " << a1 << endl;
    cout << "R^2 = " << final_R2 << endl;
    cout << "F = " << F << endl;

    return 0;
}