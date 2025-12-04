#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "../core/grid.h"
#include "../core/game.h"


class GUI {
private:
    int cellSize;
    int gridWidth;
    int gridHeight;
    std::vector<std::vector<int>> gridDisplay;
    sf::RenderWindow& window;
    bool paused;
    float delayBetweenSteps;
    
public:
    GUI(int cellSize, int gridWidth, int gridHeight, sf::RenderWindow& window) 
        : cellSize(cellSize), gridWidth(gridWidth), gridHeight(gridHeight), 
          window(window), paused(false), delayBetweenSteps(1.0f) {}

    void initializeGrid(Grid &Grid);

    void renderGrid(sf::RenderWindow &window);

    void handleEvents();

    void togglePause();

    void setSpeed(float delay);

    bool isPaused() const;

    float getDelayBetweenSteps() const;

    std::vector<std::vector<int>> getGridDisplay() const ;

};
