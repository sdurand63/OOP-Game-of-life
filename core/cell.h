#include <iostream>
#ifndef CELL_H
#define CELL_H

class Cell {
    private:
        bool cellState; // true for alive, false for dead
    public:
        Cell(bool state = false) : cellState(state) {}

        bool getState(){
            return cellState;
        }

        void setState(bool state){
            cellState = state;
        }
    
};

#endif // CELL_H