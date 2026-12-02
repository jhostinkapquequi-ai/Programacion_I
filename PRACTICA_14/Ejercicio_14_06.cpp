// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 26-11-2026
// Número de ejercicio: 6

#include <iostream>
#include <vector>
using namespace std;

bool sonIguales(const vector<int>& a, const vector<int>& b, int i);
vector<int> leerVector(int num);

int main()
{
    int n1, n2;
    cout << "Tamano del primer vector: ";
    cin >> n1;
    vector<int> a = leerVector(n1);
    cout << "Tamano del segundo vector: ";
    cin >> n2;
    vector<int> b = leerVector(n2);

    if (a.size() == b.size() && sonIguales(a, b, 0))
        cout << "Los vectores son iguales." << endl;
    else
        cout << "Los vectores NO son iguales." << endl;
    return 0;
}

vector<int> leerVector(int num)
{
    vector<int> v(num);
    for (int i = 0; i < num; i++)
    {
        cout << "  Elemento " << i + 1 << ": ";
        cin >> v[i];
    }
    return v;
}

bool sonIguales(const vector<int>& a, const vector<int>& b, int i)
{
    if (i == (int)a.size())          // caso base: todos coinciden
        return true;
    if (a[i] != b[i])                // caso base: diferencia encontrada
        return false;
    return sonIguales(a, b, i + 1);
}
