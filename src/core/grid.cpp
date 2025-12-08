//Implementation of the Grid class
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


//Constructs a Grid from a configuration file
Grid::Grid(string filePath){
    int currentLine = 0;
    int currentCol = 0;
    char c;
    
    std::ifstream file(filePath);
    std::string line;

    // Read file line by line
    while (std::getline(file, line)){

        // First line contains grid dimensions
        if (currentLine == 0) {
            string linetext;
            string columntext;
            bool readingline = true;
            
            // Parse dimension values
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
            
            // Allocate grid and initialize all cells as dead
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
                        break;
                    case '1':
                        grid[currentLine-1][currentCol]->setState(1); 
                        break;
                    case '2':
                        delete grid[currentLine-1][currentCol];
                        grid[currentLine-1][currentCol] = new Obstacle(0);
                        break;
                    case '3':
                        delete grid[currentLine-1][currentCol];
                        grid[currentLine-1][currentCol] = new Obstacle(1);
                        break;
                    default:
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
            rule = new Standard();
            break;
    }
    cout <<endl;
}

//Constructs an empty Grid with specified dimensions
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

//Copy constructor - creates a deep copy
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
            if (otherCell->isObstacle()){
                grid[l][c] = new Obstacle(otherCell->getState());
            }
            else {
                grid[l][c] = new NormalCell(otherCell->getState());
            }
        }
    }
}

//Destructor - frees all allocated memory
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

//Gets the raw grid array
Cell*** Grid::getGrid(){
    return grid;
}

//Gets a specific cell at position (line, col)
Cell* Grid::getCellGrid(int line, int col){
    return grid[line][col];
}

//Sets the entire grid array
void Grid::setGrid(Cell*** G){
    grid = G;
}

//Sets the state of a specific cell
//For obstacle states (2, 3), creates a new Obstacle object
void Grid::setCellGrid(int x, int y,int newState){
    if (newState == 2 || newState == 3){
        delete grid[x][y];
        grid[x][y] = new Obstacle(newState - 2);
    }
    else {
        grid[x][y]->setState(newState);
    }
}

//Gets the grid height
int Grid::getHeight(){
    return height;
}

//Gets the grid width
int Grid::getWidth(){
    return width;
}

//Gets the current rule
Rule* Grid::getRule(){
    return rule;
}


//Computes the next generation of cells
//Uses toroidal boundary conditions (grid wraps around)
void Grid::calculerGrid(Grid* grid2){
    int cpt;
    bool state;
    int line, col;
    
    for (int line=0 ; line<height ; line++){
        for (int col=0 ; col<width ; col++){
            // Skip obstacle cells
            if (getCellGrid(line,col)->isObstacle()){
                continue;
            }
            else {
                // Count alive neighbors
                cpt=0;
                for (int i=-1 ; i<2 ; i++){
                    for (int j=-1 ; j<2 ; j++){
                        if (i==0 && j==0){
                            continue;
                        }
                        // Calculate neighbor position with wraparound
                        int x = (line + i + height) % height;
                        int y = (col + j + width) % width;
                        if (getCellGrid(x,y)->getState() == 1) cpt++;
                    }
                }
                
                // Apply rule to determine state change
                state = getCellGrid(line,col)->getState();
                if (rule->applyRule(cpt, state)){
                    grid2->setCellGrid(line,col, !state);
                }
                else{
                    grid2->setCellGrid(line,col,state);
                }
            }
        }
    }

}

