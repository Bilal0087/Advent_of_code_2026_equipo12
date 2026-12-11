#include <iostream>
#include <vector>
#include <unordered_map>
#include "DIA_1.h"

int Producto_Comun(std::vector<int> lista ){

   std::unordered_map<int,int> hash;
   int size=lista.size();
   int primero = -1,  segundo = -1 , tercero = -1;
   hash[primero]= -1;
   hash[segundo]= -1;
   hash[tercero]= -1;

   //Lennar una tabla hash con los identifixadores como llaves y las frecuencias como valores 
    for(int i=0; i<size ; i++){
        if(hash.find(lista[i]) == hash.end()){
        hash[lista[i]]=0;
        }
        hash[lista[i]]++;
    }

    //Encontrr los tres mas repetidos
    for (auto it = hash.begin(); it != hash.end(); ++it){

        if(it->second > hash[primero] ){
            tercero=segundo;
            segundo=primero;
            primero=it->first;
            continue;
        }
        if(it->second >hash[segundo]){
            tercero=segundo;
            segundo=it->first;
            continue;
        }
        if(it->second > hash[tercero]){
            tercero=it->first;
        }


    }
    //Devolver -1 si tenemos menos de tres elemntos que se repiten o si el programa no funcionó como queremos 
    return ((primero == -1)||(segundo == -1)||(tercero == -1))?-1:(primero*segundo*tercero);



}
