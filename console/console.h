/**
 * @file console.h
 * @brief Declaration of the Console class for text-based display
 * 
 * The Console class handles displaying the grid state in the terminal
 * and saving it to files for each generation.
 */

#pragma once
#include <string>
#include <iostream>
#include "../core/grid.h"
#include "files.h"

/**
 * @class Console
 * @brief Handles console output and file saving for the Game of Life
 * 
 * Provides functionality to display the current grid state in the terminal
 * using ASCII characters and save the state to output files.
 */
class Console {
    private:
        Save2file saver;  // File saver for persisting grid states
    public:
        /**
         * @brief Displays the grid in console and saves to file
         * @param grid Reference to the Grid to display
         * @param filepath Base path for the output file
         */
        void ShowandSave (Grid& grid, const std::string& filepath);
};
