#pragma once
#include <iostream>

class Cell {
    private:
        bool cellState; // true for alive, false for dead
        bool obstacle;  // true if the cell is an obstacle
    public:
        Cell() : cellState(0),obstacle(0) {}

        bool getState(){
            return cellState;
        }

        void setState(bool state){
            if (!obstacle) cellState = state;
        }
    
};

