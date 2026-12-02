// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 1

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void escribirNombres(const string &nombreArchivo);
void leerNombres(const string &nombreArchivo);

int main()
{
    const string archivo = "nombres.txt";
    escribirNombres(archivo);
    leerNombres(archivo);
    return 0;
}

// Pide nombres al usuario y los guarda uno por línea (termina con "fin")
void escribirNombres(const string &nombreArchivo)
{
    ofstream salida;
    salida.open(nombreArchivo, ios::out);
    if (!salida.is_open())
    {
        cout << "Error: No se pudo crear el archivo " << nombreArchivo << endl;
        return;
    }

    string nombre;
    cout << "Ingrese nombres (escriba 'fin' para terminar):" << endl;
    while (true)
    {
        cout << "Nombre: ";
        getline(cin, nombre);
        if (nombre == "fin")
            break;
        if (!nombre.empty())
            salida << nombre << endl;
    }
    salida.close();
}

// Lee el archivo y muestra todos los nombres en consola
void leerNombres(const string &nombreArchivo)
{
    ifstream entrada;
    entrada.open(nombreArchivo, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return;
    }

    cout << "\n--- Nombres guardados ---" << endl;
    string linea;
    while (getline(entrada, linea))
    {
        cout << linea << endl;
    }
    entrada.close();
}
