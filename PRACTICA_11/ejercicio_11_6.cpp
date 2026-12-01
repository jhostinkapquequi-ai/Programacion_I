// Materia: Programación I, Paralelo 4
// Autor: jhostin daniel kapquequi huacani.
// Fecha creación: 30/10/2026

#include <iostream>
#include <vector>
#include <cctype> 
using namespace std;

struct Contacto
{
    char nombrecompleto[123];
    int telefono;
};

void agregar(int n, vector<Contacto>&agenda);

void buscarContactos(vector<Contacto>& agenda, char textoBuscado[]);

bool contieneTexto(char texto[], char subcadena[]);

int main()
{
    int n;
    char criterioBusqueda[50];
    cout << "Ingrese la cantidad de contactos: ";
    cin >> n;
    cin.ignore();

    vector<Contacto>agenda(n);
    agregar(n, agenda);
    
    cout << "\nIngrese el texto a buscar en la lista de contactos: ";
    cin.getline(criterioBusqueda, 50);

    buscarContactos(agenda, criterioBusqueda);

    return 0;
};

void agregar(int n, vector<Contacto>&agenda)
{
    for (int i=0; i<n; i++)
    {
        cout << "\ncontacto "<<i+1<<": "<<endl;
        cout << "ingrese el nombre completo: ";
        cin.getline(agenda[i].nombrecompleto, 124);
        cout << "\ningrese el numero de telefono: ";
        cin >> agenda[i].telefono;
        cin.ignore();
    }
}



void buscarContactos(vector<Contacto>& agenda, char textoBuscado[]) {
    bool encontrado = false;

    cout << "\n--- Resultados de busqueda para \"" << textoBuscado << "\" ---\n";

    for (size_t i = 0; i < agenda.size(); i++) {
        if (contieneTexto(agenda[i].nombrecompleto, textoBuscado)) {
            cout << "Nombre: " << agenda[i].nombrecompleto<< " | Telefono: " << agenda[i].telefono << endl;
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "No se encontraron contactos con ese texto.\n";
    }
}


bool contieneTexto(char texto[], char subcadena[]) {
    if (subcadena[0] == '\0') {
        return true;
    }

    for (int i = 0; texto[i] != '\0'; i++) {
        int j = 0;
        while (subcadena[j] != '\0' && texto[i + j] != '\0' && tolower(texto[i + j]) == tolower(subcadena[j])) {
            j++;
        }

        // Si llegamos al final de 'subcadena', es que se encontro completa
        if (subcadena[j] == '\0') {
            return true;
        }
    }

    return false;
}