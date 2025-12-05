//Classic Conway's Game of Life rules (B3/S23)
#pragma once
#include "rule.h"


//Standard rule: Birth with 3 neighbors, Survival with 2-3 neighbors
class Standard : public Rule{
public:
    //Applies the standard Game of Life rule
    //Returns true if cell should change state
    bool applyRule(int cpt, bool state) override;

    //Returns "Standard"
    string getRuleName() override;

    //Returns "B3S23"
    string getDescription() override;
};
