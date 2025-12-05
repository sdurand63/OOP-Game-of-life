/**
 * @file gui.cpp
 * @brief Implementation of the GUI class for SFML-based graphical display
 */

#include <SFML/Graphics.hpp>
#include "gui.h"
#include "../core/grid.h"

using namespace sf;

/**
 * @brief Processes keyboard and window events
 * 
 * Handles the following controls:
 * - Escape: Close the window
 * - Space: Toggle pause
 * - Right Arrow: Request manual step (when paused)
 * - Up Arrow: Increase simulation speed
 * - Down Arrow: Decrease simulation speed
 */
void GUI::handleEvents() {
    Event event;
    while (window.pollEvent(event)) {
        // Handle window close event
        if (event.type == Event::Closed) {
            window.close();
        }

        // Handle keyboard input
        if (event.type == Event::KeyPressed) {
            switch (event.key.code) {
                case Keyboard::Escape:
                    // Close window and exit
                    window.close();
                    break;

                case Keyboard::Space:
                    // Toggle pause/resume simulation
                    togglePause();
                    break;

                case Keyboard::Right:
                    // Request manual step (only works when paused)
                    shouldStep = true;  
                    break;

                case Keyboard::Up:
                    // Decrease delay = faster simulation
                    setSpeed(delayBetweenSteps - 0.2f);
                    break;

                case Keyboard::Down:
                    // Increase delay = slower simulation
                    setSpeed(delayBetweenSteps + 0.2f);
                    break;

                default:
                    break;
            }
        }
    }
}


/**
 * @brief Toggles the pause state of the simulation
 */
void GUI::togglePause() {
    paused = !paused;
}

/**
 * @brief Sets the delay between generation updates
 * @param delay New delay in seconds (minimum 0.1s enforced)
 */
void GUI::setSpeed(float delay) {
    // Enforce minimum delay to prevent too fast updates
    if (delay >= 0.1f) {
        delayBetweenSteps = delay;
    }
}

/**
 * @brief Checks if the simulation is currently paused
 * @return true if paused, false otherwise
 */
bool GUI::isPaused() const {
    return paused;
}

/**
 * @brief Gets the current delay between generation steps
 * @return Current delay in seconds
 */
float GUI::getDelayBetweenSteps() const {
    return delayBetweenSteps;
}

/**
 * @brief Initializes the display grid from the game grid data
 * 
 * Converts cell states to display values:
 * - 0: Dead normal cell
 * - 1: Alive normal cell
 * - 2: Dead obstacle
 * - 3: Alive obstacle
 * 
 * @param Grid Reference to the Grid containing cell data
 */
void GUI::initializeGrid(Grid &Grid) {
    // Resize display grid to match dimensions
    gridDisplay.resize(gridWidth, std::vector<int>(gridHeight, 0));
    
    // Copy cell states to display grid
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            if (!Grid.getCellGrid(y,x)->isObstacle()) {
                // Normal cell
                if (Grid.getCellGrid(y,x)->getState() == 1) {
                    gridDisplay[x][y] = 1;  // Alive
                } 
                else {
                    gridDisplay[x][y] = 0;  // Dead
                }
            }
            else {
                // Obstacle cell
                if (Grid.getCellGrid(y,x)->getState() == 1) {
                    gridDisplay[x][y] = 3; // Obstacle alive
                } 
                else {
                    gridDisplay[x][y] = 2; // Obstacle dead
                }
            }
        }
    }
}


/**
 * @brief Renders the current grid state to the SFML window
 * 
 * Draws each cell as a colored rectangle based on its state:
 * - White: Dead normal cell
 * - Black: Alive normal cell
 * - Light yellow: Dead obstacle
 * - Light blue: Alive obstacle
 * 
 * @param window Reference to the SFML RenderWindow for drawing
 */
void GUI::renderGrid(sf::RenderWindow &window) {
    int x, y;
    
    // Clear the window before drawing
    window.clear();
    
    // Create cell shape with small gap between cells
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    
    // Draw each cell with appropriate color
    for (x = 0; x < gridWidth; ++x) {
        for (y = 0; y < gridHeight; ++y) {
            cell.setPosition(x * cellSize, y * cellSize);
            switch (gridDisplay[x][y]) {
                case 0:
                    // Dead normal cell - White
                    cell.setFillColor(sf::Color::White);
                    window.draw(cell);
                    break;
                case 1:
                    // Alive normal cell - Black
                    cell.setFillColor(sf::Color::Black);
                    window.draw(cell);
                    break;
                case 2:
                    // Dead obstacle - Light yellow
                    cell.setFillColor(sf::Color(255, 253, 105));
                    window.draw(cell);
                    break;
                case 3:
                    // Alive obstacle - Light blue
                    cell.setFillColor(sf::Color(173, 216, 230));
                    window.draw(cell);
                    break;
            }
        }
    }
    
    // Display the drawn content
    window.display();
}

/**
 * @brief Checks if a manual step was requested
 * @return true if step requested, false otherwise
 */
bool GUI::stepRequested() const {return shouldStep;}

/**
 * @brief Clears the step request flag after processing
 */
void GUI::clearFlags() {shouldStep = false;}

std::vector<std::vector<int>> GUI::getGridDisplay(){
    return gridDisplay;
}