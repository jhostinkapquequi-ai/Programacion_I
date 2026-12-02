// Materia: Programación I, Paralelo 4
// Autor: jhostin daniel kapquequi huacani.
// Fecha creación: 30/10/2026

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Equipo {
    string nombre;
    int partidosJugados;
    int victorias;
    int puntosTotales;
};

vector<Equipo> registrarEquipos(int n) {
    vector<Equipo> equipos;

    for (int i = 0; i < n; i++) {
        Equipo eq;
        cout << "Ingrese el nombre del equipo " << i + 1 << ": ";
        getline(cin, eq.nombre);
        eq.partidosJugados = 0;
        eq.victorias = 0;
        eq.puntosTotales = 0;
        equipos.push_back(eq);
    }

    return equipos;
}

void simularPartido(vector<Equipo>& equipos) {
    int total = (int)equipos.size();

    if (total < 2) {
        cout << "Se necesitan al menos 2 equipos para simular un partido.\n";
        return;
    }

    int idx1 = rand() % total;
    int idx2 = rand() % total;

    while (idx2 == idx1) {
        idx2 = rand() % total;
    }

    int ganadorIdx;
    int perdedorIdx;

    if (rand() % 2 == 0) {
        ganadorIdx = idx1;
        perdedorIdx = idx2;
    } else {
        ganadorIdx = idx2;
        perdedorIdx = idx1;
    }

    equipos[ganadorIdx].partidosJugados += 1;
    equipos[ganadorIdx].victorias += 1;
    equipos[ganadorIdx].puntosTotales += 3;

    equipos[perdedorIdx].partidosJugados += 1;

    cout << "\nPartido simulado: " << equipos[idx1].nombre << " vs " << equipos[idx2].nombre << "\n";
    cout << "Ganador: " << equipos[ganadorIdx].nombre << " (+3 pts)\n";
}

void ordenarClasificacion(vector<Equipo>& equipos) {
    int total = (int)equipos.size();

    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (equipos[j].puntosTotales < equipos[j + 1].puntosTotales) {
                Equipo temp = equipos[j];
                equipos[j] = equipos[j + 1];
                equipos[j + 1] = temp;
            }
        }
    }
}

void mostrarTablaPosiciones(const vector<Equipo>& equipos) {
    int total = (int)equipos.size();

    cout << "\nPosición | Equipo | Jugados | Victorias | Puntos\n";
    cout << "------------------------------------------------\n";

    for (int i = 0; i < total; i++) {
        cout << (i + 1) << " | "
             << equipos[i].nombre << " | "
             << equipos[i].partidosJugados << " | "
             << equipos[i].victorias << " | "
             << equipos[i].puntosTotales << "\n";
    }
}

int main() {
    srand(time(0));

    int n;
    cout << "Ingrese la cantidad de equipos (N): ";
    cin >> n;
    cin.ignore();

    vector<Equipo> equipos = registrarEquipos(n);

    int cantidadPartidos;
    cout << "\n¿Cuantos partidos desea simular?: ";
    cin >> cantidadPartidos;


    for (int i = 0; i < cantidadPartidos; i++) {
        simularPartido(equipos);
    }

    ordenarClasificacion(equipos);
    mostrarTablaPosiciones(equipos);

    return 0;
}