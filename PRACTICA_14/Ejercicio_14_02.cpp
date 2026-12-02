// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 2

#include <iostream>
using namespace std;

double potencia(double a, int n);

int main()
{
    double a;
    int n;
    cout << "Ingrese la base: ";
    cin >> a;
    cout << "Ingrese el exponente (entero): ";
    cin >> n;
    cout << a << "^" << n << " = " << potencia(a, n) << endl;
    return 0;
}

double potencia(double a, int n)
{
    if (n == 0)                       // caso base
        return 1;
    if (n < 0)                        // exponente negativo
        return 1.0 / potencia(a, -n);
    return a * potencia(a, n - 1);    // paso recursivo
}
