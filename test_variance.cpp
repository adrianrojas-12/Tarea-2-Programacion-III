#include <iostream>
#include <vector>
#include <string>
#include "main.cpp"

using namespace std;

int main() {
    // Compila:
    vector<double> vd = {1.0, 2.0, 3.0};
    cout << "Varianza double: " << core_numeric::variance(vd) << endl;

    // No compila:
    // vector<string> vs = {"hola", "mundo"};
    // core_numeric::variance(vs);
    // explicacion: falla porque string no tiene Addable (no tiene resta) ni Divisible

    return 0;
}