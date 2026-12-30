#include <iostream>
#include <vector>
#include <string>

#include "BFS.h"

void probarRegion(const std::string& nombre,
                  const std::vector<std::string>& filas,
                  int esperado) {

    std::vector<Position> robots;
    std::vector<Position> refugios;

    for (int i = 0; i < static_cast<int>(filas.size()); i++) {
        for (int j = 0; j < static_cast<int>(filas[i].size()); j++) {
            if (filas[i][j] == '@') {
                robots.push_back(Position(i, j));
            }
            else if (filas[i][j] == 'S') {
                refugios.push_back(Position(i, j));
            }
        }
    }

    Map mapa(filas, robots, refugios);
    State inicial(robots);

    int resultado = BFS(mapa, inicial);

    std::cout << nombre << '\n';
    std::cout << "Robots: " << robots.size()
              << " | Refugios: " << refugios.size() << '\n';
    std::cout << "Esperado: " << esperado
              << " | Obtenido: " << resultado << '\n';

    if (resultado == esperado) {
        std::cout << "TEST CORRECTO\n\n";
    }
    else {
        std::cout << "TEST FALLIDO\n\n";
    }
}

int main() {

    // Ejemplo oficial: region 1 (broadcast mode).
    probarRegion(
        "Region 1",
        {
            "###################",
            "#@#...#@....#@....#",
            "#.#.#.#.###.#.#####",
            "#...#.#.#.#.#.#...#",
            "#.#####.#.#.#.#.#.#",
            "#....S#...#S#...#S#",
            "###################"
        },
        21
    );

    // Ejemplo oficial: region 2 (broadcast mode).
    probarRegion(
        "Region 2",
        {
            "#########################",
            "#@..#.#@....#@..#.#@....#",
            "#.###.#.#####.#.#.#####.#",
            "#.....#.#...#.#.#.#.#...#",
            "#####.#.#.###.###.#.#.###",
            "#....S#....S#....S#....S#",
            "#########################"
        },
        16
    );

    // Ejemplo oficial: region 3 (broadcast mode).
    probarRegion(
        "Region 3",
        {
            "#########################",
            "#@..#...#@....#.#@......#",
            "#.#.#.#.#.#####.#.#.#####",
            "#.#...#.#.#.....#.#.....#",
            "#.#######.#.###.#.#####.#",
            "#...#...#.#...#.#.#...#.#",
            "#.#.#.###.###.#.#.###.#.#",
            "#.#....S#.....#S#...#..S#",
            "#########################"
        },
        34
    );

    return 0;
}
