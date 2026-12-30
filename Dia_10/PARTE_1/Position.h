
#ifndef POSITION_H
#define POSITION_H

// Representa una posicion del mapa mediante fila y columna.
struct Position {
    int row;
    int col;

    // Guarda las coordenadas recibidas.
    Position(int r, int c) : row(r), col(c) {}

    // Compara las coordenadas de dos posiciones.
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
};

#endif

