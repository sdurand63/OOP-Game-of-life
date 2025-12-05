//Implementation of the Standard rule class
#include "standard.h"


//Applies the standard rule
//Alive: dies if not 2 or 3 neighbors, Dead: born if 3 neighbors
bool Standard::applyRule(int cpt, bool state) {
    if(state){
        // Alive cell: dies if not 2 or 3 neighbors
        return (!(cpt == 2 || cpt == 3));
    }
    else{
        // Dead cell: born if exactly 3 neighbors
        return (cpt == 3);
    }
}

//Returns "Standard"
string Standard::getRuleName() {
    return "Standard";
}

//Returns "B3S23"
string Standard::getDescription() {
    return "B3S23";
}
