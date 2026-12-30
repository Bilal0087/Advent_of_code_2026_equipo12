
#ifndef POSITION_H
#define POSITION_H

// Representa una casilla mediante fila y columna.
struct Position {
    int row;
    int col;

    // Inicializa las coordenadas.
    Position(int r, int c) : row(r), col(c) {}

    // Compara dos posiciones.
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
};

#endif

