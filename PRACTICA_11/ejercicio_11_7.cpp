// Materia: Programación I, Paralelo 4
// Autor: jhostin daniel kapquequi huacani.
// Fecha creación: 30/10/2026

#include <iostream>
#include <vector>

using namespace std;

struct Producto {
    char nombre[50];
    char codigo[20];
    double precio;
};

void analizarPrecios(vector<Producto>& inventario);

void agregar(int n, vector<Producto>& inventario);

int main() {
    int n;
    cout << "Ingrese la cantidad de productos (N): ";
    cin >> n;
    cin.ignore();

    vector<Producto> inventario(n);
    
    agregar(n, inventario);

    analizarPrecios(inventario);

    return 0;
}

void agregar(int n, vector<Producto>& inventario)
{
    for (int i = 0; i < n; i++) {
        cout << "\nProducto " << (i + 1) << ":\n";
        cout << "Nombre: ";
        cin.getline(inventario[i].nombre, 50);

        cout << "Codigo: ";
        cin.getline(inventario[i].codigo, 20);

        cout << "Precio: ";
        cin >> inventario[i].precio;
        cin.ignore();
    }
}


void analizarPrecios(vector<Producto>& inventario) 
{
    if (inventario.empty()) {
        cout << "\nNo hay productos registrados en el inventario.\n";
        return;
    }

    int indiceMasCaro = 0;
    int indiceMasBarato = 0;

    for (int i = 1; i < inventario.size(); i++) {
        if (inventario[i].precio > inventario[indiceMasCaro].precio) {
            indiceMasCaro = i;
        }
        if (inventario[i].precio < inventario[indiceMasBarato].precio) {
            indiceMasBarato = i;
        }
    }

    cout << "\n=== Analisis de Inventario ===\n";
    cout << "Producto mas caro:\n";
    cout << "  Nombre: " << inventario[indiceMasCaro].nombre << endl;
    cout << "  Precio: " << inventario[indiceMasCaro].precio << endl;

    cout << "\nProducto mas barato:\n";
    cout << "  Nombre: " << inventario[indiceMasBarato].nombre << endl;
    cout << "  Precio: " << inventario[indiceMasBarato].precio << endl;
}