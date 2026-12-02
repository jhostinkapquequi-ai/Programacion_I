// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 20/11/2026
// Número de ejercicio: 4

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cmath>

using namespace std;

struct Estudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
    char materia[30];
    int paralelo;
};

struct NotaHabilitacion
{
    char ci[10];
    char materia[30];
    int paralelo;
    int nota;
    double porcentaje; // peso de la nota, ej: 33.33
};

const string ARCHIVO_ESTUDIANTES = "ESTUDIANTES.BIN";
const string ARCHIVO_NOTAS = "NOTAS_HABILITACION.BIN";
const string ARCHIVO_TEMPORAL = "TEMP.BIN";
const double NOTA_MINIMA = 60;

string recortar(const string &texto);
string aMayusculas(string texto);
void leerTexto(const string &mensaje, char *destino, size_t tam);
int leerEntero(const string &mensaje, int minimo, int maximo);
double leerDecimal(const string &mensaje, double minimo, double maximo);

bool existeEstudiante(const char *ci, const char *materia, int paralelo);
double porcentajeAcumulado(const char *ci, const char *materia, int paralelo);

void adicionarEstudiante();
void listarHabilitados();
void eliminarEstudiante();
void adicionarNota();
void mostrarMenu();

int main()
{
    int opcion;
    do
    {
        mostrarMenu();
        opcion = leerEntero("Opcion: ", 0, 4);
        switch (opcion)
        {
        case 1:
            adicionarEstudiante();
            break;
        case 2:
            listarHabilitados();
            break;
        case 3:
            eliminarEstudiante();
            break;
        case 4:
            adicionarNota();
            break;
        case 0:
            cout << "Hasta luego." << endl;
            break;
        }
    } while (opcion != 0);
    return 0;
}

void mostrarMenu()
{
    cout << "\n===== MENU NOTAS UCB =====" << endl;
    cout << "1. Adicionar Estudiante" << endl;
    cout << "2. Listado de Estudiantes Habilitados" << endl;
    cout << "3. Eliminar un Estudiante" << endl;
    cout << "4. Adicionar notas habilitacion" << endl;
    cout << "0. Salir" << endl;
}

string recortar(const string &texto)
{
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos)
        return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

string aMayusculas(string texto)
{
    for (char &c : texto)
        c = toupper((unsigned char)c);
    return texto;
}

void leerTexto(const string &mensaje, char *destino, size_t tam)
{
    while (true)
    {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea))
            exit(0);
        linea = aMayusculas(recortar(linea));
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

double leerDecimal(const string &mensaje, double minimo, double maximo)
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
            double valor = stod(linea, &usados);
            if (usados == linea.size() && valor >= minimo && valor <= maximo)
                return valor;
        }
        catch (...)
        {
        }
        cout << "Valor invalido. Ingrese un numero entre " << minimo << " y " << maximo << "." << endl;
    }
}

// Un estudiante se identifica por CI + materia + paralelo
bool existeEstudiante(const char *ci, const char *materia, int paralelo)
{
    ifstream archivo(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    if (!archivo.is_open())
        return false;
    Estudiante e;
    while (archivo.read((char *)&e, sizeof(Estudiante)))
    {
        if (strcmp(e.ci, ci) == 0 && strcmp(e.materia, materia) == 0 && e.paralelo == paralelo)
            return true;
    }
    return false;
}

// Suma de los porcentajes ya registrados para ese estudiante y materia
double porcentajeAcumulado(const char *ci, const char *materia, int paralelo)
{
    ifstream archivo(ARCHIVO_NOTAS, ios::in | ios::binary);
    if (!archivo.is_open())
        return 0;
    double suma = 0;
    NotaHabilitacion n;
    while (archivo.read((char *)&n, sizeof(NotaHabilitacion)))
    {
        if (strcmp(n.ci, ci) == 0 && strcmp(n.materia, materia) == 0 && n.paralelo == paralelo)
            suma += n.porcentaje;
    }
    return suma;
}

void adicionarEstudiante()
{
    Estudiante e;
    memset(&e, 0, sizeof(e));

    cout << "\n--- Adicionar estudiante ---" << endl;
    leerTexto("Carnet de identidad: ", e.ci, sizeof(e.ci));
    leerTexto("Nombres: ", e.nombres, sizeof(e.nombres));
    leerTexto("Apellidos: ", e.apellidos, sizeof(e.apellidos));
    leerTexto("Materia: ", e.materia, sizeof(e.materia));
    e.paralelo = leerEntero("Paralelo: ", 1, 99);

    if (existeEstudiante(e.ci, e.materia, e.paralelo))
    {
        cout << "Error: el estudiante ya esta registrado en " << e.materia
             << ", paralelo " << e.paralelo << "." << endl;
        return;
    }

    ofstream archivo(ARCHIVO_ESTUDIANTES, ios::out | ios::app | ios::binary);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_ESTUDIANTES << endl;
        return;
    }
    archivo.write((char *)&e, sizeof(Estudiante));
    archivo.close();
    cout << "Estudiante registrado correctamente." << endl;
}

