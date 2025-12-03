#pragma once
#include "cell.h"
#include "rule.h"
#include <string>
using namespace std;

class Grid{
private:
    int height;
    int width;
    Cell*** grid;
    Rule* rule;

public:
    Grid(string filePath);

    Cell*** getGrid();
    Cell* getCellGrid(int x, int y);
    void setGrid(Cell*** G);
    void setCellGrid(int x, int y, bool newState);
    int getHeight();
    int getWidth();
    void calculerGrid(Grid grid2);
    
};

