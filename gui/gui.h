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
    Game& game;
    bool paused;
    float delayBetweenSteps;
    
public:
    GUI(int cellSize, int gridWidth, int gridHeight, sf::RenderWindow& window, Game& game) 
        : cellSize(cellSize), gridWidth(gridWidth), gridHeight(gridHeight), 
          window(window), game(game), paused(false), delayBetweenSteps(1.0f) {}

    void initializeGrid(Grid &Grid);

    void renderGrid(sf::RenderWindow &window);

    void handleEvents();

    void togglePause();

    void setSpeed(float delay);

    bool isPaused() const;

    float getDelayBetweenSteps() const;

};
