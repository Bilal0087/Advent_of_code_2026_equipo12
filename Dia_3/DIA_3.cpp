
#include <iostream>
#include <vector>
#include <string>

int contarCuadrados(vector<string> grid) {
    int filas = grid.size();
    int columnas = grid[0].size();

    int total = 0;

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {

            if (grid[i][j] != '#')
                continue;

            for (int L = 1; i + L < filas && j + L < columnas;L++) {

                if (grid[i][j + L] == '#' &&
                    grid[i + L][j] == '#' &&
                    grid[i + L][j + L] == '#') {

                    total++;
                }
            }
        }
    }

    return total;
}
