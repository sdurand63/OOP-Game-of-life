#pragma once
#include <iostream>
#include <fstream>
#include "grid.h"
using namespace std;

class Game{
private:
    string filepath;
    int iterations;
    Cell*** lastGrid;
public:
    Game(){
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
    }

    int getIterations();
    string getFilepath();
    Cell*** getLastGrid();

    void run();    

};



