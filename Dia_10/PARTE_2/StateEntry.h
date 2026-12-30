
#ifndef STATEENTRY_H
#define STATEENTRY_H

#include "State.h"

// Guarda un estado y el valor asociado a el (su profundidad).
class StateEntry {

public:
    State key;
    int value;

    // Constructor por defecto necesario para la lista.
    StateEntry() : key(std::vector<Position>{}), value(0) {}
    StateEntry(State key, int value)
        : key(key), value(value) {}

    // Para buscar, comparamos solamente los estados.
    friend bool operator==(const StateEntry& a, const StateEntry& b) {
        return a.key == b.key;
    }
};

#endif

