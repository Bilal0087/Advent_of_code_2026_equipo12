#include <iostream>
#include <vector>
#include <string>
#include "BFS.h"

int probarRegion(const std::string& nombre,
                 const std::vector<std::string>& filas,
                 int esperado) {

    std::vector<Position> robots;
    std::vector<Position> refugios;

    for (int i = 0; i < filas.size(); i++) {
        for (int j = 0; j < filas[i].size(); j++) {

            if (filas[i][j] == '@')
                robots.push_back(Position(i, j));

            else if (filas[i][j] == 'S')
                refugios.push_back(Position(i, j));
        }
    }

    Map mapa(filas, robots, refugios);
    State inicial(robots);

    int resultado = BFS(mapa, inicial);

    std::cout << nombre << '\n';
    std::cout << "Esperado: " << esperado
              << " | Obtenido: " << resultado << '\n';

    if (resultado == esperado)
        std::cout << "TEST CORRECTO\n\n";
    else
        std::cout << "TEST FALLIDO\n\n";

    return resultado;
}

int main() {

    int r1 = probarRegion("Region 1", {
        "###################",
        "#@#...#@....#@....#",
        "#.#.#.#.###.#.#####",
        "#...#.#.#.#.#.#...#",
        "#.#####.#.#.#.#.#.#",
        "#....S#...#S#...#S#",
        "###################"
    }, 28);

    int r2 = probarRegion("Region 2", {
        "#########################",
        "#@..#.#@....#@..#.#@....#",
        "#.###.#.#####.#.#.#####.#",
        "#.....#.#...#.#.#.#.#...#",
        "#####.#.#.###.###.#.#.###",
        "#....S#....S#....S#....S#",
        "#########################"
    }, 36);

    int r3 = probarRegion("Region 3", {
        "#########################",
        "#@..#...#@....#.#@......#",
        "#.#.#.#.#.#####.#.#.#####",
        "#.#...#.#.#.....#.#.....#",
        "#.#######.#.###.#.#####.#",
        "#...#...#.#...#.#.#...#.#",
        "#.#.#.###.###.#.#.###.#.#",
        "#.#....S#.....#S#...#..S#",
        "#########################"
    }, 48);

    int producto = r1 * r2 * r3;

    std::cout << "PRODUCTO OBTENIDO: " << producto << '\n';
    std::cout << "PRODUCTO ESPERADO: 48384\n";

    if (producto == 48384)
        std::cout << "TODOS LOS TESTS CORRECTOS\n";
    else
        std::cout << "ERROR EN LOS TESTS\n";

    return 0;
}
