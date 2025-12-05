/**
 * @file tests.h
 * @brief Test framework and utilities for the Game of Life
 * 
 * Provides a simple templated test class for unit testing the
 * various components of the Game of Life implementation.
 */

#pragma once
#include <iostream>
#include "../core/grid.h"
using namespace std; 

// Forward declarations
class Grid;
class Cell;

/**
 * @class Test
 * @brief Templated test class for unit testing
 * @tparam T The type being tested (used for type-specific assertions)
 * 
 * Provides static methods for assertions and test result tracking.
 * Maintains counters for passed and failed tests.
 */
template <typename T>
class Test{
public: 
    static int tests_reussis;  // Count of passed tests
    static int tests_rates;    // Count of failed tests
 
    /**
     * @brief Prints the result of a test
     * @param condition Whether the test passed
     * @param testName Name/description of the test
     */
    static void printResult(bool condition, const string& testName) {
        if (condition) {
            cout << "[OK]   " << testName << endl;
            tests_reussis++;
        } else {
            cout << "[FAIL] " << testName << endl;
            tests_rates++;
        }
    }

    /**
     * @brief Asserts that two values are equal
     * @param val1 First value to compare
     * @param val2 Second value to compare
     * @param testName Name/description of the test
     */
    static void ASSERT_EQ(T val1, T val2, string testName) {
        printResult((val1) == (val2), testName); 
    }

    /**
     * @brief Compares two grids for equality
     * @param g1 First grid to compare
     * @param g2 Second grid to compare
     * @return true if grids have same dimensions and all cells match
     * 
     * Compares both cell states and cell types (obstacle vs normal).
     */
    static bool compareGrid(Grid& g1, Grid& g2){
        // Check dimensions match
        if (g1.getHeight() != g2.getHeight() || g1.getWidth() != g2.getWidth()) {
            return false;
        }
        
        // Compare each cell
        for (int i = 0; i < g1.getHeight(); i++) {
            for (int j = 0; j < g1.getWidth(); j++) {
                Cell* c1 = g1.getCellGrid(i, j);
                Cell* c2 = g2.getCellGrid(i, j);
                
                // Check both state and type match
                if (c1->getState() != c2->getState() || 
                    c1->isObstacle() != c2->isObstacle()) {
                    return false;
                }
            }
        }
        return true;
    }

}; 

// Static member initialization for template class
template <typename T>
int Test<T>::tests_reussis = 0; 
template <typename T>
int Test<T>::tests_rates = 0; 