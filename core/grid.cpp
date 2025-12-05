/**
 * @file grid.cpp
 * @brief Implementation of the Grid class for Conway's Game of Life
 */

#include <fstream>
#include <vector>
#include <iostream>
using namespace std;
#include "cells/cell.h"
#include "cells/NormalCell.h"
#include "cells/obstacle.h"
#include "grid.h"
#include "rules/rule.h"
#include "rules/standard.h"
#include "rules/easymode.h"

/**
 * @brief Constructs a Grid from a configuration file
 * 
 * Parses the file to extract grid dimensions and initial cell states.
 * Prompts user to select a game rule after loading.
 * 
 * @param filePath Path to the grid configuration file
 */
Grid::Grid(string filePath){
    int currentLine = 0;
    int currentCol = 0;
    char c;
    
    std::ifstream file(filePath);
    std::string line;

    // Read file line by line
    while (std::getline(file, line)){

        // First line contains grid dimensions (height width)
        if (currentLine == 0) {
            string linetext;
            string columntext;
            bool readingline = true;
            
            // Parse the dimension values separated by space
            for (int i = 0; i < line.size(); i++){
                char c = line[i];
                if (c == ' '){
                    readingline = false;
                }
                else {
                    if (readingline){
                        linetext += c;
                    }
                    else {
                        columntext += c;
                    }
                }
            }
            width = stoi(columntext);
            height = stoi(linetext);

            currentLine += 1;
            
            // Allocate memory for the grid and initialize all cells as dead
            grid = new Cell**[height];
            for (int l = 0; l < height; ++l) {
                grid[l] = new Cell*[width];
                for (int c = 0; c < width; ++c) {
                    grid[l][c] = new NormalCell(0);
                }
            }
            
        }

        // Subsequent lines contain cell states
        else {
            for (int i = 0; i < line.size(); i++){
                c = line[i];
                switch (c){
                    case '0':
                        // Dead cell - already initialized as dead
                        break;
                    case '1':
                        // Alive cell - set state to alive
                        grid[currentLine-1][currentCol]->setState(1); 
                        break;
                    case '2':
                        // Dead obstacle - replace normal cell with obstacle
                        delete grid[currentLine-1][currentCol];
                        grid[currentLine-1][currentCol] = new Obstacle(0);
                        break;
                    case '3':
                        // Alive obstacle - replace normal cell with alive obstacle
                        delete grid[currentLine-1][currentCol];
                        grid[currentLine-1][currentCol] = new Obstacle(1);
                        break;
                    default:
                        // Skip any other characters (spaces, etc.)
                        continue;
                }
                currentCol += 1;
            }
            currentLine += 1;
            currentCol = 0;
        }
    }
    cout << "Grid loaded successfully!" << endl;

    // Prompt user to select game rule
    cout << "Which rule do you want to play with?" << endl;
    cout << "1. Classic - 2. EasyMode : ";
    int ruleChoice;
    cin >> ruleChoice;
    switch (ruleChoice){
        case 1:
            rule = new Standard();
            break;
        case 2:
            rule = new EasyMode();
            break;
        default:
            // Default to Standard rule for invalid input
            rule = new Standard();
            break;
    }
    cout <<endl;
}

/**
 * @brief Constructs an empty Grid with specified dimensions
 * 
 * Creates a grid filled with dead normal cells and prompts
 * user to select a game rule.
 * 
 * @param h Height (number of rows)
 * @param w Width (number of columns)
 */
Grid::Grid(int h, int w){
    height = h;
    width = w;
    
    // Allocate and initialize grid with dead cells
    grid = new Cell**[height];
    for (int l = 0; l < height; ++l) {
        grid[l] = new Cell*[width];
        for (int c = 0; c < width; ++c) {
            grid[l][c] = new NormalCell(0);
        }
    }
    cout << "Grid loaded successfully!" << endl;

    // Prompt user to select game rule
    cout << "Which rule do you want to play with?" << endl;
    cout << "1. Classic - 2. EasyMode : ";
    int ruleChoice;
    cin >> ruleChoice;
    switch (ruleChoice){
        case 1:
            rule = new Standard();
            break;
        case 2:
            rule = new EasyMode();
            break;
        default:
            rule = new Standard();
            break;
    }
    cout <<endl;
}

