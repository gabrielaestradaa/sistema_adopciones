/*
 * Huellitas a Salvo
 * Gabriela Estrada Guerrero
 *
 * Programa para administrar las mascotas de un refugio.
 * Permite registrar, buscar, ordenar y filtrar mascotas.
 * La informacion se carga y se guarda en mascotas.csv.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include "lista.h"
#include "hash.h"

using namespace std;

// Regresa el mismo ID para calcular la posicion en la tabla hash.
unsigned int funcionHash(const int k) {
    return k;
}

// Escribe los datos de una mascota en una linea del archivo CSV.
void escribirMascota(ostream& salida, const Mascota& m) {
    salida << m.getId() << "," << m.getNombre() << ","
           << m.getEspecie() << "," << m.getRaza() << ","
           << m.getEdad() << "," << m.getTamano() << "\n";
}

// Revisa si un caracter es una letra.
bool esLetra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/*
 * Muestra las opciones de tamano y regresa la seleccion.
 * Si conOpcionVacia es true, tambien permite elegir no filtrar.
 */
string pedirTamano(bool conOpcionVacia) {
    int opcion;

    cout << "Tamano:\n";
    cout << "  1. Pequeno\n";
    cout << "  2. Mediano\n";
    cout << "  3. Grande\n";
    if (conOpcionVacia) cout << "  0. No filtrar\n";
    cout << "Elige una opcion: ";

    int minimo = conOpcionVacia ? 0 : 1;
    while (!(cin >> opcion) || opcion < minimo || opcion > 3) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Opcion invalida. Elige una opcion: ";
    }

    if (opcion == 1) return "Pequeno";
    if (opcion == 2) return "Mediano";
    if (opcion == 3) return "Grande";
    return "";
}

// Comprueba que el texto tenga letras y espacios.
// Tambien permite caracteres con acentos y la letra ñ.
bool esTextoValido(const string& texto) {
    bool tieneLetra = false;
    for (size_t i = 0; i < texto.size(); i++) {
        unsigned char c = texto[i];
        if (esLetra(c) || c >= 128) {
            tieneLetra = true;
        } else if (c != ' ') {
            return false;   // No permite numeros ni otros simbolos.
        }
    }
    return tieneLetra;
}

// Solicita un texto y lo vuelve a pedir si no cumple las condiciones.
string pedirTexto(const string& mensaje) {
    string texto;
    cout << mensaje;
    getline(cin, texto);

    while (!esTextoValido(texto)) {
        cout << "Dato invalido. Solo se permiten letras y espacios.\n";
        cout << mensaje;
        getline(cin, texto);
    }
    return texto;
}

// Lee las mascotas del archivo y las agrega a la lista y a la tabla hash.
void cargarMascotas(const string& archivo, ListaLigada& mascotas,
                    TablaHash& tabla) {
    ifstream entrada(archivo);

    if (!entrada.is_open()) {
        cout << "No se pudo abrir el archivo: " << archivo << endl;
        return;
    }

    string linea;
    while (getline(entrada, linea)) {
        if (linea.empty()) continue;

        // Separa los datos de cada mascota usando las comas.
        stringstream ss(linea);
        string campo;
        vector<string> campos;

        while (getline(ss, campo, ',')) {
            campos.push_back(campo);
        }

        if (campos.size() < 6) continue;

        // Convierte el ID y la edad a numeros.
        // Si los datos no son validos, se ignora el registro.
        int id, edad;
        stringstream convId(campos[0]);
        stringstream convEdad(campos[4]);

        if (!(convId >> id) || !(convEdad >> edad) || id <= 0) {
            cout << "Se encontro un registro incorrecto: " << linea << endl;
            continue;
        }

        Mascota m(id, campos[1], campos[2], campos[3], edad, campos[5]);

        if (tabla.contains(id)) {
            cout << "Id repetido, se ignora: " << linea << endl;
        } else if (tabla.put(id, m)) {
            mascotas.agregarAlFinal(m);
        } else {
            cout << "La tabla esta llena, se ignora: " << linea << endl;
        }
    }
}

// Guarda todas las mascotas de la lista en el archivo CSV.
// El archivo se sobrescribe con los datos actuales.
void guardarMascotas(ListaLigada& mascotas, const string& archivo) {
    ofstream salida(archivo);

    if (!salida.is_open()) {
        cout << "No se pudo crear el archivo: " << archivo << endl;
        return;
    }

    Nodo* actual = mascotas.getInicio();
    while (actual != 0) {
        escribirMascota(salida, actual->dato);
        actual = actual->siguiente;
    }

    cout << "Datos guardados en " << archivo << endl;
}

// Funciones para mostrar las mascotas en forma de tabla.

