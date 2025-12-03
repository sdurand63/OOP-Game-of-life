#include "tests.h"
#include "../core/grid.h"
#include <iostream>
using namespace std;


int main() {
    // Test constructeur Grid
    {
        Grid grid1("grid1test.txt");
        grid0.setCellGrid(2, 2, true);
        grid1.getCellGrid(2, 2)->getState();
        
        Test<Cell***>::ASSERT_EQ(grid0.getGrid(), grid1.getGrid(), "Test Constructeur Grid from file");
    }

    return 0;
}
    
