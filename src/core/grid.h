//Grid class definition for Conway's Game of Life
#pragma once
#include "cells/cell.h"
#include "cells/NormalCell.h"
#include "cells/obstacle.h"
#include "rules/rule.h"
#include "rules/standard.h"
#include "rules/easymode.h"
#include <string>
using namespace std;


//Represents the game board containing all cells
//Manages cell storage, state transitions, and rule application
class Grid{
private:
    int height;        // Number of rows
    int width;         // Number of columns
    Cell*** grid;      // 2D array of Cell pointers
    Rule* rule;        // Current game rule

public:
    //Constructs a Grid from a file
    //File format: first line is "height width", following lines are cell data
    //Cell values: 0=dead, 1=alive, 2=obstacle dead, 3=obstacle alive
    Grid(string filePath);

    //Constructs an empty Grid with specified dimensions
    Grid(int h, int w);

    //Copy constructor - creates a deep copy
    Grid(Grid& other);

    //Destructor - frees all allocated memory
    ~Grid();

    //Gets the raw grid array
    Cell*** getGrid();

    //Gets a specific cell at position (x, y)
    Cell* getCellGrid(int x, int y);

    //Sets the entire grid array
    void setGrid(Cell*** G);

    //Sets the state of a specific cell
    //States: 0=dead, 1=alive, 2=obstacle dead, 3=obstacle alive
    void setCellGrid(int x, int y, int newState);

    //Gets the grid height
    int getHeight();

    //Gets the grid width
    int getWidth();

    //Gets the current rule
    Rule* getRule();

    //Computes the next generation of cells using toroidal boundary
    void calculerGrid(Grid* grid2);
    
};

