// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 2

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int contarPalabras(const string &nombreArchivo);

int main()
{
    int total = contarPalabras("texto.txt");
    if (total >= 0)
        cout << "El archivo texto.txt contiene " << total << " palabras." << endl;
    return 0;
}

// Devuelve la cantidad de palabras, o -1 si no se pudo abrir el archivo.
// El operador >> separa por espacios, tabulaciones y saltos de línea.
int contarPalabras(const string &nombreArchivo)
{
    ifstream entrada;
    entrada.open(nombreArchivo, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return -1;
    }

    int contador = 0;
    string palabra;
    while (entrada >> palabra)
    {
        contador++;
    }
    entrada.close();
    return contador;
}
