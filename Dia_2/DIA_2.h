#pragma once

#include<iostream>
#include<string>

enum class Color {
    R = 0,
    O = 1,
    Y = 2,
    G = 3,
    B = 4,
    V = 5
};

Color charToEnum(char c);
int distancia(std::string prog);
