//GUI class for SFML-based graphical display
#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "../core/grid.h"


//Handles graphical rendering and user interaction for the Game of Life
class GUI {
private:
    int cellSize;                               // Cell size in pixels
    int gridWidth;                              // Number of columns
    int gridHeight;                             // Number of rows
    std::vector<std::vector<int>> gridDisplay;  // Display state array
    sf::RenderWindow& window;                   // SFML window reference
    bool paused;                                // Pause state
    float delayBetweenSteps;                    // Delay between generations
    bool shouldStep = false;                    // Manual step flag
    
public:
    //Constructs the GUI with specified parameters
    GUI(int cellSize, int gridWidth, int gridHeight, sf::RenderWindow& window) 
        : cellSize(cellSize), gridWidth(gridWidth), gridHeight(gridHeight), 
          window(window), paused(false), delayBetweenSteps(1.0f) {}

    //Initializes the display grid from the game grid
    void initializeGrid(Grid &Grid);

    //Renders the current grid state to the window
    void renderGrid(sf::RenderWindow &window);

    //Processes keyboard and window events
    void handleEvents();

    //Toggles the pause state
    void togglePause();

    //Sets the delay between generation updates (min 0.1s)
    void setSpeed(float delay);

    //Returns true if paused
    bool isPaused() const;

    //Gets the current delay between steps
    float getDelayBetweenSteps() const;

    //Returns true if manual step was requested
    bool stepRequested() const;

    //Clears the step request flag
    void clearFlags();

    std::vector<std::vector<int>> getGridDisplay();

};
