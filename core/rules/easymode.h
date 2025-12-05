/**
 * @file easymode.h
 * @brief Definition of the EasyMode rule class
 * 
 * EasyMode represents modified rules with extended survival conditions (B3/S2345).
 */

#pragma once
#include "rule.h"

/**
 * @class EasyMode
 * @brief Modified rules with extended survival conditions (B3/S2345)
 * 
 * Birth: A dead cell with exactly 3 neighbors becomes alive
 * Survival: An alive cell with 2, 3, 4, or 5 neighbors survives
 * This creates more stable patterns and slower decay.
 */
class EasyMode : public Rule{
public:
    /**
     * @brief Applies the EasyMode rule
     * @param cpt Number of alive neighbors
     * @param state Current cell state
     * @return true if cell should change state
     */
    bool applyRule(int cpt, bool state) override;

    /**
     * @brief Gets the rule name
     * @return "EasyMode"
     */
    string getRuleName() override;

    /**
     * @brief Gets the rule notation
     * @return "B3S2345" (Birth with 3, Survival with 2-5)
     */
    string getDescription() override;
};
