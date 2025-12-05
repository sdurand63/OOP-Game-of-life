/**
 * @file gui.h
 * @brief Declaration of the GUI class for SFML-based graphical display
 * 
 * Provides a visual interface for the Game of Life using SFML graphics
 * library, including controls for pause, speed adjustment, and manual stepping.
 */

#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "../core/grid.h"


/**
 * @class GUI
 * @brief Handles graphical rendering and user interaction for the Game of Life
 * 
 * Manages the SFML window, renders cells with appropriate colors based on
 * their type and state, and handles keyboard input for simulation control.
 */
class GUI {
private:
    int cellSize;                               // Size of each cell in pixels
    int gridWidth;                              // Number of columns in the grid
    int gridHeight;                             // Number of rows in the grid
    std::vector<std::vector<int>> gridDisplay;  // 2D array storing display states
    sf::RenderWindow& window;                   // Reference to the SFML window
    bool paused;                                // Whether simulation is paused
    float delayBetweenSteps;                    // Delay between generations in seconds
    bool shouldStep = false;                    // Flag for manual step request
    
public:
    /**
     * @brief Constructs the GUI with specified parameters
     * @param cellSize Size of each cell in pixels
     * @param gridWidth Number of columns in the grid
     * @param gridHeight Number of rows in the grid
     * @param window Reference to the SFML RenderWindow
     */
    GUI(int cellSize, int gridWidth, int gridHeight, sf::RenderWindow& window) 
        : cellSize(cellSize), gridWidth(gridWidth), gridHeight(gridHeight), 
          window(window), paused(false), delayBetweenSteps(1.0f) {}

    /**
     * @brief Initializes the display grid from the game grid
     * @param Grid Reference to the Grid containing cell data
     */
    void initializeGrid(Grid &Grid);

    /**
     * @brief Renders the current grid state to the window
     * @param window Reference to the SFML RenderWindow for drawing
     */
    void renderGrid(sf::RenderWindow &window);

    /**
     * @brief Processes keyboard and window events
     * 
     * Handles: Space (pause), Up/Down arrows (speed), Right arrow (step), Escape (quit)
     */
    void handleEvents();

    /**
     * @brief Toggles the pause state of the simulation
     */
    void togglePause();

    /**
     * @brief Sets the delay between generation updates
     * @param delay New delay in seconds (minimum 0.1s)
     */
    void setSpeed(float delay);

    /**
     * @brief Checks if the simulation is paused
     * @return true if paused, false otherwise
     */
    bool isPaused() const;

    /**
     * @brief Gets the current delay between steps
     * @return Delay in seconds
     */
    float getDelayBetweenSteps() const;

    /**
     * @brief Checks if a manual step was requested
     * @return true if step requested, false otherwise
     */
    bool stepRequested() const;

    /**
     * @brief Clears the step request flag
     */
    void clearFlags();


    std::vector<std::vector<int>> getGridDisplay();
};
