#include <SFML/Graphics.hpp>
#include "gui.h"
#include "../core/grid.h"

using namespace sf;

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

                case Keyboard::R:
                    game.reset();
                    break;

                case Keyboard::Right:
                    game.step();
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

void GUI::togglePause() {
    paused = !paused;
    game.setPause(paused);
}

void GUI::setSpeed(float delay) {
    if (delay >= 0.1f) {
        delayBetweenSteps = delay;
    }
}

bool GUI::isPaused() const {
    return paused;
}

float GUI::getDelayBetweenSteps() const {
    return delayBetweenSteps;
}

void GUI::initializeGrid(Grid &Grid) {
    gridDisplay.resize(gridWidth, std::vector<int>(gridHeight, 0));
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            if (!Grid.getCellGrid(x,y)->isObstacle()) {
                if (Grid.getCellGrid(x,y)->getState() == 1) {
                    gridDisplay[x][y] = 1;
                } 
                else {
                    gridDisplay[x][y] = 0;
                }
            }
            else {
                if (Grid.getCellGrid(x,y)->getState() == 1) {
                    gridDisplay[x][y] = 3; // Obstacle alive
                } 
                else {
                    gridDisplay[x][y] = 2; // Obstacle dead
                }
            }
        }
    }
}


void GUI::renderGrid(sf::RenderWindow &window) {
    int x, y;
    
    window.clear();
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    for (x = 0; x < gridWidth; ++x) {
        for (y = 0; y < gridHeight; ++y) {
            cell.setPosition(x * cellSize, y * cellSize);
            switch (gridDisplay[x][y]) {
                case 0:
                    cell.setFillColor(sf::Color::White); // White for dead cell
                    window.draw(cell);
                    break;
                case 1:
                    cell.setFillColor(sf::Color::Black); // Black for alive cell
                    window.draw(cell);
                    break;
                case 2: // Obstacle dead
                    cell.setFillColor(sf::Color(255, 253, 105)); //Light yellow for dead obstacle
                    window.draw(cell);
                    break;
                case 3: // Obstacle alive
                    cell.setFillColor(sf::Color(0, 37, 77)); // Dark blue for alive obstacle
                    window.draw(cell);
                    break;
            }
        }
    }
    window.display();
}
