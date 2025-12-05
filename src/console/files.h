//Save2file class for file output
#pragma once
#include <vector>
#include "../core/grid.h"
#include <string>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <fstream>


//Handles saving grid states to text files
//Uses timestamp and generation number for unique file naming
class Save2file {

    private:
        int numberOfGenerations;  // Generation counter
        std::string hour;         // Timestamp for file naming

    public:
        //Default constructor - initializes counter and captures timestamp
        Save2file(){
            numberOfGenerations = 0;
            DefineHour();
        };

        //Saves the current grid state to a file
        void saveToFile( Grid& grid, const std::string& filepath);

        //Captures the current timestamp (format: YYYYMMDD_HHMMSS)
        void DefineHour();

        string getHour();
};
