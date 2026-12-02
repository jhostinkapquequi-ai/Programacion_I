// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 7

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

double calcularPromedio(istringstream &datos, bool &tieneNotas);
bool generarPromedios(const string &entradaNombre, const string &salidaNombre);

int main()
{
    if (generarPromedios("calificaciones.txt", "promedios.txt"))
        cout << "Archivo promedios.txt generado correctamente." << endl;
    return 0;
}

// Lee todas las calificaciones restantes de la línea y devuelve su promedio
double calcularPromedio(istringstream &datos, bool &tieneNotas)
{
    double nota, suma = 0;
    int cantidad = 0;
    while (datos >> nota)
    {
        suma += nota;
        cantidad++;
    }
    tieneNotas = cantidad > 0;
    return tieneNotas ? suma / cantidad : 0;
}

bool generarPromedios(const string &entradaNombre, const string &salidaNombre)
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
    salida.setf(ios::fixed);
    salida.precision(2);
    cout.setf(ios::fixed);
    cout.precision(2);

    string linea;
    while (getline(entrada, linea))
    {
        istringstream datos(linea);
        string nombre;
        if (!(datos >> nombre))
            continue; // línea vacía

        bool tieneNotas;
        double promedio = calcularPromedio(datos, tieneNotas);
        if (tieneNotas)
        {
            salida << nombre << " " << promedio << endl;
            cout << nombre << " " << promedio << endl;
        }
    }
    entrada.close();
    salida.close();
    return true;
}
