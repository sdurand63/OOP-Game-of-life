#pragma once
#include <string>
#include <iostream>
#include "../core/grid.h"
#include "files.h"

class Console {
    private:
        Save2file saver;
    public:
        void ShowandSave (Grid& grid, const std::string& filepath);
};





