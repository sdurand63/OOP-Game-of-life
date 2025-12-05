#include "tests.h"
#include "../core/grid.h"
#include "../core/cells/cell.h"
#include "../core/cells/obstacle.h"
#include "../core/cells/NormalCell.h"
#include "../core/rules/easymode.h"
#include "../core/rules/rule.h"
#include "../core/rules/standard.h"
#include "../console/files.h"
#include "../gui/gui.h"
#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;



int main() {
    cout << "\n===== Debut des tests =====\n" << endl;
    cout << "---------Precisions---------" << endl;
    cout << "Pour chaque creation de grid, remplir chaque règle avec la même valeur : soit toujours 1, soit toujours 2.\n" << endl;



    // ============== Tests methodes Cell =============
    cout << "----- Tests Cell -----" << endl;

    // Tests getters/setters Cell
    NormalCell cell1(false);
    Obstacle obstacle1(false);
    Test<bool>::ASSERT_EQ(cell1.getState(), false, "Test NormalCell getState()");
    Test<bool>::ASSERT_EQ(obstacle1.getState(), false, "Test Obstacle getState()");
    cell1.setState(true);
    obstacle1.setState(true);
    Test<bool>::ASSERT_EQ(cell1.getState(), true, "Test NormalCell setState()");
    Test<bool>::ASSERT_EQ(obstacle1.getState(), false, "Test Obstacle setState() should not change state");

    // Tests isObstacle()
    Test<bool>::ASSERT_EQ(cell1.isObstacle(), false, "Test NormalCell isObstacle()");
    Test<bool>::ASSERT_EQ(obstacle1.isObstacle(), true, "Test Obstacle isObstacle()");



    // ============== Tests methodes Rule =============
    cout << "\n----- Tests Rule -----" << endl;
    Standard standardRule;
    EasyMode easyModeRule;
    Test<bool>::ASSERT_EQ(standardRule.applyRule(2, true), false, "Test Standard Rule applyRule() alive with 2 neighbors");
    Test<bool>::ASSERT_EQ(standardRule.applyRule(3, false), true, "Test Standard Rule applyRule() birth with 3 neighbors");
    Test<bool>::ASSERT_EQ(easyModeRule.applyRule(5, true), false, "Test EasyMode Rule applyRule() alive with 5 neighbors");
    Test<bool>::ASSERT_EQ(easyModeRule.applyRule(3, false), true, "Test EasyMode Rule applyRule() birth with 3 neighbors");
    Test<string>::ASSERT_EQ(standardRule.getRuleName(), "Standard", "Test Standard Rule getRuleName()");
    Test<string>::ASSERT_EQ(standardRule.getDescription(), "B3S23", "Test Standard Rule getDescription()");
    Test<string>::ASSERT_EQ(easyModeRule.getRuleName(), "EasyMode", "Test EasyMode Rule getRuleName()");
    Test<string>::ASSERT_EQ(easyModeRule.getDescription(), "B3S2345", "Test EasyMode Rule getDescription()");


    // ============== Tests methodes Grid =============
    cout << "\n----- Tests Grid -----" << endl;

    // Tests constructeurs Grid
    Grid grid0("src/tests/grid1test.txt");
    Grid grid1(4,5);
    grid1.setCellGrid(0, 0, 1);
    grid1.setCellGrid(0, 1, 1);
    grid1.setCellGrid(0, 2, 1);
    grid1.setCellGrid(2, 2, 1);
    grid1.setCellGrid(1, 3, 2);
    
    bool test1 = Test<bool>::compareGrid(grid0, grid1);
    Test<bool>::ASSERT_EQ(test1, true, "Test Constructeur Grid() from file");

    Grid grid2(grid0);
    bool test2 = Test<bool>::compareGrid(grid1, grid2);
    Test<bool>::ASSERT_EQ(test2, true, "Test Constructeur Grid() copy");

    // Tests getters/setters Grid
    Test<int>::ASSERT_EQ(grid1.getHeight(), 4, "Test Grid getHeight()");
    Test<int>::ASSERT_EQ(grid1.getWidth(), 5, "Test Grid getWidth()");
    grid1.setCellGrid(3, 4, 1);
    Test<bool>::ASSERT_EQ(grid1.getCellGrid(3, 4)->getState(), 1, "Test Grid setCellGrid() and getCellGrid()");

    // Tests calculerGrid
    Grid grid3(grid0);
    grid3.setCellGrid(0, 0, 0);
    grid3.setCellGrid(0, 2, 0);
    grid3.setCellGrid(1, 2, 1);
    grid3.setCellGrid(2, 2, 0);
    grid3.setCellGrid(3, 2, 1);
    grid0.calculerGrid(&grid2);
    
    bool test3 = Test<bool>::compareGrid(grid2, grid3);
    Test<bool>::ASSERT_EQ(test3, true, "Test calculerGrid()");



    // ============== Tests methodes Files =============
    cout << "\n----- Tests Files -----" << endl;
    
    // Test DefineHout()
    Save2file file;
    file.DefineHour();
    string hour = file.getHour();
    std::time_t t = std::time(nullptr);
    std::tm* tm = std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y%m%d_%H%M%S");
    std::string expectedHour = oss.str();
    Test<string>::ASSERT_EQ(hour, expectedHour, "Test DefineHour()");

    // Test saveToFile()
    file.saveToFile(grid3, "");
    string filepath = "" + hour + "_0.txt";
    Grid grid4(filepath);
    bool test4 = Test<bool>::compareGrid(grid3, grid4);
    Test<bool>::ASSERT_EQ(test4, true, "Test saveToFile()");


    
    // ============== Tests methodes GUI =============
    cout << "\n----- Tests GUI -----" << endl;
    // Tests togglePause() et setSpeed()
    GUI gui(10, 2, 2, *(new sf::RenderWindow()) );

    gui.togglePause();
    Test<bool>::ASSERT_EQ(gui.isPaused(), true, "Test togglePause()");

    gui.setSpeed(1.0f);
    Test<float>::ASSERT_EQ(gui.getDelayBetweenSteps(), 1.0f, "Test setSpeed()");

    // Tests initializeGrid()
    Grid grid5(2,2);
    grid5.getCellGrid(1,0)->setState(1);
    gui.initializeGrid(grid5);
    Test<int>::ASSERT_EQ(gui.getGridDisplay()[0][1], 1, "Test initializeGrid()");   // on inverse x et y dans gridDisplay



    // ============== Summary =============
    int total_tests_reussis = Test<bool>::tests_reussis + Test<string>::tests_reussis + Test<int>::tests_reussis + Test<float>::tests_reussis;
    int total_tests_rates = Test<bool>::tests_rates + Test<string>::tests_rates + Test<int>::tests_rates + Test<float>::tests_rates;
    cout << "\n===== Resultats =====" << endl;
    cout << "Tests OK    : " << total_tests_reussis << " " << endl;
    cout << "Tests FAIL  : " << total_tests_rates << endl;

    if (total_tests_rates == 0)
        cout << "\n===> TOUS LES TESTS SONT PASSES" << endl;
    else
        cout << "\n===> CERTAINS TESTS ONT ECHOUE" << endl;

    return 0;
}