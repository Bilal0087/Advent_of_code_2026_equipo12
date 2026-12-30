#ifndef STATE_H
#define STATE_H

#include<vector>
#include"Position.h"
#include"Map.h"
// Representa la posicion de todos los robots en un momento.
class State {
    private:
        // Posicion de cada robot.
        std::vector<Position> robots;
    public:
        // Crea un estado a partir de las posiciones iniciales.
        State(std::vector<Position> r) : robots(r){}
        const std::vector<Position>& getRobots()const{
            return robots;
        }
        // Dos estados son iguales si coinciden todas las posiciones.
        bool operator==(const State& other) const{
            if(other.robots.size() != robots.size()){
                return false;
            }
         bool resultado = true;
            for(int i=0 ; i<robots.size() ; i++){
                resultado &= (robots[i] == other.robots[i]);
            }
            return resultado;
        }
        // Comprueba si algun robot ocupa esa casilla.
        bool ocupado(Position p)const{
            bool res = false;
            for(Position r : robots){
                res |= (r==p);
            }
            return res;
        }
        // Comprueba que no haya dos robots en la misma casilla.
        bool estadoValido(const State& s) const{
             for(int i = 0; i < s.robots.size(); i++){
                for(int j = i + 1; j < s.robots.size(); j++){
                     if(s.robots[i] == s.robots[j]){
                         return false;
                  }
                }
           }
            return true;
        }
       // Intenta mover todos los robots una casilla hacia arriba.
       State UP(const Map& mapa)const{
            State nuevo=*this;
            for(int i=0 ; i<nuevo.robots.size() ;i++){
                nuevo.robots[i].row--;
                if(!mapa.posValida(nuevo.robots[i])){
                    nuevo.robots[i].row++;
                }
            }
            return estadoValido(nuevo)?nuevo:*this;
        }
        State DOWN(const Map& mapa)const{
            State nuevo=*this;
            for(int i=0 ; i<nuevo.robots.size() ;i++){
                nuevo.robots[i].row++;
                if(!mapa.posValida(nuevo.robots[i])){
                    nuevo.robots[i].row--;
                }
            }
            return estadoValido(nuevo)?nuevo:*this;
        }
        State RIGHT(const Map& mapa)const{
            State nuevo=*this;
            for(int i=0 ; i<nuevo.robots.size() ;i++){
                nuevo.robots[i].col++;
                if(!mapa.posValida(nuevo.robots[i])){
                    nuevo.robots[i].col--;
                }
            }
            return estadoValido(nuevo)?nuevo:*this;
        }
        State LEFT(const Map& mapa)const{
            State nuevo=*this;
            for(int i=0 ; i<nuevo.robots.size() ;i++){
                nuevo.robots[i].col--;
                if(!mapa.posValida(nuevo.robots[i])){
                    nuevo.robots[i].col++;
                }
            }
            return estadoValido(nuevo)?nuevo:*this;
        }
        std::vector<State> generarSucesores(const Map& mapa) const{
            std::vector<State> resultado ; 
            for(int i=0 ; i<4 ;i++){
                switch(i){
                    case 0:
                        resultado.push_back(UP(mapa));
                        break;
                    case 1:
                        resultado.push_back(DOWN(mapa));
                        break;
                    case 2:
                        resultado.push_back(RIGHT(mapa));
                        break;
                    case 3:
                        resultado.push_back(LEFT(mapa));
                        break;
                }
            }
            return resultado;
        }
        bool esObjetivo(const Map& mapa) const {
            for (Position r : robots) {
              bool encontrado = false;

             for (Position refugio : mapa.getRefugios()) {
                  if (r == refugio) {
                      encontrado = true;
                     break;
                }
              }

                if (!encontrado) return false;
          }

         return true;
        }
};

#endif
