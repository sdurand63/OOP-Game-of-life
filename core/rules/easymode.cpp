/**
 * @file easymode.cpp
 * @brief Implementation of the EasyMode rule class
 */

#include "easymode.h"

/**
 * @brief Applies the EasyMode rule
 * 
 * For alive cells: survives with 2-5 neighbors
 * For dead cells: born if exactly 3 neighbors
 * 
 * @param cpt Number of alive neighbors
 * @param state Current cell state
 * @return true if cell should change state
 */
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

/**
 * @brief Gets the rule name
 * @return "EasyMode"
 */
string EasyMode::getRuleName() {
    return "EasyMode";
}

/**
 * @brief Gets the rule notation
 * @return "B3S2345" (Birth with 3, Survival with 2-5)
 */
string EasyMode::getDescription() {
    return "B3S2345";
}
