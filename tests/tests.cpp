/**
 * @file tests.cpp
 * @brief Unit tests for the Game of Life implementation
 * 
 * Contains comprehensive tests for Cell, Rule, and Grid classes
 * to verify correct behavior of the game mechanics.
 */

#include "tests.h"
#include "../core/grid.h"
#include "../core/cells/cell.h"
#include "../core/cells/NormalCell.h"
#include "../core/cells/obstacle.h"
#include "../core/rules/rule.h"
#include "../core/rules/standard.h"
#include "../core/rules/easymode.h"
#include <iostream>
using namespace std;


/**
 * @brief Main test runner for the Game of Life
 * 
 * Executes all unit tests and reports results.
 * Tests cover:
 * - Cell state management and obstacle behavior
 * - Rule application for Standard and EasyMode
 * - Grid construction, copying, and generation calculation
 * 
 * @return 0 on completion
 */
int main() {
    cout << "===== Starting tests =====\n" << endl;


    // ===== Cell Tests =====
    cout << "----- Cell Tests -----" << endl;

    // Test getters/setters for Cell types
    NormalCell cell1(false);
    Obstacle obstacle1(false);
    Test<bool>::ASSERT_EQ(cell1.getState(), false, "Test NormalCell getState()");
    Test<bool>::ASSERT_EQ(obstacle1.getState(), false, "Test Obstacle getState()");
    
    // Test state modification - obstacles should not change
    cell1.setState(true);
    obstacle1.setState(true);
    Test<bool>::ASSERT_EQ(cell1.getState(), true, "Test NormalCell setState()");
    Test<bool>::ASSERT_EQ(obstacle1.getState(), false, "Test Obstacle setState() should not change state");

    // Test isObstacle() method for both cell types
    Test<bool>::ASSERT_EQ(cell1.isObstacle(), false, "Test NormalCell isObstacle()");
    Test<bool>::ASSERT_EQ(obstacle1.isObstacle(), true, "Test Obstacle isObstacle()");

    // ===== Rule Tests =====
    cout << "\n----- Rule Tests -----" << endl;
    Standard standardRule;
    EasyMode easyModeRule;
    
    // Test Standard rule (B3/S23)
    Test<bool>::ASSERT_EQ(standardRule.applyRule(2, true), false, "Test Standard Rule applyRule() alive with 2 neighbors");
    Test<bool>::ASSERT_EQ(standardRule.applyRule(3, false), true, "Test Standard Rule applyRule() birth with 3 neighbors");
    
    // Test EasyMode rule (B3/S2345)
    Test<bool>::ASSERT_EQ(easyModeRule.applyRule(5, true), false, "Test EasyMode Rule applyRule() alive with 5 neighbors");
    Test<bool>::ASSERT_EQ(easyModeRule.applyRule(3, false), true, "Test EasyMode Rule applyRule() birth with 3 neighbors");
    
    // Test rule metadata
    Test<string>::ASSERT_EQ(standardRule.getRuleName(), "Standard", "Test Standard Rule getRuleName()");
    Test<string>::ASSERT_EQ(standardRule.getDescription(), "B3S23", "Test Standard Rule getDescription()");
    Test<string>::ASSERT_EQ(easyModeRule.getRuleName(), "EasyMode", "Test EasyMode Rule getRuleName()");
    Test<string>::ASSERT_EQ(easyModeRule.getDescription(), "B3S2345", "Test EasyMode Rule getDescription()");

    // ===== Grid Tests =====
    cout << "\n----- Grid Tests -----" << endl;

    // Test file-based grid constructor
    Grid grid0("grid1test.txt");
    Grid grid1(4,5);
    
    // Set up expected grid state manually
    grid1.setCellGrid(0, 0, 1);  // Alive cell
    grid1.setCellGrid(0, 1, 1);  // Alive cell
    grid1.setCellGrid(0, 2, 1);  // Alive cell
    grid1.setCellGrid(2, 2, 1);  // Alive cell
    grid1.setCellGrid(1, 3, 2);  // Dead obstacle
    
    // Compare file-loaded grid with manually created grid
    bool test1 = Test<bool>::compareGrid(grid0, grid1);
    Test<bool>::ASSERT_EQ(test1, true, "Test Constructor Grid() from file");

    // Test copy constructor
    Grid grid2(grid0);
    bool test2 = Test<bool>::compareGrid(grid1, grid2);
    Test<bool>::ASSERT_EQ(test2, true, "Test Constructor Grid() copy");

    // Test dimension getters
    Test<int>::ASSERT_EQ(grid1.getHeight(), 4, "Test Grid getHeight()");
    Test<int>::ASSERT_EQ(grid1.getWidth(), 5, "Test Grid getWidth()");
    
    // Test cell modification
    grid1.setCellGrid(3, 4, 1);
    Test<bool>::ASSERT_EQ(grid1.getCellGrid(3, 4)->getState(), 1, "Test Grid setCellGrid() and getCellGrid()");

    // Test next generation calculation
    Grid grid3(grid0);
    // Set up expected next generation state
    grid3.setCellGrid(0, 0, 0);
    grid3.setCellGrid(0, 2, 0);
    grid3.setCellGrid(1, 2, 1);
    grid3.setCellGrid(2, 2, 0);
    grid3.setCellGrid(3, 2, 1);
    
    // Calculate next generation from grid0 into grid2
    grid0.calculerGrid(&grid2);
    
    // Compare calculated result with expected result
    bool test3 = Test<bool>::compareGrid(grid2, grid3);
    Test<bool>::ASSERT_EQ(test3, true, "Test calculerGrid()");

    // ===== Game Tests (placeholder) =====
    cout << "\n----- Game Tests -----" << endl;
    

    // ===== Results Summary =====
    cout << "\n===== Results =====" << endl;
    cout << "Tests OK    : " << Test<bool>::tests_reussis + Test<string>::tests_reussis << " " << endl;
    cout << "Tests FAIL  : " << Test<bool>::tests_rates + Test<string>::tests_rates << endl;

    if (Test<bool>::tests_rates + Test<string>::tests_rates == 0)
        cout << "\n===> ALL TESTS PASSED" << endl;
    else
        cout << "\n===> SOME TESTS FAILED" << endl;

    return 0;
}