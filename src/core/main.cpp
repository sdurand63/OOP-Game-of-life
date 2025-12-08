//Entry point for Conway's Game of Life application
//Supports Console and Graphical (SFML) display modes
#include "cells/cell.h"
#include "cells/NormalCell.h"
#include "cells/obstacle.h"
#include "grid.h"
#include "../console/console.h"
#include "../gui/gui.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <limits>
using namespace std;


//Main entry point for the Game of Life
int main(){
    cout << "Welcome to the Game of Life!" << endl;
    
    // Get input file path from user
    string filepath;
    bool validFile = false;
    while (!validFile){
        cout << "Enter the path to the initial grid file: ";
        cin >> filepath;
        
        ifstream file(filepath);
        if (!file){
            cout << "Error: the filepath " << filepath << " is invalid." << endl;
        } else {
            validFile = true;
        }
    }
    
    // Display mode selection
    cout << "Choose the display mode:" << endl;
    cout << "1. Console Mode" << endl;
    cout << "2. Graphical Mode (SFML)" << endl;
    cout << "Your choice: ";
    int modeChoice;
    cin >> modeChoice;
    
    while (modeChoice != 1 && modeChoice != 2) {
        cout << "Invalid choice. Please enter 1 or 2: ";
        cin >> modeChoice;
    }
    
    
    if (modeChoice == 1) {
        // Console Mode
        int iterations;
        cout << "Enter the number of iterations: ";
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
            
            cout << "Press Enter to continue..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        
        cout << "Simulation complete!" << endl;
        delete grid;
        delete gridNext;

    }
    else {
        // Graphical Mode
        Grid* grid = new Grid(filepath);
        Grid* gridNext = new Grid(*grid);
        
        sf::RenderWindow window(sf::VideoMode(grid->getWidth() * 10, grid->getHeight() * 10), "Game of Life");
        
        GUI gui(10, grid->getWidth(), grid->getHeight(), window);
        gui.initializeGrid(*grid);
        
        sf::Clock clock;

        cout << "\n=== Controls ===" << endl;
        cout << "Space: Pause/Resume" << endl;
        cout << "Up Arrow: Speed up" << endl;
        cout << "Down Arrow: Slow down" << endl;
        cout << "Right Arrow: Manual step (when paused)" << endl;
        cout << "Escape: Quit" << endl;
        
        while (window.isOpen()) {
            gui.handleEvents();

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