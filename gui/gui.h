#ifndef GUI_H
#define GUI_H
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
        GUI(int cellSize, int gridWidth, int gridHeight):
            cellSize(cellSize), gridWidth(gridWidth), gridHeight(gridHeight) {}


        void initializeGrid(Grid &Grid) {
            gridDisplay.resize(gridWidth, std::vector<int>(gridHeight, 0));
        for (int x = 0; x < gridWidth; ++x) {
                for (int y = 0; y < gridHeight; ++y) {
                    if (!Grid.getCellGrid(x,y)->isObstacle()) {
                        if (Grid.getCellGrid(x,y)->getState() == 1) {
                            gridDisplay[x][y] = 1;
                        } else {
                            gridDisplay[x][y] = 0;
                        }
                    }
                    else {
                        if (Grid.getCellGrid(x,y)->getState() == 1) {
                            gridDisplay[x][y] = 3; // Obstacle alive
                        } else {
                            gridDisplay[x][y] = 2; // Obstacle dead
                        }
                    }
                }
            }
        }

void renderGrid(sf::RenderWindow &window) {
            int x, y;
            
            window.clear();
            sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
            for (x = 0; x < gridWidth; ++x) {
                for (y = 0; y < gridHeight; ++y) {
                    if (gridDisplay[x][y] == 1) {
                        cell.setFillColor(sf::Color::White);
                        cell.setPosition(x * cellSize, y * cellSize);
                        window.draw(cell);
                    }
                    else if (gridDisplay[x][y] == 3) {
                        cell.setFillColor(sf::Color::Red);
                        cell.setPosition(x * cellSize, y * cellSize);
                        window.draw(cell);
                    }
                }
            }
            window.display();
        }

};






#endif