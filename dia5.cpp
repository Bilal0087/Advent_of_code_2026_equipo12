
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <sstream>

using namespace std;


long long operar(long long numero, string boton) {

    if (boton == "bksp") {
        return numero / 10;
    }

    if (boton == "oct") {
        stringstream ss;
        ss << oct << numero;
        return stoll(ss.str());
    }

    if (boton[0] == '*') {
        long long factor = stoll(boton.substr(1));
        return numero * factor;
    }

    if (boton[0] == '/') {
        long long divisor = stoll(boton.substr(1));
        return numero / divisor;
    }

    if (boton.find("->") != string::npos) {

        string texto = to_string(numero);

        for (int i = 0; i < texto.size(); i++) {

            if (texto[i] == boton[0]) {
                texto[i] = boton[3];
            }
        }

        return stoll(texto);
    }

    string resultado = to_string(numero) + boton;

    return stoll(resultado);
}


long long BFS(vector<string>& botones) {

    unordered_map<long long, int> tabla;
    queue<long long> cola;

    long long suma = 0;

    tabla[0] = 0;
    cola.push(0);

    while (cola.empty() == false) {

        long long actual = cola.front();
        cola.pop();

        int pulsaciones = tabla[actual];

        if (pulsaciones < 3) {

            for (int i = 0; i < botones.size(); i++) {

                long long nuevo;

                nuevo = operar(actual, botones[i]);

                if (tabla.count(nuevo) == 0) {

                    tabla[nuevo] = pulsaciones + 1;

                    cola.push(nuevo);

                    suma = suma + nuevo;
                }
            }
        }
    }

    return suma;
}


int main() {

    vector<string> botones = {
        "9",
        "*9",
        "/2",
        "1->9",
        "oct",
        "bksp"
    };

    long long resultado = BFS(botones);

    cout << resultado << endl;

    return 0;
}

