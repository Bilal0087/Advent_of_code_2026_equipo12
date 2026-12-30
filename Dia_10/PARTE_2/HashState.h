
#ifndef HASHSTATE_H
#define HASHSTATE_H

#include <stdexcept>
#include "StateEntry.h"
#include "ListLinked.h"

// Tabla hash para guardar estados y su profundidad.
class HashState {

private:
    // Numero de elementos guardados.
    int n;
    // Numero de posiciones de la tabla.
    int max;

    // Cada posicion contiene una lista para resolver colisiones.
    ListLinked<StateEntry>** table;

    // Calcula la posicion de la tabla que corresponde al estado.
    int h(const State& key) const {
        // Combinamos las coordenadas de todos los robots.
        unsigned long long  resultado = 0;

        for (const Position& p : key.getRobots()) {
            resultado = resultado * 31 + p.row;
            resultado = resultado * 31 + p.col;
        }

        // El modulo asegura que el indice este dentro de la tabla.
        return resultado % max;
    }

public:

    // Crea la tabla y sus listas.
    HashState(int size) : n(0), max(size) {

        if (size < 1) {
            throw std::invalid_argument("Tamano debe ser mayor que 0");
        }

        // Reservamos espacio para los punteros a las listas.
        table = new ListLinked<StateEntry>*[size];

        for (int i = 0; i < size; i++) {
            table[i] = new ListLinked<StateEntry>();
        }
    }

    // Liberamos las listas y despues la tabla.
    ~HashState() {
        for (int i = 0; i < max; i++) {
            delete table[i];
        }

        delete[] table;
    }

    // Inserta un estado junto con su profundidad.
    void insert(State key, int value) {

        int index = h(key);

        StateEntry entry(key, value);

        // Evitamos insertar un estado que ya existe.
        if (table[index]->search(entry) != -1) {
            throw std::runtime_error("Ya existe este estado");
        }

        table[index]->prepend(entry);
        n++;
    }

    // Comprueba si el estado esta guardado.
    bool contains(State key) {

        int index = h(key);

        StateEntry entry(key, 0);

        return table[index]->search(entry) != -1;
    }

    // Devuelve la profundidad asociada al estado.
    int search(State key) {

        int index = h(key);

        StateEntry entry(key, 0);

        int pos = table[index]->search(entry);

        if (pos != -1) {
            return table[index]->get(pos).value;
        }

        throw std::runtime_error("Estado no encontrado");
    }

    // Elimina un estado y devuelve su valor.
    int remove(State key) {

        int index = h(key);

        StateEntry entry(key, 0);

        int pos = table[index]->search(entry);

        if (pos != -1) {
            int value = table[index]->get(pos).value;

            table[index]->remove(pos);

            n--;

            return value;
        }

        throw std::runtime_error("Estado no encontrado");
    }

    // Numero actual de elementos.
    int entries() const {
        return n;
    }

    // Capacidad de la tabla.
    int capacity() const {
        return max;
    }
};

#endif

