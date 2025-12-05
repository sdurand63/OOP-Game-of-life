/**
 * @file standard.h
 * @brief Definition of the Standard rule class
 * 
 * Standard represents the classic Conway's Game of Life rules (B3/S23).
 */

#pragma once
#include "rule.h"

/**
 * @class Standard
 * @brief Classic Conway's Game of Life rules (B3/S23)
 * 
 * Birth: A dead cell with exactly 3 neighbors becomes alive
 * Survival: An alive cell with 2 or 3 neighbors survives
 * Death: All other alive cells die (underpopulation or overpopulation)
 */
class Standard : public Rule{
public:
    /**
     * @brief Applies the standard Game of Life rule
     * @param cpt Number of alive neighbors
     * @param state Current cell state
     * @return true if cell should change state
     */
    bool applyRule(int cpt, bool state) override;

    /**
     * @brief Gets the rule name
     * @return "Standard"
     */
    string getRuleName() override;

    /**
     * @brief Gets the rule notation
     * @return "B3S23" (Birth with 3, Survival with 2-3)
     */
    string getDescription() override;
};
