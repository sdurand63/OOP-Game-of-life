//Abstract base class for cells in the Game of Life
#pragma once


//Abstract base class representing a cell in the Game of Life grid
// A Cell can be either alive (true) or dead (false). The behavior of state
// changes depends on the specific cell type (obstacle vs normal).
class Cell {
    protected:
        bool cellState; // true for alive, false for dead
    public:
        //Constructs a Cell with an initial state
        //Initial state (default: false = dead)
        Cell(bool s_i=false);

        //Gets the current state of the cell
        //Returns true if alive, false if dead
        bool getState();

        //Sets the state of the cell
        //Parameters: state New state to set (0 or 1)
        //Note: State change is ignored for obstacle cells
        void setState(bool state);

        //Checks if the cell is an obstacle
        //Returns true if obstacle, false otherwise
        //Note: Pure virtual method - must be implemented by derived classes
        virtual bool isObstacle()=0;

};
