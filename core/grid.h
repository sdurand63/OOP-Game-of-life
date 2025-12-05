/**
 * @file grid.h
 * @brief Definition of the Grid class for Conway's Game of Life
 * 
 * The Grid class manages a 2D array of Cell pointers and provides
 * methods for loading, manipulating, and computing the next generation
 * of the cellular automaton.
 */

#pragma once
#include "cells/cell.h"
#include "cells/NormalCell.h"
#include "cells/obstacle.h"
#include "rules/rule.h"
#include "rules/standard.h"
#include "rules/easymode.h"
#include <string>
using namespace std;

/**
 * @class Grid
 * @brief Represents the game board containing all cells
 * 
 * The Grid manages cell storage, state transitions, and rule application.
 * It supports loading initial configurations from files and computing
 * subsequent generations using the selected rule set.
 */
class Grid{
private:
    int height;        // Number of rows in the grid
    int width;         // Number of columns in the grid
    Cell*** grid;      // 2D array of Cell pointers
    Rule* rule;        // Pointer to the current game rule

public:
    /**
     * @brief Constructs a Grid from a file
     * @param filePath Path to the configuration file
     * 
     * File format:
     * - First line: height width
     * - Following lines: grid data (0=dead, 1=alive, 2=obstacle dead, 3=obstacle alive)
     */
    Grid(string filePath);

    /**
     * @brief Constructs an empty Grid with specified dimensions
     * @param h Height (number of rows)
     * @param w Width (number of columns)
     */
    Grid(int h, int w);

    /**
     * @brief Copy constructor - creates a deep copy of another Grid
     * @param other Reference to the Grid to copy
     */
    Grid(Grid& other);

    /**
     * @brief Destructor - frees all allocated memory
     */
    ~Grid();

    /**
     * @brief Gets the raw grid array
     * @return Pointer to the 2D Cell array
     */
    Cell*** getGrid();

    /**
     * @brief Gets a specific cell from the grid
     * @param x Row index
     * @param y Column index
     * @return Pointer to the Cell at position (x, y)
     */
    Cell* getCellGrid(int x, int y);

    /**
     * @brief Sets the entire grid array
     * @param G Pointer to the new 2D Cell array
     */
    void setGrid(Cell*** G);

    /**
     * @brief Sets the state of a specific cell
     * @param x Row index
     * @param y Column index
     * @param newState New state (0=dead, 1=alive, 2=obstacle dead, 3=obstacle alive)
     */
    void setCellGrid(int x, int y, int newState);

    /**
     * @brief Gets the grid height
     * @return Number of rows
     */
    int getHeight();

    /**
     * @brief Gets the grid width
     * @return Number of columns
     */
    int getWidth();

    /**
     * @brief Gets the current rule
     * @return Pointer to the Rule object
     */
    Rule* getRule();

    /**
     * @brief Computes the next generation of cells
     * @param grid2 Pointer to the destination Grid for the next state
     * 
     * Applies the game rule to each cell based on neighbor count.
     * Uses toroidal (wraparound) boundary conditions.
     */
    void calculerGrid(Grid* grid2);
    
};

