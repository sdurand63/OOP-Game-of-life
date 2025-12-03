#pragma once


class Cell {
    protected:
        bool cellState; // true for alive, false for dead
    public:
        Cell(bool s_i=false);

        bool getState();

        void setState(bool state);

        virtual bool isObstacle()=0;

};
