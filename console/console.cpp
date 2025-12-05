/**
 * @file console.cpp
 * @brief Implementation of the Console class for text-based display
 */

#include "console.h"   
#include <sys/stat.h>  // For directory creation


/**
 * @brief Displays the grid in console and saves to file
 * 
 * Shows the current state of all cells using ASCII characters:
 * - 'O' for alive normal cells
 * - '-' for dead normal cells
 * - 'X' for alive obstacles
 * - '#' for dead obstacles
 * 
 * Also creates the output directory if it doesn't exist and
 * saves the grid state to a file.
 * 
 * @param grid Reference to the Grid to display
 * @param filepath Base path for the output file
 */
void Console::ShowandSave(Grid& grid, const std::string& filepath){
    // Create the output directory if it doesn't exist
        mkdir("output", 0777);
    
    int height = grid.getHeight();
    int width = grid.getWidth();
    
    // Print legend for cell symbols
    std::cout << "O for alive, - for dead, X for obstacle alive, # for obstacle dead" << std::endl;
    std::cout << "Current Grid State:" << std::endl;

    // Iterate through all cells and display appropriate symbol
    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++){
            if (!grid.getCellGrid(i,j)->isObstacle()) {
                // Normal cell
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    std::cout << "O "; // alive
                } else {
                    std::cout << "- "; // dead
                }
            }
            else {
                // Obstacle cell
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    std::cout << "X "; // Obstacle alive
                } else {
                    std::cout << "# "; // Obstacle dead
                }
            }
        }
        std::cout << std::endl;
    }

    // Save grid state to file
    saver.saveToFile(grid, filepath);
}