// Materia: Programación I, Paralelo 4
// Autor: Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 20/11/2026
// Número de ejercicio: 2

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdlib>

using namespace std;

struct Producto
{
    int codigo;
    char nombre[30];
    int cantidadInicial;
    double precio;
};

struct Venta
{
    string ci;
    string cliente;
    int codigo;
    int cantidad;
};

const string ARCHIVO_PRODUCTOS = "PRODUCTOS.BIN";
const string ARCHIVO_VENTAS = "VENTAS.txt";

string recortar(const string &texto);
string aMayusculas(string texto);
void leerTexto(const string &mensaje, char *destino, size_t tam);
string leerCadena(const string &mensaje);
int leerEntero(const string &mensaje, int minimo, int maximo);
double leerDecimal(const string &mensaje, double minimo);

bool buscarProducto(int codigo, Producto &producto);
bool parsearVenta(const string &linea, Venta &venta);
int totalVendido(int codigo);

void adicionarProducto();
void listarProductos();
void buscarPorCodigo();
void modificarProducto();
void adicionarVenta();
void mostrarMenu();

int main()
{
    int opcion;
    do
    {
        mostrarMenu();
        opcion = leerEntero("Opcion: ", 0, 5);
        switch (opcion)
        {
        case 1:
            adicionarProducto();
            break;
        case 2:
            listarProductos();
            break;
        case 3:
            buscarPorCodigo();
            break;
        case 4:
            modificarProducto();
            break;
        case 5:
            adicionarVenta();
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
    cout << "\n===== MENU FARMACIAS CHAVEZ =====" << endl;
    cout << "1. Adicionar Producto" << endl;
    cout << "2. Listado de Productos" << endl;
    cout << "3. Buscar un producto por codigo" << endl;
    cout << "4. Modificar un producto" << endl;
    cout << "5. Adicionar ventas del producto" << endl;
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

string leerCadena(const string &mensaje)
{
    while (true)
    {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea))
            exit(0);
        linea = recortar(linea);
        if (!linea.empty() && linea.find(';') == string::npos)
            return linea;
        cout << "Texto invalido (no vacio y sin ';')." << endl;
    }
}

void leerTexto(const string &mensaje, char *destino, size_t tam)
{
    while (true)
    {
        string linea = aMayusculas(leerCadena(mensaje));
        if (linea.size() < tam)
        {
            memset(destino, 0, tam);
            strcpy(destino, linea.c_str());
            return;
        }
        cout << "Maximo " << tam - 1 << " caracteres." << endl;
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

double leerDecimal(const string &mensaje, double minimo)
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
            if (usados == linea.size() && valor >= minimo)
                return valor;
        }
        catch (...)
        {
        }
        cout << "Valor invalido. Ingrese un numero mayor o igual a " << minimo << "." << endl;
    }
}

// Busca un producto por código. Devuelve true y lo carga en 'producto'
bool buscarProducto(int codigo, Producto &producto)
{
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::in | ios::binary);
    if (!archivo.is_open())
        return false;
    while (archivo.read((char *)&producto, sizeof(Producto)))
    {
        if (producto.codigo == codigo)
            return true;
    }
    return false;
}

// Formato de línea: CI; NOMBRE; CODIGO; CANTIDAD
bool parsearVenta(const string &linea, Venta &venta)
{
    istringstream ss(linea);
    string ci, cliente, codigo, cantidad;
    if (!getline(ss, ci, ';') || !getline(ss, cliente, ';') ||
        !getline(ss, codigo, ';') || !getline(ss, cantidad, ';'))
    {
        // el último campo puede no tener ';' final, getline ya lo cubre;
        // si falta alguno la línea es inválida
        if (cantidad.empty())
            return false;
    }
    try
    {
        venta.ci = recortar(ci);
        venta.cliente = recortar(cliente);
        venta.codigo = stoi(recortar(codigo));
        venta.cantidad = stoi(recortar(cantidad));
    }
    catch (...)
    {
        return false;
    }
    return true;
}

// Suma las cantidades vendidas de un producto leyendo VENTAS.txt
int totalVendido(int codigo)
{
    ifstream archivo(ARCHIVO_VENTAS);
    if (!archivo.is_open())
        return 0;
    int total = 0;
    string linea;
    while (getline(archivo, linea))
    {
        Venta v;
        if (parsearVenta(linea, v) && v.codigo == codigo)
            total += v.cantidad;
    }
    return total;
}

