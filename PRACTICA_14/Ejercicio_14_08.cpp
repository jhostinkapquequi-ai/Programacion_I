// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 8

#include <iostream>
using namespace std;

void ullman(int n);

int main()
{
    int n;
    do
    {
        cout << "Ingrese un entero n > 1: ";
        cin >> n;
    } while (n <= 1);
    ullman(n);
    cout << endl;
    return 0;
}

void ullman(int n)
{
    cout << n << " ";
    if (n == 1)                      // caso base
        return;
    if (n % 2 == 0)
        ullman(n / 2);
    else
        ullman(3 * n + 1);
}
