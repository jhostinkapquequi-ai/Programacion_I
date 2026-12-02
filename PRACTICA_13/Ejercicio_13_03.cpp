// Materia: Programación I, Paralelo 4
// Autor:Jhostin Daniel Kapquequi Huacani.
// Fecha creación: 20/11/2026
// Número de ejercicio: 3

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace std;

struct Pizza
{
    int codigo;
    char nombre[30];
    char tipo[15];
    char tamano[15];
    double precio; // precio base (de la pizza tradicional)
};

struct Venta
{
    string carnet;
    int codigo;
    string tamano;
    int cantidad;
};

const string ARCHIVO_PIZZAS = "PRODUCTO.BIN";
const string ARCHIVO_TEMPORAL = "TEMP.BIN";
const string ARCHIVO_VENTAS = "VENTAS.TXT";

const char *TIPOS[2] = {"TRADICIONAL", "ESPECIAL"};
const char *TAMANOS[5] = {"XS", "MEDIANA", "GRANDE", "FAMILIAR", "INTERMINABLE"};

string recortar(const string &texto);
string aMayusculas(string texto);
string leerCadena(const string &mensaje);
void leerTexto(const string &mensaje, char *destino, size_t tam);
int leerEntero(const string &mensaje, int minimo, int maximo);
double leerDecimal(const string &mensaje, double minimo);

double precioFinal(const Pizza &pizza);
bool buscarPizza(int codigo, Pizza &pizza);
bool parsearVenta(const string &linea, Venta &venta);
int totalVendido(const Pizza &pizza);

void adicionarPizza();
void listarPizzas();
void modificarPrecio();
void eliminarPizza();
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
            adicionarPizza();
            break;
        case 2:
            listarPizzas();
            break;
        case 3:
            modificarPrecio();
            break;
        case 4:
            eliminarPizza();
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
    cout << "\n===== MENU PIZZERIA ELIS =====" << endl;
    cout << "1. Adicionar Pizza" << endl;
    cout << "2. Listado de Pizzas" << endl;
    cout << "3. Modificar el precio de la Pizza segun el codigo" << endl;
    cout << "4. Eliminar una Pizza" << endl;
    cout << "5. Adicionar Venta de Pizzas" << endl;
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

// La pizza ESPECIAL cuesta 10% más que la TRADICIONAL
double precioFinal(const Pizza &pizza)
{
    if (strcmp(pizza.tipo, "ESPECIAL") == 0)
        return pizza.precio * 1.10;
    return pizza.precio;
}

bool buscarPizza(int codigo, Pizza &pizza)
{
    ifstream archivo(ARCHIVO_PIZZAS, ios::in | ios::binary);
    if (!archivo.is_open())
        return false;
    while (archivo.read((char *)&pizza, sizeof(Pizza)))
    {
        if (pizza.codigo == codigo)
            return true;
    }
    return false;
}

// Formato de línea: CARNET;CODIGO;TAMAÑO;CANTIDAD
bool parsearVenta(const string &linea, Venta &venta)
{
    istringstream ss(linea);
    string carnet, codigo, tamano, cantidad;
    getline(ss, carnet, ';');
    getline(ss, codigo, ';');
    getline(ss, tamano, ';');
    getline(ss, cantidad, ';');
    try
    {
        venta.carnet = recortar(carnet);
        venta.codigo = stoi(recortar(codigo));
        venta.tamano = aMayusculas(recortar(tamano));
        venta.cantidad = stoi(recortar(cantidad));
    }
    catch (...)
    {
        return false;
    }
    return !venta.tamano.empty();
}

// Suma las pizzas vendidas con ese código y ese tamaño
int totalVendido(const Pizza &pizza)
{
    ifstream archivo(ARCHIVO_VENTAS);
    if (!archivo.is_open())
        return 0;
    int total = 0;
    string linea;
    while (getline(archivo, linea))
    {
        Venta v;
        if (parsearVenta(linea, v) && v.codigo == pizza.codigo && v.tamano == pizza.tamano)
            total += v.cantidad;
    }
    return total;
}

void adicionarPizza()
{
    Pizza p;
    memset(&p, 0, sizeof(p));

    cout << "\n--- Adicionar pizza ---" << endl;
    p.codigo = leerEntero("Codigo: ", 1, 1000000);
    Pizza existente;
    if (buscarPizza(p.codigo, existente))
    {
        cout << "Error: ya existe una pizza con el codigo " << p.codigo << "." << endl;
        return;
    }
    leerTexto("Nombre: ", p.nombre, sizeof(p.nombre));

    cout << "Tipo: 1. TRADICIONAL  2. ESPECIAL" << endl;
    strcpy(p.tipo, TIPOS[leerEntero("Seleccione el tipo: ", 1, 2) - 1]);

    cout << "Tamano: 1. XS  2. MEDIANA  3. GRANDE  4. FAMILIAR  5. INTERMINABLE" << endl;
    strcpy(p.tamano, TAMANOS[leerEntero("Seleccione el tamano: ", 1, 5) - 1]);

    p.precio = leerDecimal("Precio (Bs, precio de la pizza tradicional de ese tamano): ", 0);

    ofstream archivo(ARCHIVO_PIZZAS, ios::out | ios::app | ios::binary);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_PIZZAS << endl;
        return;
    }
    archivo.write((char *)&p, sizeof(Pizza));
    archivo.close();
    cout << "Pizza registrada correctamente." << endl;
}

