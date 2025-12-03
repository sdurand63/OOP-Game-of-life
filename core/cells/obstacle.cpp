#include "obstacle.h"

Obstacle::Obstacle(bool s_i) : Cell(s_i) {}

bool Obstacle::isObstacle(){
    return true;
}
