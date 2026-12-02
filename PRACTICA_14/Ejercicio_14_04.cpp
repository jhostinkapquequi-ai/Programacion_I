// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 4

#include <iostream>
using namespace std;

int mcd(int m, int n);

int main()
{
    int a, b;
    cout << "Ingrese el primer numero: ";
    cin >> a;
    cout << "Ingrese el segundo numero: ";
    cin >> b;
    cout << "El MCD de " << a << " y " << b << " es: " << mcd(a, b) << endl;
    return 0;
}

int mcd(int m, int n)
{
    if (n == 0)                // caso base
        return m;
    return mcd(n, m % n);      // algoritmo de Euclides
}
