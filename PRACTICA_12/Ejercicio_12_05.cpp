// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 16/11/2026
// Número de ejercicio: 5

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>

using namespace std;

struct Producto
{
    string nombre;
    double precio;
};

vector<Producto> cargarProductos(const string &nombreArchivo, bool &ok);
bool guardarProductos(const string &nombreArchivo, const vector<Producto> &productos);
bool actualizarPrecio(vector<Producto> &productos, const string &nombre, double nuevoPrecio);

int main()
{
    const string archivo = "productos.txt";
    bool ok;
    vector<Producto> productos = cargarProductos(archivo, ok);
    if (!ok)
        return 0;

    string nombre;
    double nuevoPrecio;
    cout << "Nombre del producto: ";
    getline(cin, nombre);
    cout << "Nuevo precio: ";
    cin >> nuevoPrecio;

    if (actualizarPrecio(productos, nombre, nuevoPrecio))
    {
        if (guardarProductos(archivo, productos))
            cout << "Precio actualizado correctamente." << endl;
    }
    else
    {
        cout << "El producto '" << nombre << "' no existe." << endl;
    }
    return 0;
}

// Lee cada línea "Producto Precio". El precio es la última palabra de la línea.
vector<Producto> cargarProductos(const string &nombreArchivo, bool &ok)
{
    vector<Producto> productos;
    ifstream entrada;
    entrada.open(nombreArchivo, ios::in);
    if (!entrada.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        ok = false;
        return productos;
    }

    string linea;
    while (getline(entrada, linea))
    {
        size_t pos = linea.find_last_of(' ');
        if (pos == string::npos)
            continue; // línea inválida o vacía
        Producto p;
        p.nombre = linea.substr(0, pos);
        p.precio = stod(linea.substr(pos + 1));
        productos.push_back(p);
    }
    entrada.close();
    ok = true;
    return productos;
}

bool guardarProductos(const string &nombreArchivo, const vector<Producto> &productos)
{
    ofstream salida;
    salida.open(nombreArchivo, ios::out | ios::trunc);
    if (!salida.is_open())
    {
        cout << "Error: No se pudo escribir en " << nombreArchivo << endl;
        return false;
    }
    salida.setf(ios::fixed);
    salida.precision(2);
    for (const Producto &p : productos)
    {
        salida << p.nombre << " " << p.precio << endl;
    }
    salida.close();
    return true;
}

// Busca el producto por nombre; devuelve false si no existe
bool actualizarPrecio(vector<Producto> &productos, const string &nombre, double nuevoPrecio)
{
    for (Producto &p : productos)
    {
        if (p.nombre == nombre)
        {
            p.precio = nuevoPrecio;
            return true;
        }
    }
    return false;
}
