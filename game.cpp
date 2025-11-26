#include <iostream>
using namespace std;
#include "game.h"


void Game::calculerCell(int x, int y){
    int cpt;
    for (int i=-1 ; i<2 ; i++){
        for (int j=-1 ; j<2 ; j++){
            if (Grid::getCellGrid(x+i, y+j) == 1){
                cpt++;
            }
        }
    }
    if (cpt == 3 || (cpt == 2 && Grid::getCellGrid(x, y)->getState() == 0)){
        Grid::setCellGrid(x, y,1);

    }
    else {
        Grid::setCellGrid(x, y,0);
    }
}

