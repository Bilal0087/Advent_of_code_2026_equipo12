// Busca el camino mas corto hasta un estado objetivo.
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

    // Empezamos por el estado inicial, que tiene profundidad 0.
    cola.push(s);
    visitados.insert(s,0);

    while(!cola.empty()){

        State actual = cola.front();
        cola.pop();

        // Consultamos cuantos movimientos llevamos hasta este estado.
        int profundidad = visitados.search(actual);

        // Si todos los robots estan en refugios, ya tenemos la solucion minima.
        if(actual.esObjetivo(mapa)){
            return profundidad;
        }
        
        // Obtenemos los posibles estados siguientes.
        std::vector<State> sucesos = actual.generarSucesores(mapa);

        for(int i=0 ; i<sucesos.size() ;i++){

             // Solo añadimos estados que todavia no se han visitado.
             if (!visitados.contains(sucesos[i])) {

                visitados.insert(sucesos[i], profundidad + 1);
                cola.push(sucesos[i]);

             }
        }
    }
    // Si se acaba la cola, no existe solucion.
    return -1;
}
#endif