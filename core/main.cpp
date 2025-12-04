#include "cell.h"
#include "grid.h"
#include "../console/console.h"
#include "../gui/gui.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <limits>
using namespace std;

int main(){
    cout << "Bienvenue dans le jeu de la vie !" << endl;
    
    // Récupération du fichier
    string filepath;
    bool validFile = false;
    while (!validFile){
        cout << "Rentrer le chemin du fichier de la grille initiale : ";
        cin >> filepath;
        
        ifstream file(filepath);
        if (!file){
            cout << "Erreur : le filepath " << filepath << " est invalide." << endl;
        } else {
            validFile = true;
        }
    }
    
    // Choix du mode
    cout << "Choisissez le mode d'affichage :" << endl;
    cout << "1. Mode Console" << endl;
    cout << "2. Mode Graphique (SFML)" << endl;
    cout << "Votre choix : ";
    int modeChoice;
    cin >> modeChoice;
    
    while (modeChoice != 1 && modeChoice != 2) {
        cout << "Choix invalide. Veuillez entrer 1 ou 2 : ";
        cin >> modeChoice;
    }
    
    
    if (modeChoice == 1) {
        // Mode Console
        int iterations;
        cout << "Entrez le nombre d'iterations : ";
        cin >> iterations;
        Console console;
        Grid* grid = new Grid(filepath);
        Grid* gridNext = new Grid(*grid);
        
        for (int i = 0; i < iterations; i++) {
            cout << "\n=== Iteration " << i << " ===" << endl;
            console.ShowandSave(*grid, "output/grid_");
            
            grid->calculerGrid(gridNext);
            Grid* temp = grid;
            grid = gridNext;
            gridNext = temp;
            
            // Pause pour voir l'affichage
            cout << "Appuyez sur Entree pour continuer..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        
        cout << "Simulation terminee !" << endl;
        delete grid;
        delete gridNext;
    }
    else {
        // Mode Graphique
        Grid* grid = new Grid(filepath);
        Grid* gridNext = new Grid(*grid);
        sf::RenderWindow window(sf::VideoMode(grid->getWidth() * 10, grid->getHeight() * 10), "Jeu de la Vie");
        
        GUI gui(10, grid->getWidth(), grid->getHeight(), window);
        gui.initializeGrid(*grid);
        
        sf::Clock clock;

        cout << "\n=== Controles ===" << endl;
        cout << "Espace : Pause/Reprendre" << endl;
        cout << "Fleche Haut : Accelerer" << endl;
        cout << "Fleche Bas : Ralentir" << endl;
        cout << "Fleche droite : Step manuel (quand en pause)" << endl;
        cout << "Echap : Quitter" << endl;
        
        while (window.isOpen()) {
            gui.handleEvents();

            // Gestion du step manuel
            if (gui.stepRequested()) {
                grid->calculerGrid(gridNext);
                Grid* temp = grid;
                grid = gridNext;
                gridNext = temp;
            
            gui.initializeGrid(*grid);
            gui.clearFlags();
            }
            
            if (!gui.isPaused() && clock.getElapsedTime().asSeconds() >= gui.getDelayBetweenSteps()) {
                grid->calculerGrid(gridNext);
                Grid* temp = grid;
                grid = gridNext;
                gridNext = temp;
                
                gui.initializeGrid(*grid);
                clock.restart();
            }
            
            gui.renderGrid(window);
        }
        delete grid;
        delete gridNext;
    }
    
    return 0;
}