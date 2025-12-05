//Test framework for the Game of Life
#pragma once
#include <iostream>
#include "../core/grid.h"
using namespace std; 

class Grid;
class Cell;


//Templated test class for unit testing
template <typename T>
class Test{
public: 
    static int tests_reussis;  // Passed tests count
    static int tests_rates;    // Failed tests count
 
    //Prints the result of a test
    static void printResult(bool condition, const string& testName) {
        if (condition) {
            cout << "[OK]   " << testName << endl;
            tests_reussis++;
        } else {
            cout << "[FAIL] " << testName << endl;
            tests_rates++;
        }
    }

    //Asserts that two values are equal
    static void ASSERT_EQ(T val1, T val2, string testName) {
        printResult((val1) == (val2), testName); 
    }

    //Compares two grids for equality (dimensions, states, types)
    static bool compareGrid(Grid& g1, Grid& g2){
        if (g1.getHeight() != g2.getHeight() || g1.getWidth() != g2.getWidth()) {
            return false;
        }
        
        for (int i = 0; i < g1.getHeight(); i++) {
            for (int j = 0; j < g1.getWidth(); j++) {
                Cell* c1 = g1.getCellGrid(i, j);
                Cell* c2 = g2.getCellGrid(i, j);
                
                if (c1->getState() != c2->getState() || 
                    c1->isObstacle() != c2->isObstacle()) {
                    return false;
                }
            }
        }
        return true;
    }

}; 

template <typename T>
int Test<T>::tests_reussis = 0; 
template <typename T>
int Test<T>::tests_rates = 0; 