void listarPizzas()
{
    ifstream archivo(ARCHIVO_PIZZAS, ios::in | ios::binary);
    if (!archivo.is_open())
    {
        cout << "No hay pizzas registradas." << endl;
        return;
    }

    cout << "\nLISTADO DE PIZZAS" << endl;
    cout << left << setw(8) << "CODIGO" << setw(16) << "NOMBRE" << setw(14) << "TIPO"
         << setw(16) << "TAMAÑO" << right << setw(10) << "PRECIO" << setw(10) << "CANTIDAD"
         << setw(10) << "TOTAL" << endl;

    cout << fixed << setprecision(2);
    Pizza p;
    while (archivo.read((char *)&p, sizeof(Pizza)))
    {
        int cantidad = totalVendido(p);
        double precio = precioFinal(p);
        cout << left << setw(8) << p.codigo << setw(16) << p.nombre << setw(14) << p.tipo
             << setw(16) << p.tamano << right << setw(10) << precio << setw(10) << cantidad
             << setw(10) << precio * cantidad << endl;
    }
    archivo.close();
}

// Acceso aleatorio: leer, reposicionar con seekp y sobrescribir el registro
void modificarPrecio()
{
    cout << "\n--- Modificar precio ---" << endl;
    int codigo = leerEntero("Codigo de la pizza: ", 1, 1000000);

    fstream archivo(ARCHIVO_PIZZAS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open())
    {
        cout << "No hay pizzas registradas." << endl;
        return;
    }

    Pizza p;
    while (archivo.read((char *)&p, sizeof(Pizza)))
    {
        if (p.codigo == codigo)
        {
            cout << "Pizza: " << p.nombre << " " << p.tipo << " " << p.tamano
                 << " | precio base actual: " << p.precio << " Bs" << endl;
            p.precio = leerDecimal("Nuevo precio (Bs, precio de la pizza tradicional): ", 0);

            archivo.seekp(-(streamoff)sizeof(Pizza), ios::cur);
            archivo.write((char *)&p, sizeof(Pizza));
            archivo.close();
            cout << "Precio actualizado correctamente." << endl;
            return;
        }
    }
    cout << "No existe una pizza con el codigo " << codigo << "." << endl;
}

// Eliminación física: copia al archivo temporal todo menos el registro, y reemplaza el original
void eliminarPizza()
{
    cout << "\n--- Eliminar pizza ---" << endl;
    int codigo = leerEntero("Codigo de la pizza a eliminar: ", 1, 1000000);

    ifstream original(ARCHIVO_PIZZAS, ios::in | ios::binary);
    if (!original.is_open())
    {
        cout << "No hay pizzas registradas." << endl;
        return;
    }
    ofstream temporal(ARCHIVO_TEMPORAL, ios::out | ios::binary);
    if (!temporal.is_open())
    {
        cout << "Error: No se pudo crear el archivo temporal." << endl;
        return;
    }

    bool eliminada = false;
    Pizza p;
    while (original.read((char *)&p, sizeof(Pizza)))
    {
        if (p.codigo == codigo)
            eliminada = true;
        else
            temporal.write((char *)&p, sizeof(Pizza));
    }
    original.close();
    temporal.close();

    if (!eliminada)
    {
        remove(ARCHIVO_TEMPORAL.c_str());
        cout << "No existe una pizza con el codigo " << codigo << "." << endl;
        return;
    }
    remove(ARCHIVO_PIZZAS.c_str());
    rename(ARCHIVO_TEMPORAL.c_str(), ARCHIVO_PIZZAS.c_str());
    cout << "Pizza eliminada correctamente." << endl;
}

// Agrega una línea al archivo de texto VENTAS.TXT
void adicionarVenta()
{
    cout << "\n--- Adicionar venta ---" << endl;
    int codigo = leerEntero("Codigo de la pizza: ", 1, 1000000);
    Pizza p;
    if (!buscarPizza(codigo, p))
    {
        cout << "No existe una pizza con el codigo " << codigo << "." << endl;
        return;
    }

    string carnet = leerCadena("Carnet del cliente: ");
    cout << "La pizza " << codigo << " (" << p.nombre << ") es de tamano " << p.tamano << "." << endl;
    string tamano = aMayusculas(leerCadena("Tamano: "));
    if (tamano != p.tamano)
    {
        cout << "Error: el tamano no coincide con el de la pizza registrada (" << p.tamano << ")." << endl;
        return;
    }
    int cantidad = leerEntero("Cantidad de pizzas vendidas: ", 1, 1000000);

    ofstream archivo(ARCHIVO_VENTAS, ios::out | ios::app);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir " << ARCHIVO_VENTAS << endl;
        return;
    }
    archivo << carnet << ";" << codigo << ";" << tamano << ";" << cantidad << endl;
    archivo.close();
    cout << "Venta registrada correctamente." << endl;
}
