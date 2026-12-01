/*
 * Proyecto Huellitas a Salvo, clase Mascota
 * Gabriela Estrada Guerrero
 *
 * Esta clase define un objeto de tipo Mascota.
 * Guarda los datos de cada animal del refugio: id, nombre,
 * especie, raza, edad y tamano.
 */

#ifndef MASCOTA_H
#define MASCOTA_H

#include <iostream>
#include <string>

using namespace std;

class Mascota {

private:
    int id;
    string nombre;
    string especie;
    string raza;
    int edad;
    string tamano;

public:
    // Constructor vacio. O(1)
    Mascota() {
        id = 0;
        edad = 0;
    }

    // Constructor con todos los datos. O(1)
    Mascota(int id, string nombre, string especie,
            string raza, int edad, string tamano) {
        this->id = id;
        this->nombre = nombre;
        this->especie = especie;
        this->raza = raza;
        this->edad = edad;
        this->tamano = tamano;
    }

    // Getters. O(1)
    int getId() const { return id; }
    string getNombre() const { return nombre; }
    string getEspecie() const { return especie; }
    string getRaza() const { return raza; }
    int getEdad() const { return edad; }
    string getTamano() const { return tamano; }

    // Imprime la mascota en una linea. O(1)
    void mostrar() const {
        cout << id << " | " << nombre << " | " << especie << " | "
             << raza << " | " << edad << " | " << tamano << endl;
    }
};

#endif