/**
 * @file main.cpp
 * @brief Entry point for Conway's Game of Life application
 * 
 * This program implements Conway's Game of Life with two display modes:
 * - Console mode: Text-based display with file output
 * - Graphical mode: SFML-based visual display
 */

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

/**
 * @brief Main entry point for the Game of Life application
 * 
 * Handles user input for:
 * 1. Initial grid configuration file selection
 * 2. Display mode selection (Console or GUI)
 * 3. Running the simulation loop
 * 
 * @return 0 on successful execution
 */
int main(){
    cout << "Welcome to the Game of Life!" << endl;
    
    // Get the input file path from user
    string filepath;
    bool validFile = false;
    while (!validFile){
        cout << "Enter the path to the initial grid file: ";
        cin >> filepath;
        
        // Validate that the file exists and can be opened
        ifstream file(filepath);
        if (!file){
            cout << "Error: the filepath " << filepath << " is invalid." << endl;
        } else {
            validFile = true;
        }
    }
    
    // Display mode selection menu
    cout << "Choose the display mode:" << endl;
    cout << "1. Console Mode" << endl;
    cout << "2. Graphical Mode (SFML)" << endl;
    cout << "Your choice: ";
    int modeChoice;
    cin >> modeChoice;
    
    // Validate mode selection
    while (modeChoice != 1 && modeChoice != 2) {
        cout << "Invalid choice. Please enter 1 or 2: ";
        cin >> modeChoice;
    }
    
    
    if (modeChoice == 1) {
        // Console Mode - Text-based simulation
        int iterations;
        cout << "Enter the number of iterations: ";
        cin >> iterations;
        Console console;
        Grid* grid = new Grid(filepath);
        Grid* gridNext = new Grid(*grid);
        
        // Run simulation for specified number of iterations
        for (int i = 0; i < iterations; i++) {
            cout << "\n=== Iteration " << i << " ===" << endl;
            // Display current state and save to file
            console.ShowandSave(*grid, "output/grid_");
            
            // Calculate next generation
            grid->calculerGrid(gridNext);
            grid = gridNext;
            
            // Wait for user input before continuing
            cout << "Press Enter to continue..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        
        cout << "Simulation complete!" << endl;
        delete grid;
        delete gridNext;
    }
    else {
        // Graphical Mode - SFML window display
        Grid* grid = new Grid(filepath);
        Grid* gridNext = new Grid(*grid);
        
        // Create SFML window with size based on grid dimensions
        sf::RenderWindow window(sf::VideoMode(grid->getWidth() * 10, grid->getHeight() * 10), "Game of Life");
        
        // Initialize GUI with cell size and grid dimensions
        GUI gui(10, grid->getWidth(), grid->getHeight(), window);
        gui.initializeGrid(*grid);
        
        // Clock for timing generation updates
        sf::Clock clock;

        // Display control instructions
        cout << "\n=== Controls ===" << endl;
        cout << "Space: Pause/Resume" << endl;
        cout << "Up Arrow: Speed up" << endl;
        cout << "Down Arrow: Slow down" << endl;
        cout << "Right Arrow: Manual step (when paused)" << endl;
        cout << "Escape: Quit" << endl;
        
        // Main game loop
        while (window.isOpen()) {
            // Process user input events
            gui.handleEvents();

            // Handle manual step request (when paused)
            if (gui.stepRequested()) {
                grid->calculerGrid(gridNext);
                grid = gridNext;
            
            gui.initializeGrid(*grid);
            gui.clearFlags();
            }
            
            // Automatic generation update based on delay timer
            if (!gui.isPaused() && clock.getElapsedTime().asSeconds() >= gui.getDelayBetweenSteps()) {
                grid->calculerGrid(gridNext);
                grid = gridNext;
                
                gui.initializeGrid(*grid);
                clock.restart();
            }
            
            // Render the current grid state
            gui.renderGrid(window);
        }
        delete grid;
        delete gridNext;
    }
    
    return 0;
}