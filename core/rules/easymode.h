//Modified rules with extended survival conditions (B3/S2345)
#pragma once
#include "rule.h"


//EasyMode rule: Birth with 3 neighbors, Survival with 2-5 neighbors
//Creates more stable patterns and slower decay
class EasyMode : public Rule{
public:
    //Applies the EasyMode rule
    //Returns true if cell should change state
    bool applyRule(int cpt, bool state) override;

    //Returns "EasyMode"
    string getRuleName() override;

    //Returns "B3S2345"
    string getDescription() override;
};