/*
 * Guarda los datos de una mascota en un vector.
 * Cada posicion representa una columna de la tabla.
 * Convierte el ID y la edad a texto para poder mostrarlos.
 */
vector<string> celdasDe(const Mascota& m) {
    vector<string> celdas;   // Aqui se guardan los datos de la mascota.

    // Agrega cada dato al final del vector.
    celdas.push_back(to_string(m.getId()));
    celdas.push_back(m.getNombre());
    celdas.push_back(m.getEspecie());
    celdas.push_back(m.getRaza());
    celdas.push_back(to_string(m.getEdad()));
    celdas.push_back(m.getTamano());

    return celdas;
}

// Imprime los datos de una mascota respetando el ancho de cada columna.
void imprimirFila(const vector<string>& celdas, const vector<int>& anchos) {
    cout << "  ";
    for (size_t i = 0; i < celdas.size(); i++) {
        cout << left << setw(anchos[i]) << celdas[i];
        if (i + 1 < celdas.size()) cout << "   ";
    }
    cout << "\n";
}

// Dibuja la linea que separa los encabezados de los registros.
void imprimirSeparador(const vector<int>& anchos) {
    int total = 0;
    for (size_t i = 0; i < anchos.size(); i++) {
        total += anchos[i];
    }
    total += 3 * (anchos.size() - 1);
    cout << "  " << string(total, '-') << "\n";
}

// Muestra las mascotas en una tabla.
// Primero calcula el espacio necesario para cada columna.
void mostrarTodas(ListaLigada& mascotas, bool conTotal = true) {
    if (mascotas.estaVacia()) {
        cout << "No hay mascotas para mostrar." << endl;
        return;
    }

    vector<string> encabezado;
    encabezado.push_back("ID");
    encabezado.push_back("Nombre");
    encabezado.push_back("Especie");
    encabezado.push_back("Raza");
    encabezado.push_back("Edad");
    encabezado.push_back("Tamano");

    vector<int> anchos;
    for (size_t i = 0; i < encabezado.size(); i++) {
        anchos.push_back(encabezado[i].size());
    }

    // Recorre la lista para encontrar el dato mas largo de cada columna.
    Nodo* actual = mascotas.getInicio();
    while (actual != 0) {
        vector<string> celdas = celdasDe(actual->dato);
        for (size_t i = 0; i < celdas.size(); i++) {
            if ((int)celdas[i].size() > anchos[i]) {
                anchos[i] = celdas[i].size();
            }
        }
        actual = actual->siguiente;
    }

    // Muestra los encabezados y despues los registros.
    cout << "\n";
    imprimirFila(encabezado, anchos);
    imprimirSeparador(anchos);

    actual = mascotas.getInicio();
    while (actual != 0) {
        imprimirFila(celdasDe(actual->dato), anchos);
        actual = actual->siguiente;
    }

    if (!conTotal) return;
    int total = mascotas.getTamano();
    cout << "\n  Total: " << total
         << (total == 1 ? " mascota" : " mascotas") << "\n";
}

// Muestra una sola mascota utilizando el formato de la tabla.
void mostrarUna(const Mascota& m) {
    ListaLigada una;
    una.agregarAlFinal(m);
    mostrarTodas(una, false);
}

// Muestra la cantidad de mascotas y sus IDs registrados.
void mostrarIds(ListaLigada& mascotas) {
    if (mascotas.estaVacia()) {
        cout << "No hay mascotas registradas.\n";
        return;
    }

    cout << "\nHay " << mascotas.getTamano()
         << " mascotas. Ids disponibles:\n  ";

    int contador = 0;
    Nodo* actual = mascotas.getInicio();
    while (actual != 0) {
        cout << actual->dato.getId();
        contador++;

        if (actual->siguiente != 0) {
            if (contador % 10 == 0) {
                cout << ",\n  ";
            } else {
                cout << ", ";
            }
        }
        actual = actual->siguiente;
    }
    cout << "\n\n";
}

// Opciones del menu principal.

// 1. Registra una mascota nueva en la lista y en la tabla hash.
// Regresa false si la tabla ya esta llena.
bool agregarMascota(ListaLigada& mascotas, TablaHash& tabla) {
    string nombre, especie, raza, tamano;
    int edad;

    if (tabla.full()) {
        cout << "Ya no hay lugar para mas mascotas.\n";
        return false;
    }

    cin.ignore(1000, '\n');

    nombre = pedirTexto("Nombre: ");
    especie = pedirTexto("Especie: ");
    raza = pedirTexto("Raza: ");

    tamano = pedirTamano(false);

    cout << "Edad: ";
    while (!(cin >> edad) || edad < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Ingresa una edad valida: ";
    }

    Mascota nueva(mascotas.siguienteId(), nombre, especie, raza, edad, tamano);

    tabla.put(nueva.getId(), nueva);
    mascotas.agregarAlFinal(nueva);

    cout << "Mascota registrada con id " << nueva.getId() << endl;
    return true;
}

