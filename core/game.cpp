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

    if (pause){
        cout << "Appuyez sur espace pour continuer..." << endl;
    }
    else{
        for (int i = 0; i < iterations; i++){
            lastGrid = grid1.getGrid();

            grid1.calculerGrid(&grid2);
            grid1 = grid2;
            if (grid1.getGrid() == lastGrid){
                cout << "La grille est stable apres " << i << " iterations." << endl;
                break;
            }
        }
    }
}