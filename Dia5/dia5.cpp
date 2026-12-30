
#include <iostream>
#include <string>
#include <sstream>
#include "ListArray.h"

using namespace std;

// Aplica un boton a un numero y devuelve el resultado.
long long operar(long long numero, const string& boton) {
    // Elimina el ultimo digito del numero.
    if (boton == "bksp") {
        return numero / 10;
    }
    // Convierte el numero a octal y devuelve su valor numerico.
    if (boton == "oct") {
        stringstream ss;
        ss << oct << numero;
        return stoll(ss.str());
    }
    // Multiplica el numero por el valor indicado en el boton.
    if (boton[0] == '*') {
        return numero * stoll(boton.substr(1));
    }
    // Divide el numero por el valor indicado en el boton.
    if (boton[0] == '/') {
        return numero / stoll(boton.substr(1));
    }
    // Sustituye todos los digitos indicados por el nuevo digito.
    // Ejemplo: 1->9 transforma los 1 en 9.
    if (boton.find("->") != string::npos) {
        string texto = to_string(numero);
        for (int i = 0; i < texto.size(); i++) {
            if (texto[i] == boton[0]) {
                texto[i] = boton[3];
            }
        }
        return stoll(texto);
    }
    // Si es un numero normal, lo anade al final.
    // Ejemplo: 12 + boton "9" = 129.
    return stoll(to_string(numero) + boton);
}




// Fusiona dos listas ordenadas en una sola lista ordenada,
// evitando que aparezcan elementos duplicados.
void fusionar(
    ListArray<long long>& a,
    ListArray<long long>& b,
    ListArray<long long>& resultado
) {

    int i = 0, j = 0;

    // Recorremos las dos listas comparando sus elementos.
    while (i < a.size() || j < b.size()) {
        long long valor;
        // Elegimos el menor elemento de las dos listas.
        // Si una lista se termina, utilizamos la otra.
        if (j == b.size() ||
            (i < a.size() && a.get(i) <= b.get(j))) {

            valor = a.get(i);
            i++;
        } else {
            valor = b.get(j);
            j++;
        }
        // Añadimos el elemento solamente si no está
        // ya al final de la lista resultado.
        if (resultado.empty() ||
            resultado.get(resultado.size() - 1) != valor) {
            resultado.append(valor);
        }
    }
}




// DIVIDE Y VENCERAS
// Genera todos los resultados posibles aplicando un boton
// a cada numero de un intervalo de la lista valores.
//
// Divide la lista en dos mitades, resuelve cada mitad
// recursivamente y finalmente fusiona sus resultados.
void generar(
    ListArray<long long>& valores,
    ListArray<string>& botones,
    int inicio,
    int fin,
    bool parte2,
    ListArray<long long>& resultado
) {
    // Caso base 1: intervalo vacio, no hay nada que procesar.
    if (inicio >= fin) {
        return;
    }
    // Caso base 2: queda un solo numero.
    // Aplicamos todos los botones a ese numero.
    if (fin - inicio == 1) {
        ListArray<long long> temporal;
        for (int i = 0; i < botones.size(); i++) {
            long long aux = operar(valores[inicio], botones[i]);
            // En la parte 2 solo aceptamos resultados <= 9999.
            // Evitamos tambien guardar resultados repetidos.
            if (!parte2 || aux <= 9999) {
                if (temporal.search(aux) == -1) {
                    temporal.append(aux);
                }
            }
        }
        // Ordenamos los resultados buscando repetidamente
        // el menor elemento de la lista temporal.
        while (!temporal.empty()) {
            int minimo = 0;
            for (int i = 1; i < temporal.size(); i++) {
                if (temporal[i] < temporal[minimo]) {
                    minimo = i;
                }
            }
            resultado.append(temporal.remove(minimo));
        }
        return;
    }
    // Dividimos el intervalo en dos mitades.
    int medio = inicio + (fin - inicio) / 2;
    ListArray<long long> izquierda;
    ListArray<long long> derecha;
    // Resolvemos recursivamente cada mitad.
    generar(valores, botones, inicio, medio, parte2, izquierda);
    generar(valores, botones, medio, fin, parte2, derecha);
    // Fusionamos las dos mitades ordenadas y sin duplicados.
    fusionar(izquierda, derecha, resultado);
}





// Resuelve el problema completo.
// Parte de una lista inicial que contiene el numero 0
// y genera nuevos numeros aplicando los botones.
//
// Repite el proceso hasta alcanzar el limite de pulsaciones
// o hasta que ya no aparezcan numeros nuevos.
long long resolver(
    ListArray<string>& botones,
    bool parte2
) {
    // Lista de numeros posibles. Inicialmente solo tenemos el 0.
    ListArray<long long> dp;
    dp.append(0);
    int pulsaciones = 0;
    // Parte 1: maximo 3 pulsaciones.
    // Parte 2: seguimos hasta que no aparezcan numeros nuevos.
    while (parte2 || pulsaciones < 3) {
        ListArray<long long> nuevos;
        ListArray<long long> siguiente;
        // Generamos los numeros que podemos obtener
        // aplicando un boton adicional a cada numero existente.
        generar(dp, botones, 0, dp.size(), parte2, nuevos);
        // Conservamos los numeros anteriores y anadimos
        // los nuevos, eliminando posibles duplicados.
        fusionar(dp, nuevos, siguiente);
        // Si el tamano no cambia, no hemos encontrado
        // ningun numero nuevo y podemos terminar.
        if (siguiente.size() == dp.size()) {
            break;
        }
        // Vaciamos la lista anterior.
        while (!dp.empty()) {
            dp.remove(dp.size() - 1);
        }
        // Actualizamos dp con todos los numeros encontrados.
        for (int i = 0; i < siguiente.size(); i++) {
            dp.append(siguiente[i]);
        }
        pulsaciones++;
    }
    // Sumamos todos los numeros diferentes que hemos encontrado.
    long long suma = 0;
    for (int i = 0; i < dp.size(); i++) {
        suma += dp[i];
    }
    return suma;
}


int main() {
    // Definimos los botones disponibles.
    ListArray<string> botones;
    botones.append("9");
    botones.append("*9");
    botones.append("/2");
    botones.append("1->9");
    botones.append("oct");
    botones.append("bksp");
    // Ejecutamos la primera parte (maximo 3 pulsaciones).
    cout << "Parte 1: " << resolver(botones, false) << endl;
    // Ejecutamos la segunda parte (hasta alcanzar estabilidad).
    cout << "Parte 2: " << resolver(botones, true) << endl;
    return 0;
}
