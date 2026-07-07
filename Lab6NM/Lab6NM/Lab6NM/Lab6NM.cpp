#include <iostream>
#include <cmath>
#include <iomanip>

double f(double x) {
	return std::sqrt(1 + std::pow(x, 3));
}

double simple_simpson(double a, double b) {
    double n = 2.0;
    double h = (b - a) / n;
    double y0 = f(a);
    double y1 = f(a + h);
    double y2 = f(b);
    return (h / 3.0) * (y0 + 4.0 * y1 + y2);
}

double composite_simpson(double a, double b, int n) {
    double h = (b - a) / n;
    int m = n / 2;
    double y0 = f(a);
    double yn = f(b);

    double sum_even = 0;
    for (int i = 1; i <= m - 1; i++) {
        sum_even += f(a + 2 * i * h);
    }

    double sum_odd = 0;
    for (int i = 0; i <= m - 1; i++) {
        sum_odd += f(a + (2 * i + 1) * h);
    }

    return (h / 3.0) * (y0 + yn + 2.0 * sum_even + 4.0 * sum_odd);
}

int main() {
    double a, b, e;
    std::cout << "Enter a and b: ";
    std::cin >> a >> b;
    std::cout << "Enter e: ";
    std::cin >> e;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "\n----------------------------------------------------" << std::endl;
    std::cout << std::left << std::setw(8) << "n"
        << "| " << std::setw(16) << "Integral Value"
        << "| Runge Error" << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;

	int n = 2; // Початкова кількість відрізків
    double I_old = simple_simpson(a, b);
    double I_new, error;

    std::cout << std::left << std::setw(8) << n
        << "| " << std::setw(16) << I_old
        << "|  -  " << std::endl;

    while (true) {
        n *= 2; // n стає 4, 8, 16...
        // Наступні наближення за складеною формулою
        I_new = composite_simpson(a, b, n);

        // Оцінка похибки за правилом Рунге
        error = abs(I_new - I_old) / 15.0;

        std::cout << std::left << std::setw(8) << n
            << "| " << std::setw(16) << I_new
            << "| " << error << std::endl;

        if (error <= e) {
            break;
        }
        I_old = I_new;
    }

    std::cout << "----------------------------------------------------" << std::endl;
    std::cout << "Final aproximate Result: " << std::setprecision(6) << I_old << std::endl;
    std::cout << "Accuracy reached with n = " << n/2 << std::endl;

    return 0;
}