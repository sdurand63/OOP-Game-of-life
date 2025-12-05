/**
 * @file rule.h
 * @brief Definition of game rules for Conway's Game of Life
 * 
 * This file contains the abstract Rule base class and concrete rule implementations:
 * - Standard: Classic Conway's Game of Life rules (B3/S23)
 * - EasyMode: Modified rules with more survival conditions (B3/S2345)
 */

#pragma once
#include<iostream>
using namespace std;

/**
 * @class Rule
 * @brief Abstract base class for defining game rules
 * 
 * Rules determine when cells should change state based on the number
 * of alive neighbors. Different rule sets create different cellular
 * automaton behaviors.
 */
class Rule{

public:
    /**
     * @brief Determines if a cell should change state
     * @param cpt Number of alive neighbors (0-8)
     * @param state Current state of the cell (true = alive)
     * @return true if the cell should change state, false otherwise
     * @note Pure virtual method - must be implemented by derived classes
     */
    virtual bool applyRule(int cpt, bool state) = 0;

    /**
     * @brief Gets the name of the rule
     * @return String containing the rule name
     */
    virtual string getRuleName() = 0;

    /**
     * @brief Gets the rule notation description
     * @return String in Birth/Survival notation (e.g., "B3S23")
     */
    virtual string getDescription() = 0;
};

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
    bool applyRule(int cpt, bool state) override {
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
    string getRuleName() override {
        return "Standard";
    }

    /**
     * @brief Gets the rule notation
     * @return "B3S23" (Birth with 3, Survival with 2-3)
     */
    string getDescription() override {
        return "B3S23";
    }
};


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
    bool applyRule(int cpt, bool state) override {
        if(state){
            // Alive cell: survives with 2-5 neighbors
            return (!(cpt == 2 || cpt == 3 || cpt ==4 || cpt ==5));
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
    string getRuleName() override {
        return "EasyMode";
    }

    /**
     * @brief Gets the rule notation
     * @return "B3S2345" (Birth with 3, Survival with 2-5)
     */
    string getDescription() override {
        return "B3S2345";
    }
};