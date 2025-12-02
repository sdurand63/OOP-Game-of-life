#pragma once
#include <iostream>
#include "grid.h"
using namespace std;

class Game{
private:
    string filepath;
    int iterations;
    Cell*** lastGrid;
public:
    Game(){
        cout << "Rentrer le chemin du fichier de la grille initiale : ";
        cin >> filepath;

        cout << "Rentrer le nombre d'iterations a effectuer : ";
        cin >> iterations;
    }

    int getIterations();
    string getFilepath();
    Cell*** getLastGrid();

    void run();    

};



