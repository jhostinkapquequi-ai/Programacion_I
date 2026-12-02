// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 6

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

bool filtrarTemperaturas(const string &entradaNombre, const string &salidaNombre, double limite);

int main()
{
    double N;
    cout << "Ingrese la temperatura limite N (se guardan las ciudades con mas de N grados): ";
    cin >> N;

    if (filtrarTemperaturas("temperaturas.txt", "altas_temperaturas.txt", N))
        cout << "Archivo altas_temperaturas.txt generado correctamente." << endl;
    return 0;
}

// Copia al archivo de salida solo las ciudades con temperatura > limite
bool filtrarTemperaturas(const string &entradaNombre, const string &salidaNombre, double limite)
{
    ifstream entrada;
    entrada.open(entradaNombre, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << entradaNombre << endl;
        return false;
    }

    ofstream salida;
    salida.open(salidaNombre, ios::out);
    if (!salida.is_open())
    {
        cout << "Error: No se pudo crear el archivo " << salidaNombre << endl;
        entrada.close();
        return false;
    }

    string ciudad;
    double temperatura;
    int guardadas = 0;
    while (entrada >> ciudad >> temperatura)
    {
        if (temperatura > limite)
        {
            salida << ciudad << " " << temperatura << endl;
            guardadas++;
        }
    }
    entrada.close();
    salida.close();

    cout << "Ciudades que superan " << limite << " grados: " << guardadas << endl;
    return true;
}
