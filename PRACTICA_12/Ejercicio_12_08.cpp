// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 8

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

struct Conteo
{
    int lineas = 0;
    int palabras = 0;
    int caracteres = 0;
};

bool contarDocumento(const string &nombreArchivo, Conteo &conteo);
int contarPalabrasLinea(const string &linea);

int main()
{
    Conteo c;
    if (contarDocumento("documento.txt", c))
    {
        cout << "Lineas:     " << c.lineas << endl;
        cout << "Palabras:   " << c.palabras << endl;
        cout << "Caracteres: " << c.caracteres << endl;
    }
    return 0;
}

int contarPalabrasLinea(const string &linea)
{
    istringstream ss(linea);
    string palabra;
    int n = 0;
    while (ss >> palabra)
        n++;
    return n;
}

// Cuenta líneas, palabras y caracteres (incluye espacios y saltos de línea)
bool contarDocumento(const string &nombreArchivo, Conteo &conteo)
{
    ifstream entrada;
    entrada.open(nombreArchivo, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return false;
    }

    string linea;
    while (getline(entrada, linea))
    {
        conteo.lineas++;
        conteo.palabras += contarPalabrasLinea(linea);
        conteo.caracteres += linea.length();
        if (!entrada.eof())
            conteo.caracteres++; // el salto de línea '\n' también es un carácter
    }
    entrada.close();
    return true;
}
