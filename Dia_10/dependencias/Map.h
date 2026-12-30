#ifndef MAP_H
#define MAP_H

#include<vector>
#include<string>
#include<stdexcept>
#include"Position.h"


// Guarda el mapa y las posiciones de robots y refugios.
class Map{

    private:
        std::vector<std::string> tabla;
        std::vector<Position> iniciales;
        std::vector<Position> refugios;

    public:

        Map(std::vector<std::string> tabla, std::vector<Position> iniciales, std::vector<Position> refugios) : tabla(tabla),iniciales(iniciales),refugios(refugios){}

        // Comprueba que la posicion este dentro del mapa.
        bool enMapa(Position p)const{
            if(p.row>=0 && p.col>=0 && tabla.size()>0 && tabla[0].size()>0 && p.row < tabla.size() && p.col< tabla[0].size()){
                return true;
            }
            else{
                return false;
            }
        }

        // Devuelve el caracter de una casilla.
        char casilla(Position p)const{
            if(enMapa(p)){
                return tabla[p.row][p.col];
            }
            throw std::invalid_argument("Coordenadas negativas");
        }
        // Comprueba que la casilla este dentro del mapa y no sea pared.
        bool posValida(Position p) const{
             return enMapa(p) && casilla(p) != '#';
            }

       // Devuelve las posiciones de los refugios.
       const std::vector<Position>& getRefugios() const {
              return refugios;
        }

    };
#endif
