#include <iostream>
#include "main.cpp"

using namespace std;

int main() {
    cout << "Suma variadic: " << core_numeric::sum_variadic(1, 2, 3, 4) << endl;
    cout << "Promedio variadic: " << core_numeric::mean_variadic(10.0, 20.0, 30.0) << endl;
    cout << "Varianza variadic: " << core_numeric::variance_variadic(1.0, 2.0, 3.0, 4.0) << endl;

    // No compila:
    // core_numeric::mean_variadic(1, 2, 3);
    // Falla porque int / size_t devuelve long long y se pide un same_as<int>

    return 0;
}