void adicionarProducto()
{
    Producto p;
    memset(&p, 0, sizeof(p));

    cout << "\n--- Adicionar producto ---" << endl;
    p.codigo = leerEntero("Codigo del producto: ", 1, 1000000);
    Producto existente;
    if (buscarProducto(p.codigo, existente))
    {
        cout << "Error: ya existe un producto con el codigo " << p.codigo << "." << endl;
        return;
    }
    leerTexto("Nombre del producto: ", p.nombre, sizeof(p.nombre));
    p.cantidadInicial = leerEntero("Cantidad inicial: ", 0, 1000000);
    p.precio = leerDecimal("Precio unitario: ", 0);

    ofstream archivo(ARCHIVO_PRODUCTOS, ios::out | ios::app | ios::binary);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_PRODUCTOS << endl;
        return;
    }
    archivo.write((char *)&p, sizeof(Producto));
    archivo.close();
    cout << "Producto registrado correctamente." << endl;
}

void listarProductos()
{
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::in | ios::binary);
    if (!archivo.is_open())
    {
        cout << "No hay productos registrados." << endl;
        return;
    }

    cout << "\n"
         << left << setw(8) << "CODIGO" << setw(22) << "NOMBRE PRODUCTO"
         << right << setw(18) << "CANTIDAD INICIAL" << setw(10) << "PRECIO"
         << setw(18) << "CANTIDAD VENDIDA" << setw(12) << "TOTAL" << endl;

    cout << fixed << setprecision(2);
    Producto p;
    while (archivo.read((char *)&p, sizeof(Producto)))
    {
        int vendida = totalVendido(p.codigo);
        cout << left << setw(8) << p.codigo << setw(22) << p.nombre
             << right << setw(18) << p.cantidadInicial << setw(10) << p.precio
             << setw(18) << vendida << setw(12) << vendida * p.precio << endl;
    }
    archivo.close();
}

void buscarPorCodigo()
{
    cout << "\n--- Buscar producto ---" << endl;
    int codigo = leerEntero("Codigo a buscar: ", 1, 1000000);
    Producto p;
    if (!buscarProducto(codigo, p))
    {
        cout << "No existe un producto con el codigo " << codigo << "." << endl;
        return;
    }
    cout << fixed << setprecision(2);
    cout << "Codigo: " << p.codigo << endl;
    cout << "Nombre: " << p.nombre << endl;
    cout << "Cantidad inicial: " << p.cantidadInicial << endl;
    cout << "Precio unitario: " << p.precio << endl;
}

// Modifica un registro con acceso aleatorio: leer, reposicionar (seekp) y sobrescribir
void modificarProducto()
{
    cout << "\n--- Modificar producto ---" << endl;
    int codigo = leerEntero("Codigo del producto a modificar: ", 1, 1000000);

    fstream archivo(ARCHIVO_PRODUCTOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open())
    {
        cout << "No hay productos registrados." << endl;
        return;
    }

    Producto p;
    while (archivo.read((char *)&p, sizeof(Producto)))
    {
        if (p.codigo == codigo)
        {
            cout << "Producto actual: " << p.nombre << " | cantidad inicial " << p.cantidadInicial
                 << " | precio " << p.precio << endl;
            leerTexto("Nuevo nombre: ", p.nombre, sizeof(p.nombre));
            p.cantidadInicial = leerEntero("Nueva cantidad inicial: ", 0, 1000000);
            p.precio = leerDecimal("Nuevo precio unitario: ", 0);

            archivo.seekp(-(streamoff)sizeof(Producto), ios::cur);
            archivo.write((char *)&p, sizeof(Producto));
            archivo.close();
            cout << "Producto modificado correctamente." << endl;
            return;
        }
    }
    cout << "No existe un producto con el codigo " << codigo << "." << endl;
}

// Agrega una línea al archivo de texto VENTAS.txt
void adicionarVenta()
{
    cout << "\n--- Adicionar venta ---" << endl;
    int codigo = leerEntero("Codigo del producto comprado: ", 1, 1000000);
    Producto p;
    if (!buscarProducto(codigo, p))
    {
        cout << "No existe un producto con el codigo " << codigo << "." << endl;
        return;
    }

    string ci = leerCadena("CI del cliente: ");
    string cliente = aMayusculas(leerCadena("Nombre del cliente: "));
    int cantidad = leerEntero("Cantidad: ", 1, 1000000);

    int disponible = p.cantidadInicial - totalVendido(codigo);
    if (cantidad > disponible)
    {
        cout << "Error: stock insuficiente. Disponible: " << disponible << "." << endl;
        return;
    }

    ofstream archivo(ARCHIVO_VENTAS, ios::out | ios::app);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_VENTAS << endl;
        return;
    }
    archivo << ci << "; " << cliente << "; " << codigo << "; " << cantidad << endl;
    archivo.close();
    cout << "Venta registrada correctamente." << endl;
}
