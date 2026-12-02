// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 9

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

char cifrarCaracter(char c, int desplazamiento);
string cifrarLinea(const string &linea, int desplazamiento);
bool cifrarArchivo(const string &entradaNombre, const string &salidaNombre, int desplazamiento);

int main()
{
    if (cifrarArchivo("mensaje.txt", "mensaje_cifrado.txt", 3))
        cout << "Archivo mensaje_cifrado.txt generado correctamente." << endl;
    return 0;
}

// Desplaza solo letras A-Z y a-z; los demás caracteres no cambian
char cifrarCaracter(char c, int desplazamiento)
{
    if (c >= 'A' && c <= 'Z')
        return 'A' + (c - 'A' + desplazamiento) % 26;
    if (c >= 'a' && c <= 'z')
        return 'a' + (c - 'a' + desplazamiento) % 26;
    return c;
}

string cifrarLinea(const string &linea, int desplazamiento)
{
    string resultado = linea;
    for (size_t i = 0; i < resultado.length(); i++)
    {
        resultado[i] = cifrarCaracter(resultado[i], desplazamiento);
    }
    return resultado;
}

bool cifrarArchivo(const string &entradaNombre, const string &salidaNombre, int desplazamiento)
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

    string linea;
    while (getline(entrada, linea))
    {
        salida << cifrarLinea(linea, desplazamiento) << endl;
    }
    entrada.close();
    salida.close();
    return true;
}
