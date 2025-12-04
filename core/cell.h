#pragma once


class Cell {
    protected:
        bool cellState; // true for alive, false for dead
    public:
        Cell(bool s_i) : cellState(s_i) {}

        bool getState(){
            return cellState;
        }

        void setState(bool state){
            if (!isObstacle()){
                if (state == 0 || state == 1){
                    cellState = state;
                }
                
            }
        }    

        virtual bool isObstacle()=0;

};

class Obstacle:public Cell{
public:
    Obstacle(bool s_i) : Cell(s_i) {}

    bool isObstacle(){
        return true;
    }
        
};

class NormalCell:public Cell{
public:
    NormalCell(bool s_i) : Cell(s_i) {};
    
    bool isObstacle(){
        return false;
    }
};

