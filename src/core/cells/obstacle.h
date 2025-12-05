//Special cell type that cannot change its state
#pragma once
#include "cell.h"


//A cell that maintains its state regardless of game rules
class Obstacle : public Cell {
public:
    //Constructs an Obstacle with an initial state
    //Initial state (true = alive, false = dead)
    Obstacle(bool s_i);

    //Returns true - this is an obstacle
    bool isObstacle();
};
