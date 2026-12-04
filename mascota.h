 /*
 * Huellitas a Salvo
 * Gabriela Estrada Guerrero
 * 
 * Clase Mascota.
 * Contiene los datos de cada mascota:
 * id, nombre, especie, raza, edad y tamano.
 */

#ifndef MASCOTA_H
#define MASCOTA_H
 
#include <iostream>
#include <string>
 
using namespace std;
 
// Clase que guarda los datos de una mascota del refugio
class Mascota {
 
private:
    int id;
    string nombre;
    string especie;
    string raza;
    int edad;
    string tamano;
 
public:
    // Constructor vacio, deja el id y la edad en 0.
    Mascota() {
        id = 0;
        edad = 0;
    }
 
    // Constructor con todos los datos. Recibe el id, el nombre, la
    // especie, la raza, la edad y el tamano de la mascota.
    Mascota(int id, string nombre, string especie,
            string raza, int edad, string tamano) {
        this->id = id;
        this->nombre = nombre;
        this->especie = especie;
        this->raza = raza;
        this->edad = edad;
        this->tamano = tamano;
    }
 
    int getId() const { return id; }
    string getNombre() const { return nombre; }
    string getEspecie() const { return especie; }
    string getRaza() const { return raza; }
    int getEdad() const { return edad; }
    string getTamano() const { return tamano; }
 
    // Imprime la mascota en una linea.
    void mostrar() const {
        cout << id << " | " << nombre << " | " << especie << " | "
             << raza << " | " << edad << " | " << tamano << endl;
    }
};
 
#endif