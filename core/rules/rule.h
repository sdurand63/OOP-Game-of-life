//Abstract base class for game rules in Conway's Game of Life
#pragma once
#include<iostream>
using namespace std;


//Abstract base class for defining game rules
//Rules determine when cells should change state based on neighbors
class Rule{

public:
    //Determines if a cell should change state
    //Parameters: cpt Number of alive neighbors (0-8), state Current cell state
    //Returns true if the cell should change state
    virtual bool applyRule(int cpt, bool state) = 0;

    //Gets the name of the rule
    virtual string getRuleName() = 0;

    //Gets the rule notation description (e.g., "B3S23")
    virtual string getDescription() = 0;
};
