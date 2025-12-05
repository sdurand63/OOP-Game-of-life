//Implementation of the Console class
#include "console.h"   
#include <sys/stat.h>


//Displays the grid in console and saves to file
//Symbols: O=alive, -=dead, X=obstacle alive, #=obstacle dead
void Console::ShowandSave(Grid& grid, const std::string& filepath){
    mkdir("output", 0777);
    
    int height = grid.getHeight();
    int width = grid.getWidth();
    
    std::cout << "O for alive, - for dead, X for obstacle alive, # for obstacle dead" << std::endl;
    std::cout << "Current Grid State:" << std::endl;

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++){
            if (!grid.getCellGrid(i,j)->isObstacle()) {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    std::cout << "O ";
                } else {
                    std::cout << "- ";
                }
            }
            else {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    std::cout << "X ";
                } else {
                    std::cout << "# ";
                }
            }
        }
        std::cout << std::endl;
    }

    saver.saveToFile(grid, filepath);
}