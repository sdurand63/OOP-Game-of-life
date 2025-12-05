//Implementation of the EasyMode rule class
#include "easymode.h"


//Applies the EasyMode rule
//Alive: survives with 2-5 neighbors, Dead: born if 3 neighbors
bool EasyMode::applyRule(int cpt, bool state) {
    if(state){
        // Alive cell: survives with 2-5 neighbors
        return (!(cpt == 2 || cpt == 3 || cpt == 4 || cpt == 5));
    }
    else{
        // Dead cell: born if exactly 3 neighbors
        return (cpt == 3);
    }
}

//Returns "EasyMode"
string EasyMode::getRuleName() {
    return "EasyMode";
}

//Returns "B3S2345"
string EasyMode::getDescription() {
    return "B3S2345";
}
