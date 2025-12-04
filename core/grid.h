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
    Grid(int h, int w);
    Grid(Grid& other);
    Grid& operator=(Grid& other);

    ~Grid();

    Cell*** getGrid();
    Cell* getCellGrid(int x, int y);
    void setGrid(Cell*** G);
    void setCellGrid(int x, int y, int newState);
    int getHeight();
    int getWidth();
    Rule* getRule();
    void calculerGrid(Grid* grid2);
    
};

