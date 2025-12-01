#pragma once
#include <iostream>
#include <vector>
#include "grid.h"
using namespace std;

class Game{
private:
    string filepath;
    int iterations;
public:
    Game(){
        cout << "Rentrer le chemin du fichier de la grille initiale : ";
        cin >> filepath;

        cout << "Rentrer le nombre d'iterations a effectuer : ";
        cin >> iterations;
    }

    int getIterations();
    string getFilepath();

    void run();    

};



