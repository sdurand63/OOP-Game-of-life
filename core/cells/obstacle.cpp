/**
 * @file obstacle.cpp
 * @brief Implementation of the Obstacle class
 */

#include "obstacle.h"

/**
 * @brief Constructs an Obstacle with an initial state
 * @param s_i Initial state (true = alive, false = dead)
 * 
 * The obstacle's state is fixed at construction time and
 * cannot be changed during the simulation.
 */
Obstacle::Obstacle(bool s_i) : Cell(s_i) {}

/**
 * @brief Identifies this cell as an obstacle
 * @return true - this cell is an obstacle
 */
bool Obstacle::isObstacle(){
    return true;
}
