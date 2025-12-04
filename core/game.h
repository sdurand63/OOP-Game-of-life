#pragma once
#include <iostream>
#include <fstream>
#include "cell.h"
using namespace std;

class Game{
private:
    string filepath;
    int iterations;

    Cell*** lastGrid;
    int lastHeight;
    int lastWidth;
    int speed = 1000; // milliseconds
    bool pause = false;
public:
    Game();

    ~Game();

    int getIterations();
    string getFilepath();
    Cell*** getLastGrid();
    int getLastHeight();
    int getLastWidth();
    void setPause(bool p);
    void AddSpeed(int s);
    int getSpeed();

    void run();
    void reset();
    void step();

};



