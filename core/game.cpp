#include "game.h"
#include <iostream>
using namespace std;

int Game::getIterations(){
    return iterations;
}

string Game::getFilepath(){
    return filepath;
}

Cell*** Game::getLastGrid(){
    return lastGrid;
}

void Game::run(){
    Grid grid1(filepath);
    Grid grid2(grid1);

    for (int i = 0; i < iterations; i++){
        lastGrid = grid1.getGrid();

        grid1.calculerGrid(grid2);
        grid1 = grid2;

        if (grid1.getGrid() == lastGrid){
            if (i<iterations-1){
                cout << "La grille est stable apres " << i << " iterations." << endl;
            }
            cout << "Fin de la simulation." << endl;
            break;
        }
    }
}

