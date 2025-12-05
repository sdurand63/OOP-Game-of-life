//Standard cell that can change state according to game rules
#pragma once
#include "cell.h"


//A standard cell that follows the Game of Life rules
//Can change state based on the number of alive neighbors
class NormalCell : public Cell {
public:
    //Default constructor - creates a dead cell
    NormalCell();

    //Constructs a NormalCell with an initial state
    //Initial state (true = alive, false = dead)
    NormalCell(bool s_i);

    //Returns false - this is not an obstacle
    bool isObstacle();
};
