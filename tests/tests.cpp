#include "tests.h"
#include "../core/grid.h"
#include "../core/cell.h"
#include "../core/game.h"
#include <iostream>
using namespace std;


int main() {
    {   
        // Tests methodes Cell
        cout << "===== Tests des methodes Cell =====" << endl;
        NormalCell cell1(false);
        Obstacle obstacle1(false);
        Test<bool>::ASSERT_EQ(cell1.isObstacle(), false, "Test NormalCell isObstacle()");
        Test<bool>::ASSERT_EQ(obstacle1.isObstacle(), true, "Test Obstacle isObstacle()");


        // Tests constructeurs Grid
        cout << "\n===== Tests des constructeurs Grid =====" << endl;
        Grid grid0("grid1test.txt");
        Grid grid1(4,5);
        grid1.setCellGrid(0, 0, true);
        grid1.setCellGrid(0, 1, true);
        grid1.setCellGrid(0, 2, true);
        grid1.setCellGrid(2,2, true);
        grid1.setCellGrid(1,4,2);
        
        Test<Cell***>::ASSERT_EQ(grid0.getGrid(), grid1.getGrid(), "Test Constructeur Grid() from file");

        Grid grid2(grid0);
        Test<Cell***>::ASSERT_EQ(grid1.getGrid(), grid2.getGrid(), "Test Constructeur Grid() copy");


        // Tests calculerGrid
        cout << "\n===== Tests calculerGrid =====" << endl;
        Grid grid3(grid0);
        grid3.setCellGrid(0,0,0);
        grid3.setCellGrid(0,2,0);
        grid3.setCellGrid(1,0,1);
        grid3.setCellGrid(1,1,1);
        grid3.setCellGrid(1,2,1);
        grid3.setCellGrid(2,2,0);
        grid3.setCellGrid(3,0,1);
        grid3.setCellGrid(3,1,1);
        grid3.setCellGrid(3,2,1);
        grid0.calculerGrid(grid2);
        Test<bool>::ASSERT_EQ(grid2.getGrid(),grid3.getGrid(), "Test calculerGrid()");

        // Test run
        
        
        
        // Tests Rule ?
        cout << "\n===== Tests des methodes Rule =====" << endl;
        Rule* rule = new Standard();
        Test<bool>::ASSERT_EQ(rule->applyRule(3, false), true, "Test Rule applyRule() naissance");
        Test<bool>::ASSERT_EQ(rule->applyRule(2, true), false, "Test Rule applyRule() survie");
        Test<bool>::ASSERT_EQ(rule->applyRule(4, true), true, "Test Rule applyRule() mort");

        // Summary
        cout << "\n===== Resultats =====" << endl;
        cout << "Tests OK    : " << Test<int>::tests_reussis << endl;
        cout << "Tests FAIL  : " << Test<int>::tests_rates << endl;

        if (Test<int>::tests_rates == 0)
            cout << "\n===> TESTS PASSES" << endl;
        else
            cout << "\n===> TESTS ECHOUES" << endl;


        return 0;
    }

    return 0;
}
    
