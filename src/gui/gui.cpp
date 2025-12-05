//Implementation of the GUI class
#include <SFML/Graphics.hpp>
#include "gui.h"
#include "../core/grid.h"

using namespace sf;


//Processes keyboard and window events
//Controls: Escape=quit, Space=pause, Right=step, Up/Down=speed
void GUI::handleEvents() {
    Event event;
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed) {
            window.close();
        }

        if (event.type == Event::KeyPressed) {
            switch (event.key.code) {
                case Keyboard::Escape:
                    window.close();
                    break;

                case Keyboard::Space:
                    togglePause();
                    break;

                case Keyboard::Right:
                    shouldStep = true;  
                    break;

                case Keyboard::Up:
                    setSpeed(delayBetweenSteps - 0.2f);
                    break;

                case Keyboard::Down:
                    setSpeed(delayBetweenSteps + 0.2f);
                    break;

                default:
                    break;
            }
        }
    }
}


//Toggles the pause state
void GUI::togglePause() {
    paused = !paused;
}

//Sets the delay between generation updates
void GUI::setSpeed(float delay) {
    if (delay >= 0.1f) {
        delayBetweenSteps = delay;
    }
}

//Returns true if paused
bool GUI::isPaused() const {
    return paused;
}

//Gets the current delay between steps
float GUI::getDelayBetweenSteps() const {
    return delayBetweenSteps;
}

//Initializes the display grid from the game grid
//Values: 0=dead, 1=alive, 2=obstacle dead, 3=obstacle alive
void GUI::initializeGrid(Grid &Grid) {
    gridDisplay.resize(gridWidth, std::vector<int>(gridHeight, 0));
    
    // inverted coordinates because in the graphic grid : x = position according to columns (width) and y = position according to rows (height)
    for (int x = 0; x < gridWidth; ++x) {           
        for (int y = 0; y < gridHeight; ++y) {
            if (!Grid.getCellGrid(y,x)->isObstacle()) {         // inversion here
                if (Grid.getCellGrid(y,x)->getState() == 1) {  // inversion here
                    gridDisplay[x][y] = 1;
                } 
                else {
                    gridDisplay[x][y] = 0;
                }
            }
            else {
                if (Grid.getCellGrid(y,x)->getState() == 1) {   // inversion here
                    gridDisplay[x][y] = 3;
                } 
                else {
                    gridDisplay[x][y] = 2;
                }
            }
        }
    }
}


//Renders the grid to the SFML window
//Colors: White=dead, Black=alive, Yellow=obstacle dead, Blue=obstacle alive
void GUI::renderGrid(sf::RenderWindow &window) {
    int x, y;
    
    window.clear();
    
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    
    for (x = 0; x < gridWidth; ++x) {
        for (y = 0; y < gridHeight; ++y) {
            cell.setPosition(x * cellSize, y * cellSize);
            switch (gridDisplay[x][y]) {
                case 0:
                    cell.setFillColor(sf::Color::White);
                    window.draw(cell);
                    break;
                case 1:
                    cell.setFillColor(sf::Color::Black);
                    window.draw(cell);
                    break;
                case 2:
                    cell.setFillColor(sf::Color(255, 253, 105));
                    window.draw(cell);
                    break;
                case 3:
                    cell.setFillColor(sf::Color(173, 216, 230));
                    window.draw(cell);
                    break;
            }
        }
    }
    
    window.display();
}

//Returns true if manual step was requested
bool GUI::stepRequested() const {return shouldStep;}

/**
 * @brief Clears the step request flag after processing
 */
void GUI::clearFlags() {shouldStep = false;}

std::vector<std::vector<int>> GUI::getGridDisplay(){return gridDisplay; }