// 2. Muestra los IDs registrados y busca una mascota en la tabla hash.
void buscarMascota(ListaLigada& mascotas, TablaHash& tabla) {
    int id;

    mostrarIds(mascotas);
    if (mascotas.estaVacia()) return;

    cout << "Id a buscar: ";
    while (!(cin >> id)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Ingresa un id valido: ";
    }

    if (tabla.contains(id)) {
        mostrarUna(tabla.get(id));
    } else {
        cout << "No existe una mascota con id " << id << endl;
    }
}

// 3. Ordena una copia del catalogo con Merge Sort.
// La lista original conserva el orden en que llegaron las mascotas.
void verCatalogoOrdenado(ListaLigada& mascotas) {
    int criterio = -1;

    cout << "\nOrdenar por:\n";
    cout << "1. Nombre\n";
    cout << "2. Edad\n";
    cout << "3. Especie\n";
    cout << "4. Raza\n";
    cout << "5. Tamano\n";
    cout << "0. Volver\n";
    cout << "Elige una opcion: ";

    if (!(cin >> criterio)) {
        cin.clear();
        cin.ignore(1000, '\n');
        criterio = -1;
    }

    if (criterio == 0) {
        return;
    }
    if (criterio < 1 || criterio > 5) {
        cout << "Opcion invalida.\n";
        return;
    }

    ListaLigada copia;
    Nodo* actual = mascotas.getInicio();
    while (actual != 0) {
        copia.agregarAlFinal(actual->dato);
        actual = actual->siguiente;
    }

    copia.ordenar(criterio);
    mostrarTodas(copia);
}

// 4. Filtra las mascotas por especie, tamano o ambas caracteristicas.
void filtrarMascotas(ListaLigada& mascotas) {
    string especie, tamano;

    cin.ignore(1000, '\n');

    cout << "Especie, por ejemplo Perro (Enter para no filtrar): ";
    getline(cin, especie);
    tamano = pedirTamano(true);

    ListaLigada resultado;
    Nodo* actual = mascotas.getInicio();

    while (actual != 0) {
        Mascota& m = actual->dato;

        bool cumple = (especie == "" || m.getEspecie() == especie)
                   && (tamano == "" || m.getTamano() == tamano);

        if (cumple) {
            resultado.agregarAlFinal(m);
        }
        actual = actual->siguiente;
    }

    if (resultado.estaVacia()) {
        cout << "No hay mascotas con esas caracteristicas." << endl;
    } else {
        mostrarTodas(resultado);
    }
}

// Carga los registros y muestra el menu principal.
int main() {
    ListaLigada mascotas;
    TablaHash tabla(1009, 0, funcionHash);   // Tabla de 1009 casillas.
    cargarMascotas("mascotas.csv", mascotas, tabla);

    bool cambios = false;   // Indica si hay cambios pendientes por guardar.
    int opcion = -1;

    while (opcion != 7) {
        cout << "\n--- Refugio de Mascotas ---\n";
        cout << "     Huellitas a Salvo\n\n";
        cout << "1. Registrar mascota nueva\n";
        cout << "2. Buscar mascota\n";
        cout << "3. Ver catalogo ordenado\n";
        cout << "4. Filtrar mascotas disponibles\n";
        cout << "5. Ver todas las mascotas (Orden de ingreso)\n";
        cout << "6. Guardar cambios en el archivo\n";
        cout << "7. Salir\n";
        cout << "Elige una opcion: ";

        // Comprueba que la opcion ingresada sea un numero.
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = -1;
        }

        if (opcion == 1) {
            if (agregarMascota(mascotas, tabla)) cambios = true;
        } else if (opcion == 2) {
            buscarMascota(mascotas, tabla);
        } else if (opcion == 3) {
            verCatalogoOrdenado(mascotas);
        } else if (opcion == 4) {
            filtrarMascotas(mascotas);
        } else if (opcion == 5) {
            mostrarTodas(mascotas);
        } else if (opcion == 6) {
            guardarMascotas(mascotas, "mascotas.csv");
            cambios = false;
        } else if (opcion == 7) {
            if (cambios) {
                char respuesta;
                cout << "Hay cambios sin guardar. "
                     << "Guardarlos antes de salir? (s/n): ";
                cin >> respuesta;

                if (respuesta == 's' || respuesta == 'S') {
                    guardarMascotas(mascotas, "mascotas.csv");
                }
            }
            cout << "Gracias por usar Huellitas a Salvo.\n";
        } else {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}