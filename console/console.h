//Console class for text-based display
#pragma once
#include <string>
#include <iostream>
#include "../core/grid.h"
#include "files.h"


//Handles console output and file saving for the Game of Life
class Console {
    private:
        Save2file saver;  // File saver for persisting grid states
    public:
        //Displays the grid in console and saves to file
        void ShowandSave (Grid& grid, const std::string& filepath);
};
