/**
 * @file cell.h
 * @brief Abstract base class for cells in the Game of Life
 * 
 * This header defines the Cell abstract class that serves as the base
 * for all cell types (NormalCell, Obstacle) in the Game of Life.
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
         * @param s_i Initial state (default: false = dead)
         */
        Cell(bool s_i=false);

        /**
         * @brief Gets the current state of the cell
         * @return true if alive, false if dead
         */
        bool getState();

        /**
         * @brief Sets the state of the cell
         * @param state New state to set (0 or 1)
         * @note State change is ignored for obstacle cells
         */
        void setState(bool state);

        /**
         * @brief Checks if the cell is an obstacle
         * @return true if obstacle, false otherwise
         * @note Pure virtual method - must be implemented by derived classes
         */
        virtual bool isObstacle()=0;

};
