/**
 * @file standard.cpp
 * @brief Implementation of the Standard rule class
 */

#include "standard.h"

/**
 * @brief Applies the standard Game of Life rule
 * 
 * For alive cells: dies if not 2 or 3 neighbors
 * For dead cells: born if exactly 3 neighbors
 * 
 * @param cpt Number of alive neighbors
 * @param state Current cell state
 * @return true if cell should change state
 */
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

/**
 * @brief Gets the rule name
 * @return "Standard"
 */
string Standard::getRuleName() {
    return "Standard";
}

/**
 * @brief Gets the rule notation
 * @return "B3S23" (Birth with 3, Survival with 2-3)
 */
string Standard::getDescription() {
    return "B3S23";
}
