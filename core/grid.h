#pragma once
#include "cell.h"
#include <string>
using namespace std;

class Grid{
private:
    int height;
    int width;
    Cell*** grid;

public:
    Grid(string filePath);

    Cell*** getGrid();
    Cell* getCellGrid(int x, int y);
    void setGrid(Cell*** G);
    void setCellGrid(int x, int y, bool newState);
    void calculerGrid(Grid grid2);
    
};

