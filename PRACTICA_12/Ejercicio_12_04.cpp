// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 4

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int contarEnLinea(const string &linea, const string &buscado);
int buscarEnArchivo(const string &nombreArchivo, const string &buscado);

int main()
{
    string buscado;
    cout << "Ingrese la palabra o frase a buscar: ";
    getline(cin, buscado);

    if (buscado.empty())
    {
        cout << "Debe ingresar un texto a buscar." << endl;
        return 0;
    }

    int veces = buscarEnArchivo("datos.txt", buscado);
    if (veces >= 0)
        cout << "\"" << buscado << "\" aparece " << veces << " vez/veces en datos.txt" << endl;
    return 0;
}

// Cuenta las apariciones (sin solaparse) de 'buscado' dentro de una línea
int contarEnLinea(const string &linea, const string &buscado)
{
    int contador = 0;
    size_t pos = linea.find(buscado);
    while (pos != string::npos)
    {
        contador++;
        pos = linea.find(buscado, pos + buscado.length());
    }
    return contador;
}

// Devuelve el total de apariciones, o -1 si no se pudo abrir el archivo
int buscarEnArchivo(const string &nombreArchivo, const string &buscado)
{
    ifstream entrada;
    entrada.open(nombreArchivo, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return -1;
    }

    int total = 0;
    string linea;
    while (getline(entrada, linea))
    {
        total += contarEnLinea(linea, buscado);
    }
    entrada.close();
    return total;
}