void listarHabilitados()
{
    ifstream archivo(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    if (!archivo.is_open())
    {
        cout << "No hay estudiantes registrados." << endl;
        return;
    }

    cout << "\n"
         << left << setw(10) << "CARNET" << setw(14) << "NOMBRES" << setw(14) << "APELLIDOS"
         << setw(18) << "MATERIA" << setw(10) << "PARALELO" << setw(20) << "NOTA HABILITACION"
         << "ESTADO" << endl;

    double sumaNotas = 0;
    int cantidad = 0;
    cout << fixed << setprecision(1);

    Estudiante e;
    while (archivo.read((char *)&e, sizeof(Estudiante)))
    {
        // Recorre las notas de este estudiante: la nota final es la suma de nota * porcentaje / 100
        double notaFinal = 0;
        int numeroNotas = 0;
        bool todasAprobadas = true;

        ifstream archivoNotas(ARCHIVO_NOTAS, ios::in | ios::binary);
        if (archivoNotas.is_open())
        {
            NotaHabilitacion n;
            while (archivoNotas.read((char *)&n, sizeof(NotaHabilitacion)))
            {
                if (strcmp(n.ci, e.ci) == 0 && strcmp(n.materia, e.materia) == 0 && n.paralelo == e.paralelo)
                {
                    notaFinal += n.nota * n.porcentaje / 100.0;
                    numeroNotas++;
                    if (n.nota < NOTA_MINIMA)
                        todasAprobadas = false;
                }
            }
        }

        cout << left << setw(10) << e.ci << setw(14) << e.nombres << setw(14) << e.apellidos
             << setw(18) << e.materia << setw(10) << e.paralelo;

        if (numeroNotas == 0)
        {
            cout << setw(20) << "-" << "SIN NOTAS" << endl;
            continue;
        }

        cout << setw(20) << notaFinal;
        if (todasAprobadas)
            cout << "HABILITADO" << endl;
        else
            cout << "NO HABILITADO, TIENE UNA NOTA MENOR A 60" << endl;

        sumaNotas += notaFinal;
        cantidad++;
    }
    archivo.close();

    if (cantidad > 0)
        cout << "\nPROMEDIO DE NOTAS DE HABILITACION: " << sumaNotas / cantidad << endl;
    else
        cout << "\nNo hay notas de habilitacion registradas para calcular el promedio." << endl;
}

// Eliminación física con archivo temporal; también elimina las notas de ese estudiante
void eliminarEstudiante()
{
    cout << "\n--- Eliminar estudiante ---" << endl;
    char ci[10], materia[30];
    leerTexto("Carnet de identidad: ", ci, sizeof(ci));
    leerTexto("Materia: ", materia, sizeof(materia));
    int paralelo = leerEntero("Paralelo: ", 1, 99);

    if (!existeEstudiante(ci, materia, paralelo))
    {
        cout << "No existe ese estudiante en la materia y paralelo indicados." << endl;
        return;
    }

    // 1. Estudiantes
    ifstream original(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    ofstream temporal(ARCHIVO_TEMPORAL, ios::out | ios::binary);
    if (!original.is_open() || !temporal.is_open())
    {
        cout << "Error: No se pudieron abrir los archivos." << endl;
        return;
    }
    Estudiante e;
    while (original.read((char *)&e, sizeof(Estudiante)))
    {
        if (!(strcmp(e.ci, ci) == 0 && strcmp(e.materia, materia) == 0 && e.paralelo == paralelo))
            temporal.write((char *)&e, sizeof(Estudiante));
    }
    original.close();
    temporal.close();
    remove(ARCHIVO_ESTUDIANTES.c_str());
    rename(ARCHIVO_TEMPORAL.c_str(), ARCHIVO_ESTUDIANTES.c_str());

    // 2. Notas del estudiante
    ifstream originalNotas(ARCHIVO_NOTAS, ios::in | ios::binary);
    if (originalNotas.is_open())
    {
        ofstream temporalNotas(ARCHIVO_TEMPORAL, ios::out | ios::binary);
        NotaHabilitacion n;
        while (originalNotas.read((char *)&n, sizeof(NotaHabilitacion)))
        {
            if (!(strcmp(n.ci, ci) == 0 && strcmp(n.materia, materia) == 0 && n.paralelo == paralelo))
                temporalNotas.write((char *)&n, sizeof(NotaHabilitacion));
        }
        originalNotas.close();
        temporalNotas.close();
        remove(ARCHIVO_NOTAS.c_str());
        rename(ARCHIVO_TEMPORAL.c_str(), ARCHIVO_NOTAS.c_str());
    }
    cout << "Estudiante eliminado correctamente." << endl;
}

void adicionarNota()
{
    NotaHabilitacion n;
    memset(&n, 0, sizeof(n));

    cout << "\n--- Adicionar nota de habilitacion ---" << endl;
    leerTexto("Carnet de identidad: ", n.ci, sizeof(n.ci));
    leerTexto("Materia: ", n.materia, sizeof(n.materia));
    n.paralelo = leerEntero("Paralelo: ", 1, 99);

    if (!existeEstudiante(n.ci, n.materia, n.paralelo))
    {
        cout << "Error: no existe ese estudiante en la materia y paralelo indicados." << endl;
        return;
    }

    double acumulado = porcentajeAcumulado(n.ci, n.materia, n.paralelo);
    cout << "Porcentaje ya asignado: " << acumulado << "% (maximo 100%)" << endl;
    if (acumulado >= 99.99)
    {
        cout << "Error: el estudiante ya tiene el 100% de las notas registradas." << endl;
        return;
    }

    n.nota = leerEntero("Nota (0-100): ", 0, 100);
    n.porcentaje = leerDecimal("Porcentaje de la nota (ej: 33.33): ", 0.01, 100);
    if (acumulado + n.porcentaje > 100.01)
    {
        cout << "Error: los porcentajes superan el 100%." << endl;
        return;
    }

    ofstream archivo(ARCHIVO_NOTAS, ios::out | ios::app | ios::binary);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_NOTAS << endl;
        return;
    }
    archivo.write((char *)&n, sizeof(NotaHabilitacion));
    archivo.close();
    cout << "Nota registrada correctamente." << endl;
}
