#include "cell.h"
#include "grid.h"
#include "game.h"
#include "../console/console.h"
#include "../gui/gui.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <limits>
using namespace std;

int main(){
    cout << "Bienvenue dans le jeu de la vie !" << endl;
    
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
    
    Game game;
    
    if (modeChoice == 1) {
        // Mode Console
        Console console;
        Grid grid(game.getFilepath());
        Grid gridNext(grid);
        
        for (int i = 0; i < game.getIterations(); i++) {
            cout << "\n=== Iteration " << i << " ===" << endl;
            console.ShowandSave(grid, "output/grid_");
            
            grid.calculerGrid(&gridNext);
            grid = gridNext;
            
            // Pause pour voir l'affichage
            cout << "Appuyez sur Entree pour continuer..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        
        cout << "Simulation terminee !" << endl;
    }
    else {
        // Mode Graphique
        Grid grid(game.getFilepath());
        sf::RenderWindow window(sf::VideoMode(grid.getWidth() * 10, grid.getHeight() * 10), "Jeu de la Vie");
        
        GUI gui(10, grid.getWidth(), grid.getHeight(), window, game);
        gui.initializeGrid(grid);
        
        sf::Clock clock;
        
        while (window.isOpen()) {
            gui.handleEvents();
            
            if (!gui.isPaused() && clock.getElapsedTime().asSeconds() >= gui.getDelayBetweenSteps()) {
                Grid gridNext(grid);
                grid.calculerGrid(&gridNext);
                grid = gridNext;
                
                gui.initializeGrid(grid);
                clock.restart();
            }
            
            gui.renderGrid(window);
        }
    }
    
    return 0;
}