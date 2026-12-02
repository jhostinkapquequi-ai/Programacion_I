// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 7

// Q(n) = 1^2 + 2^2 + 3^2 + ... + n^2
#include <iostream>
using namespace std;

long long Q(int n);

int main()
{
    int n;
    cout << "Ingrese n: ";
    cin >> n;
    cout << "Q(" << n << ") = " << Q(n) << endl;
    return 0;
}

long long Q(int n)
{
    if (n <= 1)                      // caso base: Q(1) = 1
        return 1;
    return (long long)n * n + Q(n - 1);
}
