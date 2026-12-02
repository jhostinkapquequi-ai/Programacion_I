// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 1

#include <iostream>
using namespace std;

int sumaDigitos(int n);

int main()
{
    int n;
    cout << "Ingrese un entero positivo: ";
    cin >> n;
    cout << "La suma de los digitos de " << n << " es: " << sumaDigitos(n) << endl;
    return 0;
}

int sumaDigitos(int n)
{
    if (n < 10)                       // caso base
        return n;
    return (n % 10) + sumaDigitos(n / 10);   // paso recursivo
}
