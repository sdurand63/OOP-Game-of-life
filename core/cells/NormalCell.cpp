/**
 * @file NormalCell.cpp
 * @brief Implementation of the NormalCell class
 */

#include "NormalCell.h"

/**
 * @brief Default constructor
 * 
 * Creates a dead normal cell by calling the parent
 * Cell constructor with false.
 */
NormalCell::NormalCell() : Cell() {}

/**
 * @brief Identifies this cell as a normal cell
 * @return false - this is not an obstacle
 */
bool NormalCell::isObstacle(){
    return false;
}
