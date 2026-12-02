// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 3

#include <iostream>
using namespace std;

long long fibonacci(int n);

int main()
{
    int n;
    cout << "Ingrese el valor de n: ";
    cin >> n;
    cout << "El " << n << "-esimo termino de Fibonacci es: " << fibonacci(n) << endl;
    return 0;
}

long long fibonacci(int n)
{
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}
