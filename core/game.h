#pragma once
#include <iostream>
#include <fstream>
#include "grid.h"
using namespace std;

class Game{
private:
    string filepath;
    int iterations;
    Cell*** lastGrid;
    int lastHeight;
    int lastWidth;
public:
    Game();

    ~Game();

    int getIterations();
    string getFilepath();
    Cell*** getLastGrid();
    int getLastHeight();
    int getLastWidth();

    void run();    

};



