// Busca el camino mas corto para llevar todos los robots a los refugios.
#ifndef BFS_H
#define BFS_H

#include <queue>
#include <vector>
#include "HashState.h"

int BFS(const Map& mapa ,State s){

    // Guardamos los estados que ya hemos visitado.
    HashState visitados(1009);
    // La cola permite recorrer los estados por niveles.
    std::queue<State> cola;

    // Empezamos por el estado inicial.
    cola.push(s);
    visitados.insert(s,0);

    while(!cola.empty()){

        State actual = cola.front();
        cola.pop();

        // Consultamos cuantos movimientos llevamos.
        int profundidad = visitados.search(actual);

        // Si todos los robots estan en refugios, devolvemos la profundidad.
        if(actual.esObjetivo(mapa)){
            return profundidad;
        }
        
        // Generamos los posibles movimientos desde este estado.
        std::vector<State> sucesos = actual.generarSucesores(mapa);

        for(int i=0 ; i<sucesos.size() ;i++){

             // Evitamos procesar estados que ya hemos visitado.
             if (!visitados.contains(sucesos[i])) {

                visitados.insert(sucesos[i], profundidad + 1);
                cola.push(sucesos[i]);

             }
        }
    }
    // No se ha encontrado ninguna solucion.
    return -1;
}
#endif