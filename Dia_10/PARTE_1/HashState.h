
#ifndef HASHSTATE_H
#define HASHSTATE_H

#include <stdexcept>
#include "StateEntry.h"
#include "ListLinked.h"

// Tabla hash para guardar estados y su profundidad.
class HashState {

private:
    // Numero de estados guardados.
    int n;
    // Numero de posiciones de la tabla.
    int max;

    // Cada posicion apunta a una lista para resolver colisiones.
    ListLinked<StateEntry>** table;

    // Calcula el indice que corresponde a un estado.
    int h(const State& key) const {
        // Combinamos las coordenadas de los robots.
        unsigned long long  resultado = 0;

        for (const Position& p : key.getRobots()) {
            resultado = resultado * 31 + p.row;
            resultado = resultado * 31 + p.col;
        }

        // El indice queda dentro del tamaño de la tabla.
        return resultado % max;
    }

public:

    // Reserva la tabla y crea sus listas.
    HashState(int size) : n(0), max(size) {

        if (size < 1) {
            throw std::invalid_argument("Tamano debe ser mayor que 0");
        }

        table = new ListLinked<StateEntry>*[size];

        for (int i = 0; i < size; i++) {
            table[i] = new ListLinked<StateEntry>();
        }
    }

    // Libera la memoria reservada para la tabla.
    ~HashState() {
        for (int i = 0; i < max; i++) {
            delete table[i];
        }

        delete[] table;
    }

    // Inserta un estado con el valor asociado.
    void insert(State key, int value) {

        int index = h(key);

        StateEntry entry(key, value);

        // Comprobamos que el estado no este repetido.
        if (table[index]->search(entry) != -1) {
            throw std::runtime_error("Ya existe este estado");
        }

        table[index]->prepend(entry);
        n++;
    }

    // Indica si un estado ya esta guardado.
    bool contains(State key) {

        int index = h(key);

        StateEntry entry(key, 0);

        return table[index]->search(entry) != -1;
    }

    // Busca un estado y devuelve su profundidad.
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

    // Devuelve cuantos estados hay guardados.
    int entries() const {
        return n;
    }

    // Devuelve la capacidad de la tabla.
    int capacity() const {
        return max;
    }
};

#endif

