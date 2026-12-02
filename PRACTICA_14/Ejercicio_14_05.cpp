// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 5

#include <iostream>
#include <vector>
using namespace std;

int sumaVector(const vector<int>& v, int i);

int main()
{
    int n;
    cout << "Cantidad de elementos: ";
    cin >> n;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
    {
        cout << "Elemento " << i + 1 << ": ";
        cin >> v[i];
    }
    cout << "La suma de los elementos es: " << sumaVector(v, 0) << endl;
    return 0;
}

int sumaVector(const vector<int>& v, int i)
{
    if (i == (int)v.size())          // caso base: fin del vector
        return 0;
    return v[i] + sumaVector(v, i + 1);
}
