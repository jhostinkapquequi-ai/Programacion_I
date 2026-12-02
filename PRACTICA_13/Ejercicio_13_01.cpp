// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 20/11/2026
// Número de ejercicio: 1

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>

using namespace std;

struct structEstudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas
{
    char ci[10];
    char materia[30];
    int nota;
};

const string ARCHIVO_ESTUDIANTES = "Estudiantes.bin";
const string ARCHIVO_NOTAS = "Notas.bin";

string recortar(const string &texto);
void leerTexto(const string &mensaje, char *destino, size_t tam);
int leerEntero(const string &mensaje, int minimo, int maximo);
bool existeEstudiante(const char *ci);
bool existeNota(const char *ci, const char *materia);
void ingresarEstudiante();
void ingresarNota();
void reporte();
void mostrarMenu();

int main()
{
    int opcion;
    do
    {
        mostrarMenu();
        opcion = leerEntero("Opcion: ", 1, 4);
        switch (opcion)
        {
        case 1:
            ingresarEstudiante();
            break;
        case 2:
            ingresarNota();
            break;
        case 3:
            reporte();
            break;
        case 4:
            cout << "Hasta luego." << endl;
            break;
        }
    } while (opcion != 4);
    return 0;
}

void mostrarMenu()
{
    cout << "\n===== MENU =====" << endl;
    cout << "1. Ingreso de datos estudiantes" << endl;
    cout << "2. Ingreso de materias y notas" << endl;
    cout << "3. Reporte de estudiantes y notas ingresadas" << endl;
    cout << "4. Salir" << endl;
}

string recortar(const string &texto)
{
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos)
        return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

// Lee un texto no vacío que quepa en el arreglo (incluyendo el '\0')
void leerTexto(const string &mensaje, char *destino, size_t tam)
{
    while (true)
    {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea))
            exit(0);
        linea = recortar(linea);
        if (!linea.empty() && linea.size() < tam)
        {
            memset(destino, 0, tam);
            strcpy(destino, linea.c_str());
            return;
        }
        cout << "Texto invalido (no vacio y maximo " << tam - 1 << " caracteres)." << endl;
    }
}

int leerEntero(const string &mensaje, int minimo, int maximo)
{
    while (true)
    {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea))
            exit(0);
        try
        {
            size_t usados;
            int valor = stoi(linea, &usados);
            if (usados == linea.size() && valor >= minimo && valor <= maximo)
                return valor;
        }
        catch (...)
        {
        }
        cout << "Valor invalido. Ingrese un numero entre " << minimo << " y " << maximo << "." << endl;
    }
}

bool existeEstudiante(const char *ci)
{
    ifstream archivo(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    if (!archivo.is_open())
        return false;
    structEstudiante est;
    while (archivo.read((char *)&est, sizeof(structEstudiante)))
    {
        if (strcmp(est.ci, ci) == 0)
            return true;
    }
    return false;
}

bool existeNota(const char *ci, const char *materia)
{
    ifstream archivo(ARCHIVO_NOTAS, ios::in | ios::binary);
    if (!archivo.is_open())
        return false;
    structNotas nota;
    while (archivo.read((char *)&nota, sizeof(structNotas)))
    {
        if (strcmp(nota.ci, ci) == 0 && strcmp(nota.materia, materia) == 0)
            return true;
    }
    return false;
}

void ingresarEstudiante()
{
    structEstudiante est;
    memset(&est, 0, sizeof(est));

    cout << "\n--- Ingreso de estudiante ---" << endl;
    leerTexto("CI: ", est.ci, sizeof(est.ci));
    if (existeEstudiante(est.ci))
    {
        cout << "Error: ya existe un estudiante con el CI " << est.ci << "." << endl;
        return;
    }
    leerTexto("Nombres: ", est.nombres, sizeof(est.nombres));
    leerTexto("Apellidos: ", est.apellidos, sizeof(est.apellidos));

    ofstream archivo(ARCHIVO_ESTUDIANTES, ios::out | ios::app | ios::binary);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_ESTUDIANTES << endl;
        return;
    }
    archivo.write((char *)&est, sizeof(structEstudiante));
    archivo.close();
    cout << "Estudiante registrado correctamente." << endl;
}

void ingresarNota()
{
    structNotas nota;
    memset(&nota, 0, sizeof(nota));

    cout << "\n--- Ingreso de materia y nota ---" << endl;
    leerTexto("CI del estudiante: ", nota.ci, sizeof(nota.ci));
    if (!existeEstudiante(nota.ci))
    {
        cout << "Error: no existe un estudiante con el CI " << nota.ci << "." << endl;
        return;
    }
    leerTexto("Materia: ", nota.materia, sizeof(nota.materia));
    if (existeNota(nota.ci, nota.materia))
    {
        cout << "Error: el estudiante ya tiene una nota en la materia " << nota.materia << "." << endl;
        return;
    }
    nota.nota = leerEntero("Nota (0-100): ", 0, 100);

    ofstream archivo(ARCHIVO_NOTAS, ios::out | ios::app | ios::binary);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_NOTAS << endl;
        return;
    }
    archivo.write((char *)&nota, sizeof(structNotas));
    archivo.close();
    cout << "Nota registrada correctamente." << endl;
}

void reporte()
{
    ifstream archivoEst(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    if (!archivoEst.is_open())
    {
        cout << "No hay estudiantes registrados." << endl;
        return;
    }

    cout << "\n===== REPORTE DE ESTUDIANTES Y NOTAS =====" << endl;
    structEstudiante est;
    while (archivoEst.read((char *)&est, sizeof(structEstudiante)))
    {
        cout << "\nCI: " << est.ci << " | " << est.nombres << " " << est.apellidos << endl;

        bool tieneNotas = false;
        ifstream archivoNotas(ARCHIVO_NOTAS, ios::in | ios::binary);
        if (archivoNotas.is_open())
        {
            structNotas nota;
            while (archivoNotas.read((char *)&nota, sizeof(structNotas)))
            {
                if (strcmp(nota.ci, est.ci) == 0)
                {
                    cout << "   - " << nota.materia << ": " << nota.nota << endl;
                    tieneNotas = true;
                }
            }
        }
        if (!tieneNotas)
            cout << "   (sin notas registradas)" << endl;
    }
    archivoEst.close();
}
