/**
 * @file NormalCell.h
 * @brief Definition of the NormalCell class
 * 
 * NormalCell represents a standard cell in the Game of Life that
 * can change state according to the game rules.
 */

#pragma once
#include "cell.h"

/**
 * @class NormalCell
 * @brief A standard cell that follows the Game of Life rules
 * 
 * NormalCells can change state based on the number of alive neighbors
 * according to the selected game rule (e.g., Standard, EasyMode).
 */
class NormalCell : public Cell {
public:
    /**
     * @brief Default constructor - creates a dead cell
     */
    NormalCell();

    /**
     * @brief Constructs a NormalCell with an initial state
     * @param s_i Initial state (true = alive, false = dead)
     */
    NormalCell(bool s_i);

    /**
     * @brief Identifies this cell as a normal cell (not an obstacle)
     * @return Always returns false
     */
    bool isObstacle();
};
