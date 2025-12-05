/**
 * @file files.h
 * @brief Declaration of the Save2file class for file output
 * 
 * Handles saving grid states to files with timestamp-based naming
 * to track the evolution of the simulation over time.
 */

#pragma once
#include <vector>
#include "../core/grid.h"
#include <string>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <fstream>




/**
 * @class Save2file
 * @brief Handles saving grid states to text files
 * 
 * Creates uniquely named output files for each generation using
 * timestamps and generation numbers to enable simulation replay.
 */
class Save2file {

    private:
        int numberOfGenerations;  // Counter for generation number
        std::string hour;         // Timestamp string for file naming

    public:
        /**
         * @brief Default constructor
         * 
         * Initializes generation counter to 0 and captures current timestamp.
         */
        Save2file(){
            numberOfGenerations = 0;
            DefineHour();
        };

        /**
         * @brief Saves the current grid state to a file
         * @param grid Reference to the Grid to save
         * @param filepath Base path for the output file
         */
        void saveToFile( Grid& grid, const std::string& filepath);

        /**
         * @brief Captures the current timestamp for file naming
         * 
         * Sets the 'hour' member variable to a formatted timestamp string
         * in the format: YYYYMMDD_HHMMSS
         */
        void DefineHour();

        std::string getHour();
};
