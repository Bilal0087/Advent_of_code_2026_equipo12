#ifndef STATE_H
#define STATE_H

#include<vector>
#include"Position.h"
#include"Map.h"
// Representa la posicion de todos los robots.
class State {
    private:
        // Posiciones actuales de los robots.
        std::vector<Position> robots;
    public:
        // Crea un estado con las posiciones recibidas.
        State(std::vector<Position> r) : robots(r){}
        const std::vector<Position>& getRobots()const{
            return robots;
        }
        // Compara las posiciones de todos los robots.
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
        // Comprueba si algun robot ocupa una casilla.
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

        State UP(const Map& mapa, int fijada) const {
            State nuevo = *this;

            for (int i = 0; i < nuevo.robots.size(); i++) {
                if (i == fijada) {
                    nuevo.robots[i].row--;

                    if (!mapa.posValida(nuevo.robots[i])) {
                        nuevo.robots[i].row++;
                    }
                }
            }

            return estadoValido(nuevo) ? nuevo : *this;
        }

        State DOWN(const Map& mapa, int fijada) const {
            State nuevo = *this;

            for (int i = 0; i < nuevo.robots.size(); i++) {
                if (i == fijada) {
                    nuevo.robots[i].row++;

                    if (!mapa.posValida(nuevo.robots[i])) {
                        nuevo.robots[i].row--;
                    }
                }
            }

            return estadoValido(nuevo) ? nuevo : *this;
        }

        State RIGHT(const Map& mapa, int fijada) const {
            State nuevo = *this;

            for (int i = 0; i < nuevo.robots.size(); i++) {
                if (i == fijada) {
                    nuevo.robots[i].col++;

                    if (!mapa.posValida(nuevo.robots[i])) {
                        nuevo.robots[i].col--;
                    }
                }
            }

            return estadoValido(nuevo) ? nuevo : *this;
        }

        State LEFT(const Map& mapa, int fijada) const {
            State nuevo = *this;

            for (int i = 0; i < nuevo.robots.size(); i++) {
                if (i == fijada) {
                    nuevo.robots[i].col--;

                    if (!mapa.posValida(nuevo.robots[i])) {
                        nuevo.robots[i].col++;
                    }
                }
            }

            return estadoValido(nuevo) ? nuevo : *this;
        }


        std::vector<State> generarSucesores(const Map& mapa) const {
            std::vector<State> resultado;

            for (int i = 0; i < robots.size(); i++) {
                resultado.push_back(UP(mapa, i));
                resultado.push_back(DOWN(mapa, i));
                resultado.push_back(RIGHT(mapa, i));
                resultado.push_back(LEFT(mapa, i));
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
