#include<string>
#include<iostream>
#include"DIA_2.h"

Color charToEnum(char c){
    switch (c) {
        case 'r': return Color::R;
        case 'o': return Color::O;
        case 'y': return Color::Y;
        case 'g': return Color::G;
        case 'b': return Color::B;
        case 'v': return Color::V;
    }
    throw std::invalid_argument("Invalid Color");
}

int distancia(std::string prog){

    Color Pos = Color::R;
    Color Dest ;
    int total=0 ,aux;

    for(char letter : prog){
        Dest = static_cast<Color>(charToEnum(letter));
        aux= static_cast<int>(Dest) - static_cast<int>(Pos);
        if(aux>0){
            total += aux;
        }
        else if(aux<0){
            total += (6+aux);
        }
        else{
            total+=6;
        }

        Pos=Dest;

    }
    return total;
}
