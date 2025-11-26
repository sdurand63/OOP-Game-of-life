#include <iostream>
#ifndef CELL_H
#define CELL_H

class Cell {
    private:
        bool cellState;
    public:
        Cell(bool state) : cellState(state) {}

        bool getState(){
            return cellState;
        }

        void setState(bool state){
            cellState = state;
        }
    
};

#endif // CELL_H