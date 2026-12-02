// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 3

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Estudiante
{
    string nombre;
    int edad;
    double promedio;
};

Estudiante pedirEstudiante();
void guardarEstudiante(const string &nombreArchivo, const Estudiante &est);
void mostrarEstudiantes(const string &nombreArchivo);
void registrarVarios(const string &nombreArchivo);

int main()
{
    const string archivo = "estudiantes.txt";
    int opcion;
    do
    {
        cout << "\n=== MENU ===" << endl;
        cout << "1. Registrar estudiantes" << endl;
        cout << "2. Mostrar estudiantes" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore(10000, '\n');

        switch (opcion)
        {
        case 1:
            registrarVarios(archivo);
            break;
        case 2:
            mostrarEstudiantes(archivo);
            break;
        case 0:
            cout << "Hasta luego." << endl;
            break;
        default:
            cout << "Opcion invalida." << endl;
        }
    } while (opcion != 0);
    return 0;
}

Estudiante pedirEstudiante()
{
    Estudiante est;
    cout << "Nombre: ";
    getline(cin, est.nombre);
    cout << "Edad: ";
    cin >> est.edad;
    cout << "Promedio: ";
    cin >> est.promedio;
    cin.ignore(10000, '\n');
    return est;
}

// Agrega un estudiante al final del archivo con el formato pedido
void guardarEstudiante(const string &nombreArchivo, const Estudiante &est)
{
    ofstream salida;
    salida.open(nombreArchivo, ios::app);
    if (!salida.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return;
    }
    salida << "Nombre: " << est.nombre << endl;
    salida << "Edad: " << est.edad << endl;
    salida << "Promedio: " << est.promedio << endl;
    salida << endl; // línea en blanco entre registros
    salida.close();
}

void registrarVarios(const string &nombreArchivo)
{
    int cantidad;
    cout << "Cuantos estudiantes desea registrar? ";
    cin >> cantidad;
    cin.ignore(10000, '\n');

    for (int i = 1; i <= cantidad; i++)
    {
        cout << "\nEstudiante " << i << ":" << endl;
        Estudiante est = pedirEstudiante();
        guardarEstudiante(nombreArchivo, est);
    }
    cout << "Registros guardados." << endl;
}

void mostrarEstudiantes(const string &nombreArchivo)
{
    ifstream entrada;
    entrada.open(nombreArchivo, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No existe el archivo " << nombreArchivo
             << " (registre estudiantes primero)." << endl;
        return;
    }

    cout << "\n=== LISTA DE ESTUDIANTES ===" << endl;
    string linea;
    while (getline(entrada, linea))
    {
        cout << linea << endl;
    }
    entrada.close();
}
