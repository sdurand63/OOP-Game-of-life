/**
 * @file rule.h
 * @brief Abstract base class for game rules in Conway's Game of Life
 * 
 * This header defines the Rule abstract class that serves as the base
 * for all rule implementations (Standard, EasyMode) in the Game of Life.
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
