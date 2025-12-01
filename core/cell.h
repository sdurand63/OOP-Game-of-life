#pragma once
#include <iostream>
//truc
/*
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
*/

class Cell {
    protected:
        bool cellState; // true for alive, false for dead
    public:
        Cell(bool s_i=false) : cellState(s_i) {}

        bool getState(){
            return cellState;
        }

        virtual void setState(bool state);     
        virtual bool isObstacle()=0;

};

class Obstacle:public Cell{
public:
    Obstacle(bool s_i) : Cell(s_i) {}

    void setState(bool state) {} //do nothing because obstacle cells cannot change state
    bool isObstacle(){
        return true;
    }
        
};

class NormalCell:public Cell{
public:
    NormalCell();
    
    void setState(bool s) {
        cellState = s;
    }
    bool isObstacle(){
        return false;
    }
};

