#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "../core/grid.h"


class GUI {
private:
    int cellSize;
    int gridWidth;
    int gridHeight;
    std::vector<std::vector<int>> gridDisplay;
    
public:
    GUI(int cellSize, int gridWidth, int gridHeight) : cellSize(cellSize), gridWidth(gridWidth), gridHeight(gridHeight) {}

    void initializeGrid(Grid &Grid);

    void renderGrid(sf::RenderWindow &window);

};
