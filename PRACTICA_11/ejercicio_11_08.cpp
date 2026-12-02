// Materia: Programación I, Paralelo 4
// Autor: jhostin daniel kapquequi huacani.
// Fecha creación: 30/10/2026

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Estudiante {
    string nombres;
    int notaFinal;
};

vector<Estudiante> generarEstudiantes(int n) {
    string bancoNombres[] = {
        "Ana Mamani", "Luis Quispe", "Carla Flores", "Diego Condori",
        "Valeria Huanca", "Mateo Apaza", "Sofia Choque", "Lucas Vargas",
        "Camila Rojas", "Gabriel Mendoza", "Lucia Bautista", "Andres Cruz"
    };
    int totalNombres = 12;

    vector<Estudiante> lista;

    for (int i = 0; i < n; i++) {
        Estudiante est;
        int idxNombre = rand() % totalNombres;
        est.nombres = bancoNombres[idxNombre] + " #" + to_string(i + 1);
        est.notaFinal = rand() % 101;
        lista.push_back(est);
    }

    return lista;
}

void filtrarYMostrarCalificaciones(const vector<Estudiante>& estudiantes) {
    vector<string> aprobados;
    vector<string> reprobados;
    int totalEstudiantes = (int)estudiantes.size();

    for (int i = 0; i < totalEstudiantes; i++) {
        if (estudiantes[i].notaFinal >= 60) {
            aprobados.push_back(estudiantes[i].nombres + " (" + to_string(estudiantes[i].notaFinal) + ")");
        } else {
            reprobados.push_back(estudiantes[i].nombres + " (" + to_string(estudiantes[i].notaFinal) + ")");
        }
    }

    int totalAprobados = (int)aprobados.size();
    cout << "\n--- Estudiantes Aprobados (>= 60) ---\n";
    if (totalAprobados == 0) {
        cout << "Ninguno.\n";
    } else {
        for (int i = 0; i < totalAprobados; i++) {
            cout << "- " << aprobados[i] << "\n";
        }
    }

    int totalReprobados = (int)reprobados.size();
    cout << "\n--- Estudiantes Reprobados (< 60) ---\n";
    if (totalReprobados == 0) {
        cout << "Ninguno.\n";
    } else {
        for (int i = 0; i < totalReprobados; i++) {
            cout << "- " << reprobados[i] << "\n";
        }
    }
}

int main() {
    srand(time(0));

    int n;
    cout << "Ingrese la cantidad de estudiantes (N): ";
    cin >> n;

    vector<Estudiante> estudiantes = generarEstudiantes(n);

    cout << "\n--- Registro General Generado ---\n";
    for (int i = 0; i < n; i++) {
        cout << estudiantes[i].nombres << " -> Nota: " << estudiantes[i].notaFinal << "\n";
    }

    filtrarYMostrarCalificaciones(estudiantes);

    return 0;
}