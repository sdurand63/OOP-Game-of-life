#include "game.h"
#include <iostream>
using namespace std;

int Game::getIterations(){
    return iterations;
}

string Game::getFilepath(){
    return filepath;
}

void Game::run(){
    Grid grid1(filepath);
    Grid grid2 = grid1;

    for (int i = 0; i < iterations; i++){
        grid1.calculerGrid(grid2);
        grid1 = grid2;
    }
}

