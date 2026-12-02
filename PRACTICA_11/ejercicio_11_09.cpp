// Materia: Programación I, Paralelo 4
// Autor: jhostin daniel kapquequi huacani.
// Fecha creación: 30/10/2026

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Tarea {
    string descripcion;
    bool completada;
};

vector<Tarea> ingresarTareas(int n) {
    vector<Tarea> lista;

    for (int i = 0; i < n; i++) {
        Tarea t;
        cout << "Ingrese la descripcion de la tarea " << i + 1 << ": ";
        getline(cin, t.descripcion);
        t.completada = false;
        lista.push_back(t);
    }

    return lista;
}

void mostrarPendientes(const vector<Tarea>& tareas) {
    int total = (int)tareas.size();
    bool hayPendientes = false;

    cout << "\n--- Tareas Pendientes ---\n";
    for (int i = 0; i < total; i++) {
        if (!tareas[i].completada) {
            cout << "[" << i+1 << "] " << tareas[i].descripcion << "\n";
            hayPendientes = true;
        }
    }

    if (!hayPendientes) {
        cout << "No hay tareas pendientes. ¡Todas estan completadas!\n";
    }
}

void marcarCompletada(vector<Tarea>& tareas, int indice) {
    int total = (int)tareas.size();

    if (indice < 0 || indice >= total) {
        cout << "Indice invalido. Debe estar entre 0 y " << total - 1 << ".\n";
        return;
    }

    if (tareas[indice].completada) {
        cout << "Esa tarea ya estaba marcada como completada.\n";
    } else {
        tareas[indice].completada = true;
        cout << "Tarea [" << indice << "] marcada como completada.\n";
    }
}

int main() {
    int n;
    int u=0;
    cout << "Ingrese la cantidad de tareas (N): ";
    cin >> n;
    cin.ignore();

    vector<Tarea> tareas = ingresarTareas(n);

    int opcion = 0;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1) Mostrar solo las tareas pendientes\n";
        cout << "2) Marcar una tarea como completada por indice\n";
        cout << "3) Salir\n";
        cout << "Elija una opcion: ";
        cin >> opcion;
        
        switch (opcion)
        {
            case 1:
                mostrarPendientes(tareas);
                system("pause");
                break;
            case 2:
                int indice;
                cout << "Ingrese el indice de la tarea a completar: ";
                cin >> indice;
                marcarCompletada(tareas, indice);
                system("pause");
                break;
            case 3:
                u =1;
                cout << "adios\n";
                system("pause");
                break;
            default:
                cout << "Opcion no valida.\n";
                system("pause");
                break;
        }       
    }while (u==0);
    return 0;
}