#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    int n;
    double eps;

    // 1. ВВЕДЕННЯ ДАНИХ КОРИСТУВАЧЕМ
    cout << "Enter the size of the matrix (n): ";
    cin >> n;

    cout << "Enter the desired precision (0.0001): ";
    cin >> eps;

    vector<vector<double>> A(n, vector<double>(n));
    vector<double> B(n);

    cout << "\nEnter the elements of matrix A (" << n << "x" << n << ") row by row:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    cout << "\nEnter the elements of vector B (" << n << " elements):\n";
    for (int i = 0; i < n; i++) {
        cin >> B[i];
    }

    // 2. СТВОРЕННЯ ЕКВІВАЛЕНТНОЇ СИСТЕМИ (Матриці alpha та beta)
    vector<vector<double>> alpha(n, vector<double>(n, 0.0));
    vector<double> beta(n, 0.0);

    for (int i = 0; i < n; i++) {
        // Перевірка для запобігання діленню на нуль
        if (A[i][i] == 0) {
            cout << "\nError: Zero on the main diagonal at row " << i + 1
                << ". Please reorder your equations to ensure non-zero diagonal elements." << endl;
            return 1;
        }

        beta[i] = B[i] / A[i][i];
        for (int j = 0; j < n; j++) {
            if (i == j) {
                alpha[i][j] = 0.0;
            }
            else {
                alpha[i][j] = -A[i][j] / A[i][i];
            }
        }
    }

    // Налаштування виводу (4 знаки після коми)
    cout << fixed << setprecision(4);
    cout << "\n========================================\n";

    // 3. МЕТОД ПРОСТИХ ІТЕРАЦІЙ

    vector<double> X_simple = beta; // Початкове наближення
    double max_diff_simple = 1.0;
    int iter_simple = 0;

    while (max_diff_simple > eps) {
        vector<double> X_new(n, 0.0);
        max_diff_simple = 0.0;

        for (int i = 0; i < n; i++) {
            double sum = 0.0;
            for (int j = 0; j < n; j++) {
                sum += alpha[i][j] * X_simple[j];
            }
            X_new[i] = beta[i] + sum;

            // Знаходження максимальної різниці (похибки)
            if (abs(X_new[i] - X_simple[i]) > max_diff_simple) {
                max_diff_simple = abs(X_new[i] - X_simple[i]);
            }
        }
        X_simple = X_new; // Оновлюємо вектор
        iter_simple++;
    }

    cout << "--- Simple Iteration Method ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << "x[" << i + 1 << "] = " << X_simple[i] << endl;
    }
    cout << "Iterations: " << iter_simple << "\n\n";

    // 4. МЕТОД ЗЕЙДЕЛЯ

    vector<double> X_seidel = beta; // Початкове наближення
    double max_diff_seidel = 1.0;
    int iter_seidel = 0;

    while (max_diff_seidel > eps) {
        max_diff_seidel = 0.0;
        vector<double> X_old = X_seidel; // Зберігаємо старі значення для перевірки похибки

        for (int i = 0; i < n; i++) {
            double sum = 0.0;
            for (int j = 0; j < n; j++) {
                // Метод Зейделя одразу використовує найсвіжіші (оновлені) значення X_seidel
                sum += alpha[i][j] * X_seidel[j];
            }
            X_seidel[i] = beta[i] + sum;

            // Знаходження максимальної різниці
            if (abs(X_seidel[i] - X_old[i]) > max_diff_seidel) {
                max_diff_seidel = abs(X_seidel[i] - X_old[i]);
            }
        }
        iter_seidel++;
    }

    cout << "--- Seidel Method ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << "x[" << i + 1 << "] = " << X_seidel[i] << endl;
    }
    cout << "Iterations: " << iter_seidel << endl;
    cout << "========================================\n";

    return 0;
}