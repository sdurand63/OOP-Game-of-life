/**
 * @file cell.h
 * @brief Definition of Cell classes for Conway's Game of Life
 * 
 * This file contains the abstract Cell base class and its derived classes:
 * - Obstacle: A cell that cannot change state
 * - NormalCell: A standard cell that follows the game rules
 */

#pragma once


/**
 * @class Cell
 * @brief Abstract base class representing a cell in the Game of Life grid
 * 
 * A Cell can be either alive (true) or dead (false). The behavior of state
 * changes depends on the specific cell type (obstacle vs normal).
 */
class Cell {
    protected:
        bool cellState; // true for alive, false for dead
    public:
        /**
         * @brief Constructs a Cell with an initial state
         * @param s_i Initial state (true = alive, false = dead)
         */
        Cell(bool s_i) : cellState(s_i) {}

        /**
         * @brief Gets the current state of the cell
         * @return true if alive, false if dead
         */
        bool getState(){
            return cellState;
        }

        /**
         * @brief Sets the state of the cell
         * @param state New state to set (0 or 1)
         * @note State change is ignored for obstacle cells
         */
        void setState(bool state){
            if (!isObstacle()){
                if (state == 0 || state == 1){
                    cellState = state;
                }
                
            }
        }    

        /**
         * @brief Checks if the cell is an obstacle
         * @return true if obstacle, false otherwise
         * @note Pure virtual method - must be implemented by derived classes
         */
        virtual bool isObstacle()=0;

};

/**
 * @class Obstacle
 * @brief A cell type that cannot change its state
 * 
 * Obstacles are special cells that maintain their initial state
 * regardless of the game rules. They can be alive or dead but
 * will never transition between states.
 */
class Obstacle:public Cell{
public:
    /**
     * @brief Constructs an Obstacle with an initial state
     * @param s_i Initial state (true = alive, false = dead)
     */
    Obstacle(bool s_i) : Cell(s_i) {}

    /**
     * @brief Identifies this cell as an obstacle
     * @return Always returns true
     */
    bool isObstacle(){
        return true;
    }
        
};

/**
 * @class NormalCell
 * @brief A standard cell that follows the Game of Life rules
 * 
 * NormalCells can change state based on the number of alive neighbors
 * according to the selected game rule (e.g., Standard, EasyMode).
 */
class NormalCell:public Cell{
public:
    /**
     * @brief Constructs a NormalCell with an initial state
     * @param s_i Initial state (true = alive, false = dead)
     */
    NormalCell(bool s_i) : Cell(s_i) {};
    
    /**
     * @brief Identifies this cell as a normal cell (not an obstacle)
     * @return Always returns false
     */
    bool isObstacle(){
        return false;
    }
};

