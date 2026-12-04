/*
 * Huellitas a Salvo
 * Gabriela Estrada Guerrero
 *
 * Tabla hash para buscar mascotas mediante su ID.
 * Guarda los identificadores y los datos de cada mascota en dos arreglos.
 * Utiliza prueba lineal para encontrar otra casilla cuando ocurre
 * una colision.
 */

#ifndef HASH_H
#define HASH_H

#include "mascota.h"

using namespace std;

class TablaHash {

private:
    unsigned int size;    // Cantidad total de casillas.
    unsigned int count;   // Cantidad de casillas ocupadas.

    unsigned int (*func) (const int);   // Funcion para calcular la posicion.
    int* keys;            // Arreglo que guarda los IDs.
    int initialValue;     // Valor que indica que una casilla esta vacia.
    Mascota* values;      // Arreglo que guarda los datos de las mascotas.

    // Funcion que se utiliza si no se proporciona otra funcion hash.
    // Regresa el mismo ID.
    static unsigned int funcionPorDefecto(const int k) {
        return k;
    }

    /*
     * Busca la posicion de un ID en la tabla.
     * Si no encuentra el ID, regresa -1.
     *
     * Comienza en la posicion calculada con la funcion hash.
     * Si encuentra una casilla ocupada por otro ID, avanza a la siguiente.
     * Si encuentra una casilla vacia, significa que el ID no esta.
     */
    long indexOf(int k) const {
        unsigned int i, start;

        start = i = func(k) % size;
        do {
            if (keys[i] == initialValue) {
                return -1;
            }
            if (keys[i] == k) {
                return i;
            }
            i = (i + 1) % size;
        } while (start != i);
        return -1;
    }

public:
    /*
     * Crea la tabla hash y prepara todas sus casillas.
     * sze indica el numero de casillas.
     * init es el valor que representa una casilla vacia.
     * f es la funcion hash que se va a utilizar.
     *
     * Si el tamano es 0, se cambia a 1.
     * Si no se recibe una funcion hash, se utiliza la funcion por defecto.
     */
    TablaHash(unsigned int sze, int init, unsigned int (*f) (const int)) {
        size = sze;
        if (size == 0) {
            size = 1;
        }

        count = 0;
        func = f;
        if (func == 0) {
            func = funcionPorDefecto;
        }
        initialValue = init;

        keys = new int[size];
        values = new Mascota[size];

        // Marca todas las casillas como vacias.
        for (unsigned int i = 0; i < size; i++) {
            keys[i] = initialValue;
        }
    }

    // Libera la memoria que se reservo para los dos arreglos.
    ~TablaHash() {
        delete [] keys;
        keys = 0;
        delete [] values;
        values = 0;
        size = 0;
        count = 0;
    }

    // Evita que se hagan copias de la tabla hash.
    TablaHash(const TablaHash&) = delete;
    TablaHash& operator=(const TablaHash&) = delete;

    // Indica si ya no quedan casillas disponibles.
    bool full() const {
        return (count >= size);
    }

    /*
     * Agrega una mascota a la tabla usando su ID.
     * Si el ID ya existe, actualiza los datos de esa mascota.
     * Si hay una colision, busca la siguiente casilla disponible.
     * Regresa false si la tabla esta llena o si el ID es el valor reservado.
     */
    bool put(int k, Mascota v) {
        unsigned int i, start;
        long pos;

        if (k == initialValue) {
            return false;
        }

        pos = indexOf(k);
        if (pos != -1) {
            values[pos] = v;
            return true;
        }

        if (full()) {
            return false;
        }

        start = i = func(k) % size;
        do {
            if (keys[i] == initialValue) {
                keys[i] = k;
                values[i] = v;
                count++;
                return true;
            }
            i = (i + 1) % size;
        } while (start != i);
        return false;
    }

    // Comprueba si un ID existe en la tabla hash.
    bool contains(int k) const {
        return (indexOf(k) != -1);
    }

    /*
     * Busca y regresa la mascota que corresponde al ID.
     * Si el ID no existe, regresa una mascota vacia.
     * Se puede utilizar contains antes para comprobar si existe.
     */
    Mascota get(int k) const {
        long pos = indexOf(k);
        if (pos != -1) {
            return values[pos];
        }
        return Mascota();
    }
};

#endif