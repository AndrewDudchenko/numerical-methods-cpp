#include <iostream>
#include <vector>

using namespace std;

// Допоміжна функція для обчислення факторіала (потрібна для Ньютона)
double factorial(int n) {
    double fact = 1.0;
    for (int i = 1; i <= n; ++i) {
        fact *= i;
    }
    return fact;
}

// Метод Лагранжа
double lagrange(const vector<double>& X, const vector<double>& Y, double x_target) {
    double result = 0.0;
    int n = X.size();
    // Реалізація суми
    for (int i = 0; i < n; i++) {
        double l_i = 1.0;
        // Реалізація добутку
        for (int j = 0; j < n; j++) {
            if (i != j) {
                l_i *= (x_target - X[j]) / (X[i] - X[j]);
            }
        }
        result += Y[i] * l_i;
    }
    return result;
}

// Друга формула Ньютона
double newtonSecond(const vector<double>& x, const vector<double>& y, double x_target) {
    int n = x.size();
    double h = x[1] - x[0];

    // Побудова таблиці скінченних різниць
    vector<vector<double>> diff(n, vector<double>(n));
    for (int i = 0; i < n; i++) diff[i][0] = y[i];

    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            diff[i][j] = diff[i + 1][j - 1] - diff[i][j - 1];
        }
    }

    // Обчислення за формулою
    double t = (x_target - x[n - 1]) / h;
    double result = diff[n - 1][0];
    double t_term = 1.0;

    for (int j = 1; j < n; j++) {
        t_term *= (t + (j - 1));
        result += (t_term / factorial(j)) * diff[n - 1 - j][j];
    }
    return result;
}

int main() {
    vector<double> X = { 0.0, 1.0, 2.0, 3.0, 4.0 };
    vector<double> Y = { 0.5, 2.0, 7.5, 20.0, 42.5 };
    bool keepRunning = true;

    while (keepRunning) {
        double x_target;
        while (true) {
            cout << "Enter x: ";
            cin >> x_target;
            if (cin.fail()) {
                cout << "Error: Invalid input!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else if (x_target < X.front() || x_target > X.back()) {
                cout << "Error: x is out of range! Please enter a value between " << X.front() << " and " << X.back() << "." << endl;
            }
            else {
                break;
            }

        }


        // Зчитування вибору користувача
        int choice;
        double result = 0.0;

        while (true) {
            cout << "Choose the interpolation method:" << endl;
            cout << "1 - Lagrange polynomial" << endl;
            cout << "2 - Newton's Second Interpolation Formula" << endl;
            cout << "Your choice (1 or 2): ";
            cin >> choice;

            // 3. Обробка вибору
            if (cin.fail()) {
                cout << "Error: Invalid input!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else if (choice == 1) {
                cout << "You chose: Lagrange Method" << endl;
                result = lagrange(X, Y, x_target);
                break;
            }
            else if (choice == 2) {
                cout << "You chose: Newton's Second Formula" << endl;
                result = newtonSecond(X, Y, x_target);
                break;
            }
            else {
                cout << "Error: Invalid choice! Please enter 1 or 2." << endl;
            }

        }

        // Виведення результату
        cout << "------------------------------------------" << endl;
        cout << "Target point x = " << x_target << endl;
        cout << "Calculated value y = " << result << endl;
        cout << "------------------------------------------" << endl;

        char userAns;
        while (true) {
            cout << "Do you want to continue? (y/n): ";
            cin >> userAns;

            if (userAns == 'y' || userAns == 'Y') {
                cout << "\n==========================================\n\n";
                break;
            }
            else if (userAns == 'n' || userAns == 'N') {
                keepRunning = false;
                break;
            }
            else {
                cout << "Error: Invalid input! Please enter 'y' or 'n'." << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
    }
    return 0;
}