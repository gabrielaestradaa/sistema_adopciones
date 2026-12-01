/*
 * Proyecto Huellitas a Salvo, clase ListaLigada
 * Gabriela Estrada Guerrero
 *
 * Esta clase define una lista ligada de mascotas.
 * Es la lista principal del refugio: guarda las mascotas en orden
 * de ingreso e incluye merge sort para ordenar por nombre, edad,
 * especie, raza o tamano.
 */

#ifndef LISTA_H
#define LISTA_H

#include "mascota.h"

using namespace std;

// Cada nodo guarda una mascota y apunta al siguiente
struct Nodo {
    Mascota dato;
    Nodo* siguiente;

    Nodo() {
        siguiente = 0;
    }

    Nodo(Mascota m) {
        dato = m;
        siguiente = 0;
    }
};

class ListaLigada {

private:
    Nodo* inicio;
    Nodo* fin;      // ultimo nodo, para agregar sin recorrer la lista
    int tamano;

    // Da un numero a cada tamano para ordenarlos de chico a grande:
    // Pequeno 0, Mediano 1, Grande 2 y cualquier otro 3. O(1)
    int rangoTamano(string t) {
        if (t == "Pequeno") return 0;
        if (t == "Mediano") return 1;
        if (t == "Grande") return 2;
        return 3;
    }

    // Regresa true si a va antes que b (o son iguales).
    // Criterio: 1 nombre, 2 edad, 3 especie, 4 raza, 5 tamano. O(1)
    bool menorIgual(Mascota& a, Mascota& b, int criterio) {
        if (criterio == 1) {
            return a.getNombre() <= b.getNombre();
        } else if (criterio == 2) {
            return a.getEdad() <= b.getEdad();
        } else if (criterio == 3) {
            return a.getEspecie() <= b.getEspecie();
        } else if (criterio == 4) {
            return a.getRaza() <= b.getRaza();
        } else {
            return rangoTamano(a.getTamano()) <= rangoTamano(b.getTamano());
        }
    }

    // Parte la lista a la mitad y regresa el inicio de la segunda parte.
    // Un apuntador avanza de 2 en 2 y otro de 1 en 1. O(n)
    Nodo* dividir(Nodo* cabeza) {
        Nodo* lento = cabeza;
        Nodo* rapido = cabeza->siguiente;

        while (rapido != 0 && rapido->siguiente != 0) {
            lento = lento->siguiente;
            rapido = rapido->siguiente->siguiente;
        }

        Nodo* segunda = lento->siguiente;
        lento->siguiente = 0;   // aqui se corta
        return segunda;
    }

    // Junta dos listas ordenadas en una sola lista ordenada. O(n)
    Nodo* mezclar(Nodo* a, Nodo* b, int criterio) {
        Nodo ficticio;            // nodo auxiliar para empezar la lista
        Nodo* cola = &ficticio;

        while (a != 0 && b != 0) {
            if (menorIgual(a->dato, b->dato, criterio)) {
                cola->siguiente = a;
                a = a->siguiente;
            } else {
                cola->siguiente = b;
                b = b->siguiente;
            }
            cola = cola->siguiente;
        }

        // lo que sobra ya esta ordenado
        if (a != 0) {
            cola->siguiente = a;
        } else {
            cola->siguiente = b;
        }

        return ficticio.siguiente;
    }

    // Merge sort: divide, ordena cada mitad y las mezcla. O(n log n)
    Nodo* mergeSort(Nodo* cabeza, int criterio) {
        if (cabeza == 0 || cabeza->siguiente == 0) {
            return cabeza;   // 0 o 1 nodos ya esta ordenada
        }

        Nodo* segunda = dividir(cabeza);
        Nodo* izquierda = mergeSort(cabeza, criterio);
        Nodo* derecha = mergeSort(segunda, criterio);
        return mezclar(izquierda, derecha, criterio);
    }

public:
    // Crea una lista vacia. O(1)
    ListaLigada() {
        inicio = 0;
        fin = 0;
        tamano = 0;
    }

    // Libera todos los nodos. O(n)
    ~ListaLigada() {
        vaciar();
    }

    // No se permite copiar la lista
    ListaLigada(const ListaLigada&) = delete;
    ListaLigada& operator=(const ListaLigada&) = delete;

    // Borra todos los nodos. O(n)
    void vaciar() {
        Nodo* actual = inicio;
        while (actual != 0) {
            Nodo* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        inicio = 0;
        fin = 0;
        tamano = 0;
    }

    // Agrega una mascota al final. O(1)
    void agregarAlFinal(Mascota m) {
        Nodo* nuevo = new Nodo(m);

        if (inicio == 0) {
            inicio = nuevo;
        } else {
            fin->siguiente = nuevo;
        }
        fin = nuevo;
        tamano++;
    }

    // Regresa el id mas grande + 1, para la siguiente mascota. O(n)
    int siguienteId() {
        int mayor = 0;
        Nodo* actual = inicio;
        while (actual != 0) {
            if (actual->dato.getId() > mayor) {
                mayor = actual->dato.getId();
            }
            actual = actual->siguiente;
        }
        return mayor + 1;
    }

    // Ordena la lista con merge sort y actualiza el ultimo nodo. O(n log n)
    void ordenar(int criterio) {
        if (tamano < 2) return;

        inicio = mergeSort(inicio, criterio);

        fin = inicio;
        while (fin->siguiente != 0) {
            fin = fin->siguiente;
        }
    }

    // O(1)
    bool estaVacia() { return tamano == 0; }

    // O(1)
    int getTamano() { return tamano; }

    // O(1)
    Nodo* getInicio() { return inicio; }
};

#endif