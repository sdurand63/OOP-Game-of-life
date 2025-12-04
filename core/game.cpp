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
void Game::AddSpeed(int s){
    speed += s;
}

void Game::setPause(bool p){
    pause = p;
}

int Game::getSpeed(){
    return speed;
}

void Game::reset(){
    // Recharger la grille initiale depuis le fichier
    cout << "Reset du jeu..." << endl;
}

void Game::step(){
    // Avancer d'une iteration
    cout << "Avancer d'une iteration..." << endl;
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

            grid1.calculerGrid(&grid2);
            grid1 = grid2;
            if (grid1.getGrid() == lastGrid){
                cout << "La grille est stable apres " << i << " iterations." << endl;
                break;
            }
        }
    }
}