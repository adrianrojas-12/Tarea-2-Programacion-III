#include <iostream>
#include <vector>
#include "main.cpp"

using namespace std;

struct Punto {
    double x;
    Punto operator+(const Punto& other) const { return {x + other.x}; }
    Punto operator-(const Punto& other) const { return {x - other.x}; }
    Punto operator/(size_t n) const { return {x / n}; }
};

int main() {
    // Compila:
    vector<double> vd = {10.0, 20.0, 30.0};
    cout << "Promedio double: " << core_numeric::mean(vd) << endl;

    vector<Punto> vp = {{10.0}, {20.0}};
    cout << "Promedio Punto: " << core_numeric::mean(vp).x << endl;

    // No compila:
    // vector<char> vc = {'a', 'b'};
    // core_numeric::mean(vc);
    // Explicacion: falla porque char no cuenta con Divisible

    return 0;
}