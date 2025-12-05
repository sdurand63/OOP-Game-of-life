/**
 * @file obstacle.h
 * @brief Definition of the Obstacle class
 * 
 * Obstacle represents a special cell type that cannot change its state,
 * regardless of the number of neighbors or game rules applied.
 */

#pragma once
#include "cell.h"

/**
 * @class Obstacle
 * @brief A cell type that cannot change its state
 * 
 * Obstacles are special cells that maintain their initial state
 * regardless of the game rules. They can be alive or dead but
 * will never transition between states during simulation.
 */
class Obstacle : public Cell {
public:
    /**
     * @brief Constructs an Obstacle with an initial state
     * @param s_i Initial state (true = alive, false = dead)
     */
    Obstacle(bool s_i);

    /**
     * @brief Identifies this cell as an obstacle
     * @return Always returns true
     */
    bool isObstacle();
};
