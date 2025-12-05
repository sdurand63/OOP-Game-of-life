//Implementation of the Cell base class
#include "cell.h"



//Constructs a Cell with an initial state
//Initial state (true = alive, false = dead)
Cell::Cell(bool s_i) : cellState(s_i) {}

//Gets the current state of the cell
//Returns true if alive, false if dead
bool Cell::getState(){
    return cellState;
}
//Sets the state of the cell
//Only updates state if cell is not an obstacle and
//the new state is valid (0 or 1).
//Parameters: state New state to set
void Cell::setState(bool state){
    // Only allow state change for non-obstacle cells
    if (!isObstacle()){
        // Validate state is 0 or 1
        if (state == 0 || state == 1){
            cellState = state;
        }
    }
}
