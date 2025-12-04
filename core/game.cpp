#include "game.h"
#include <iostream>
using namespace std;

Game::Game(){
    bool validFile = false;
    while (!validFile){
        cout << "Rentrer le chemin du fichier de la grille initiale : ";
        cin >> filepath;
        
        std::ifstream file(filepath);
        if (!file){
            cout << "Erreur : le filepath " << filepath << " est invalide." << endl;
        } else {
            validFile = true;
        }
    }

    cout << "Rentrer le nombre d'iterations a effectuer : ";
    cin >> iterations;

    lastHeight = 0;
    lastWidth = 0;
    lastGrid = nullptr;
}

Game::~Game(){
    for (int l = 0; l < lastHeight; ++l) {
        for (int c = 0; c < lastWidth; ++c) {
            delete lastGrid[l][c];
        }
        delete[] lastGrid[l];
    }
    delete[] lastGrid;
}

int Game::getIterations(){
    return iterations;
}

string Game::getFilepath(){
    return filepath;
}

Cell*** Game::getLastGrid(){
    return lastGrid;
}

int Game::getLastHeight(){
    return lastHeight;
}

int Game::getLastWidth(){
    return lastWidth;
}

void Game::run(){
    Grid grid1(filepath);
    Grid grid2(grid1);

    for (int i = 0; i < iterations; i++){
        lastGrid = grid1.getGrid();
        lastHeight = grid1.getHeight();
        lastWidth = grid1.getWidth();

        grid1.calculerGrid(&grid2);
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

