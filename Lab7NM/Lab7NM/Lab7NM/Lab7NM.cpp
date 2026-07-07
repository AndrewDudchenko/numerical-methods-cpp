#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>

using namespace std;

double f(double x, double y) {
    return 0.2 * x + y * y;
}

double rk4(double x, double y, double h) {
    double k1 = f(x, y);
    double k2 = f(x + h / 2.0, y + (h / 2.0) * k1);
    double k3 = f(x + h / 2.0, y + (h / 2.0) * k2);
    double k4 = f(x + h, y + h * k3);
    return y + (h / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4);
}

int main() {
    double x0, y0, x_end, eps;
    int choice;

    cout << "--- 4th Order Runge-Kutta Method ---" << endl;
    cout << "1. Use default task data (x0=0, y0=0.1, x_end=1, eps=0.00001)" << endl;
    cout << "2. Enter custom data manually" << endl;
    cout << "Your choice: ";
    cin >> choice;

    if (choice == 1) {
        x0 = 0.0;
        y0 = 0.1;
        x_end = 1.0;
        eps = 0.00001;
    }
    else if (choice == 2) {
        cout << "--- Custom Data Entry ---" << endl;
        cout << "Enter x0: "; cin >> x0;
        cout << "Enter y0: "; cin >> y0;
        cout << "Enter x_end: "; cin >> x_end;
        cout << "Enter eps: "; cin >> eps;
    }
    else {
        cout << "Invalid choice.";
        return 1;
    }

    if (eps <= 0 || x_end <= x0) {
        cout << " Invalid parameters." << endl;
        return 1;
    }

    double h = x_end - x0;

    vector<pair<double, double>> graph_points;
    bool precision_achieved = false;

    while (h > 1e-6 && !precision_achieved) {
        graph_points.clear();

        cout << "\n--- Testing step h = " << fixed << setprecision(6) << h << " ---" << endl;
        cout << setw(10) << "x"
            << setw(20) << "y (step h)"
            << setw(20) << "y (step h/2)"
            << setw(22) << "Error (Runge)" << endl;
        cout << "------------------------------------------------------------------------" << endl;

        double x = x0;
        double y_h = y0;
        double y_half_h = y0;

        graph_points.push_back({ x, y_h });

        cout << fixed << setprecision(9)
            << setw(10) << x
            << setw(20) << y_h
            << setw(20) << y_half_h
            << setw(22) << 0.0 << endl;

        precision_achieved = true;

        while (x < x_end - h / 10.0) {
            double y_next_h = rk4(x, y_h, h);
            double y_mid = rk4(x, y_half_h, h / 2.0);
            double y_next_half = rk4(x + h / 2.0, y_mid, h / 2.0);
            double error = abs(y_next_h - y_next_half) / 15.0;

            x += h;
            y_h = y_next_h;
            y_half_h = y_next_half;

            graph_points.push_back({ x, y_h });

            cout << fixed << setprecision(9)
                << setw(10) << x
                << setw(20) << y_h
                << setw(20) << y_half_h
                << scientific << setprecision(8)
                << setw(22) << error << endl;

            if (error > eps) {
                cout << "STEP REJECTED: At point x = " << fixed << setprecision(5) << x
                    << " the error " << scientific << setprecision(8) << error
                    << " > eps (" << eps << ")." << endl;
                cout << "Halving step h from " << fixed << setprecision(6) << h
                    << " to " << h / 2.0 << " and restarting...\n" << endl;

                precision_achieved = false;
                h = h / 2.0;
                break;
            }
        }
    }

    if (precision_achieved) {
        cout << "=== FINAL ANSWER ===" << endl;
        cout << "Best step size found: h = " << fixed << setprecision(6) << h << endl;
        cout << "Calculated coordinate points (x, y):" << endl;

        for (size_t i = 0; i < graph_points.size(); i++) {
            cout << "Point " << i << ": ("
                << fixed << setprecision(5) << graph_points[i].first << ", "
                << fixed << setprecision(9) << graph_points[i].second << ")" << endl;
        }
        cout << "===============================================================" << endl;
    }
    else {
        cout << "Failed to achieve required precision." << endl;
    }

    return 0;
}