/**
 * @brief Copy constructor - creates a deep copy of another Grid
 * 
 * Allocates new memory and copies all cell states and types.
 * 
 * @param other Reference to the Grid to copy
 */
Grid::Grid(Grid& other){
    height = other.getHeight();
    width = other.getWidth();
    rule = other.getRule();
    
    // Allocate memory and copy each cell
    grid = new Cell**[height];
    for (int l = 0; l < height; ++l) {
        grid[l] = new Cell*[width];
        for (int c = 0; c < width; ++c) {
            Cell* otherCell = other.getCellGrid(l, c);
            // Create appropriate cell type based on original
            if (otherCell->isObstacle()){
                grid[l][c] = new Obstacle(otherCell->getState());
            }
            else {
                grid[l][c] = new NormalCell(otherCell->getState());
            }
        }
    }
}

/**
 * @brief Destructor - frees all allocated memory
 * 
 * Deletes all cells, then the row arrays, then the grid array itself.
 */
Grid::~Grid(){
    for (int l = 0; l < height; ++l) {
        for (int c = 0; c < width; ++c) {
            delete grid[l][c];
        }
        delete[] grid[l];
    }
    delete[] grid;
    delete rule;
}

/**
 * @brief Gets the raw grid array
 * @return Pointer to the 2D Cell array
 */
Cell*** Grid::getGrid(){
    return grid;
}

/**
 * @brief Gets a specific cell from the grid
 * @param line Row index
 * @param col Column index
 * @return Pointer to the Cell at the specified position
 */
Cell* Grid::getCellGrid(int line, int col){
    return grid[line][col];
}

/**
 * @brief Sets the entire grid array
 * @param G Pointer to the new 2D Cell array
 */
void Grid::setGrid(Cell*** G){
    grid = G;
}

/**
 * @brief Sets the state of a specific cell
 * 
 * For obstacle states (2, 3), creates a new Obstacle object.
 * For normal states (0, 1), updates the existing cell's state.
 * 
 * @param x Row index
 * @param y Column index
 * @param newState New state value
 */
void Grid::setCellGrid(int x, int y,int newState){
    if (newState == 2 || newState == 3){
        // Create obstacle cell (state 2 = dead, 3 = alive)
        delete grid[x][y];
        grid[x][y] = new Obstacle(newState - 2);
    }
    else {
        // Update normal cell state
        grid[x][y]->setState(newState);
    }
}

/**
 * @brief Gets the grid height
 * @return Number of rows
 */
int Grid::getHeight(){
    return height;
}

/**
 * @brief Gets the grid width
 * @return Number of columns
 */
int Grid::getWidth(){
    return width;
}

/**
 * @brief Gets the current rule
 * @return Pointer to the Rule object
 */
Rule* Grid::getRule(){
    return rule;
}


/**
 * @brief Computes the next generation of cells
 * 
 * For each cell (except obstacles), counts alive neighbors and applies
 * the game rule to determine if the cell should change state.
 * Uses toroidal boundary conditions (grid wraps around edges).
 * 
 * @param grid2 Pointer to the destination Grid for the next state
 */
void Grid::calculerGrid(Grid* grid2){
    int cpt;
    bool state;
    int line, col;
    
    // Iterate through all cells
    for (int line=0 ; line<height ; line++){
        for (int col=0 ; col<width ; col++){
            // Skip obstacle cells - they don't change
            if (getCellGrid(line,col)->isObstacle()){
                continue;
            }
            else {
                // Count alive neighbors
                cpt=0;
                for (int i=-1 ; i<2 ; i++){
                    for (int j=-1 ; j<2 ; j++){
                        // Skip the cell itself
                        if (i==0 && j==0){
                            continue;
                        }
                        // Calculate neighbor position with wraparound (toroidal grid)
                        int x = (line + i + height) % height;
                        int y = (col + j + width) % width;
                        if (getCellGrid(x,y)->getState() == 1) cpt++;
                    }
                }
                
                // Apply rule to determine if state should change
                state = getCellGrid(line,col)->getState();
                if (rule->applyRule(cpt, state)){
                    grid2->setCellGrid(line,col, !state);
                }
            }
        }
    }

}

