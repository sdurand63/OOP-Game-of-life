//Implementation of the Obstacle class
#include "obstacle.h"


//Constructs an Obstacle with an initial state
//State is fixed and cannot change during simulation
Obstacle::Obstacle(bool s_i) : Cell(s_i) {}

//Returns true - this is an obstacle
bool Obstacle::isObstacle(){
    return true;
}
