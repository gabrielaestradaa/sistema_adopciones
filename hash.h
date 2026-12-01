/*
 * Proyecto Huellitas a Salvo, clase TablaHash
 * Gabriela Estrada Guerrero
 *
 * Esta clase define una tabla hash para buscar mascotas por id.
 * Usa la logica vista en clase: dos arreglos, keys (los ids) y
 * values (las mascotas). La mascota con id X va en la posicion
 * X % size. Si esa posicion ya esta ocupada (colision) se prueba
 * la siguiente, y asi hasta encontrar una libre (prueba lineal).
 */

#ifndef HASH_H
#define HASH_H

#include "mascota.h"

using namespace std;

class TablaHash {

private:
    unsigned int size;    // numero de casillas
    unsigned int count;   // casillas ocupadas

    int* keys;            // ids de las mascotas
    int initialValue;     // valor de una casilla vacia (0, no hay id 0)
    Mascota* values;      // mascotas

    // Funcion hash: posicion donde empieza a buscar un id. O(1)
    unsigned int func(int k) const {
        return k % size;
    }

    // Regresa la posicion del id, o -1 si no esta.
    // Avanza de una en una desde func(k). Como nunca se borra,
    // al llegar a una casilla vacia ya se sabe que el id no esta.
    // O(1) en promedio, O(n) en el peor caso
    long indexOf(int k) const {
        unsigned int i, start;

        start = i = func(k);
        do {
            if (keys[i] == k) {
                return i;
            }
            if (keys[i] == initialValue) {
                return -1;
            }
            i = (i + 1) % size;
        } while (start != i);
        return -1;
    }

public:
    // Crea la tabla con todas las casillas vacias. O(size)
    TablaHash(unsigned int sze) {
        size = sze;
        count = 0;
        initialValue = 0;

        keys = new int[size];
        values = new Mascota[size];

        for (unsigned int i = 0; i < size; i++) {
            keys[i] = initialValue;
        }
    }

    // Libera la memoria de los arreglos. O(1)
    ~TablaHash() {
        delete [] keys;
        keys = 0;
        delete [] values;
        values = 0;
        size = 0;
        count = 0;
    }

    // No se permite copiar la tabla
    TablaHash(const TablaHash&) = delete;
    TablaHash& operator=(const TablaHash&) = delete;

    // Regresa true si ya no hay casillas libres. O(1)
    bool full() const {
        return (count >= size);
    }

    // Guarda una mascota con su id. Si el id ya existe, la reemplaza.
    // Regresa false si la tabla esta llena.
    // O(1) en promedio, O(n) en el peor caso
    bool put(int k, Mascota v) {
        unsigned int i, start;
        long pos;

        pos = indexOf(k);
        if (pos != -1) {
            values[pos] = v;
            return true;
        }

        if (full()) {
            return false;
        }

        start = i = func(k);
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

    // Regresa true si el id esta en la tabla.
    // O(1) en promedio, O(n) en el peor caso
    bool contains(int k) const {
        return (indexOf(k) != -1);
    }

    // Regresa la mascota con ese id. Hay que revisar antes con
    // contains; si no existe regresa una mascota vacia.
    // O(1) en promedio, O(n) en el peor caso
    Mascota get(int k) const {
        long pos = indexOf(k);
        if (pos != -1) {
            return values[pos];
        }
        return Mascota();
    }
};

#endif