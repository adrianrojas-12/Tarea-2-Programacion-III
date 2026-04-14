#include <iostream>
#include <vector>
#include <string>
#include "main.cpp"

using namespace std;

struct Punto {
    double x;
    bool operator<(const Punto& other) const { return x < other.x; }
};

int main() {
    // Compila:
    vector<int> vi = {10, 50, 20};
    cout << "Max int: " << core_numeric::max(vi) << endl;

    vector<Punto> vp = {{1.5}, {5.5}, {2.5}};
    cout<< "Max Punto: " << core_numeric::max(vp).x << endl;

    // No compila:
    // vector<string> vs = {"hola", "mundo"};
    // core_numeric::max(vs);
    // Explicacion: falla porque el concepto Comparable bloquea
    // el tipo string

    return 0;
}