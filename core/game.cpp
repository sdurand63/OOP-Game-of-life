#include <iostream>
using namespace std;
#include "game.h"
#include "grid.h"


void Game::calculerCell(Grid grid2, int x, int y){
    int cpt;
    for (int i=-1 ; i<2 ; i++){
        for (int j=-1 ; j<2 ; j++){
            if (grid2.getCellGrid(x+i, y+j)->getState() == 1){
                cpt++;
            }
        }
    }
    if (cpt == 3 || (cpt == 2 && grid2.getCellGrid(x, y)->getState() == 0)){
        grid2.setCellGrid(x, y,1);

    }
    else {
        grid2.setCellGrid(x, y,0);
    }
}

