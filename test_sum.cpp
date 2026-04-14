#include <iostream>
#include <vector>
#include "main.cpp"

using namespace std;

struct Punto {
    double x;
    Punto operator+(const Punto& other) const { return {x + other.x}; }
    Punto operator-(const Punto& other) const { return {x - other.x}; }
};

int main() {
    // Compila:
    vector<int> vi = {1, 2, 3};
    cout << "Suma int: " << core_numeric::sum(vi) << endl;

    vector<Punto> vp = {{1.5}, {2.5}};
    cout << "Suma Punto: " << core_numeric::sum(vp).x << endl;

    // nNo compila:
    // vector<bool> vb = {true, false};
    // core_numeric::sum(vb);
    // Falla porque bool no cuenta con el concepto Addable
    // que requiere que la suma de dos tipos T devuelva el mismo tipo T

    return 0;
}
