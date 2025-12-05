//Implementation of the NormalCell class
#include "NormalCell.h"


//Default constructor - creates a dead cell
NormalCell::NormalCell() : Cell() {}

//Constructs a NormalCell with an initial state
NormalCell::NormalCell(bool s_i) : Cell(s_i) {}

//Returns false - this is not an obstacle
bool NormalCell::isObstacle(){
    return false;
}
