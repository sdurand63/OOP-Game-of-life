#include "cell.h"

Cell::Cell(bool s_i) : cellState(s_i) {}

bool Cell::getState(){
    return cellState;
}

void Cell::setState(bool state){
    if (!isObstacle()){
        if (state == 0 || state == 1){
            cellState = state;
        }
    }
}
