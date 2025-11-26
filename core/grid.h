#pragma once
#include "cell.h"
#include <string>
using namespace std;

class Grid{
private:
    int height;
    int width;
    Cell*** grid;

public:
    Grid(int h = 0, int w = 0, Cell*** g = nullptr) : height(h), width(w), grid(g) {}; //On crée une grille sans dimensions et nulle au départ que l'on instancie dans le parser puis on le retourne
    Cell*** getGrid();
    Cell* getCellGrid(int x, int y);
    void setGrid(Cell*** G);
    void setCellGrid(int x, int y, int newState);
    
};

