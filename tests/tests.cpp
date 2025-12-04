#include "tests.h"
#include "../core/grid.h"
#include <iostream>
using namespace std;

bool comparerGrid(Grid& g1, Grid& g2) {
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

int main() {
    // Tests methodes Cell
    NormalCell cell1(false);
    Obstacle obstacle1(false);
    Test<bool>::ASSERT_EQ(cell1.isObstacle(), false, "Test NormalCell isObstacle()");
    Test<bool>::ASSERT_EQ(obstacle1.isObstacle(), true, "Test Obstacle isObstacle()");

    // Tests constructeurs Grid
    Grid grid0("grid1test.txt");
    Grid grid1(4,5);
    grid1.setCellGrid(0, 0, 1);
    grid1.setCellGrid(0, 1, 1);
    grid1.setCellGrid(0, 2, 1);
    grid1.setCellGrid(2, 2, 1);
    grid1.setCellGrid(1, 3, 2);
    
    bool test1 = comparerGrid(grid0, grid1);
    Test<bool>::ASSERT_EQ(test1, true, "Test Constructeur Grid() from file");

    Grid grid2(grid0);
    bool test2 = comparerGrid(grid1, grid2);
    Test<bool>::ASSERT_EQ(test2, true, "Test Constructeur Grid() copy");

    // Tests calculerGrid
    Grid grid3(grid0);
    grid3.setCellGrid(0, 0, 0);
    grid3.setCellGrid(0, 2, 0);
    grid3.setCellGrid(1, 2, 1);
    grid3.setCellGrid(2, 2, 0);
    grid3.setCellGrid(3, 2, 1);
    grid0.calculerGrid(&grid2);
    
    bool test3 = comparerGrid(grid2, grid3);
    Test<bool>::ASSERT_EQ(test3, true, "Test calculerGrid()");

    // Summary
    cout << "\n===== Resultats =====" << endl;
    cout << "Tests OK    : " << Test<bool>::tests_reussis << endl;
    cout << "Tests FAIL  : " << Test<bool>::tests_rates << endl;

    if (Test<bool>::tests_rates == 0)
        cout << "\n===> TOUS LES TESTS PASSES" << endl;
    else
        cout << "\n===> CERTAINS TESTS ONT ECHOUE" << endl;

    return 0;
}