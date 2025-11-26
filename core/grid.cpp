#include "grid.h"
#include <iostream>
using namespace std;


Grid::Grid(string filePath){
    // tu mets l'intérieur de ton parseur 
}


Cell*** Grid::getGrid(){
    return grid;
}

Cell* Grid::getCellGrid(int x, int y){
    return grid[x][y];
}

void Grid::setGrid(Cell*** G){
    grid = G;
}

void Grid::setCellGrid(int x, int y,int newState){
    grid[x][y]->setState(newState);
}