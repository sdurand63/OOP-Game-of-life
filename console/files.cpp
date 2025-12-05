/**
 * @file files.cpp
 * @brief Implementation of the Save2file class for file output
 */

#include "files.h"

/**
 * @brief Captures the current timestamp for file naming
 * 
 * Gets the current system time and formats it as a string
 * in the format: YYYYMMDD_HHMMSS for unique file naming.
 */
void Save2file::DefineHour(){
    // Get current system time
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm* parts = std::localtime(&now_c);

    // Format timestamp as string
    std::ostringstream oss;
    oss << std::put_time(parts, "%Y%m%d_%H%M%S");
    hour = oss.str();
}


/**
 * @brief Saves the current grid state to a text file
 * 
 * Converts the grid to a numeric format and writes to a file.
 * File naming includes timestamp and generation number for uniqueness.
 * 
 * Cell values in output file:
 * - 0: Dead normal cell
 * - 1: Alive normal cell
 * - 2: Dead obstacle
 * - 3: Alive obstacle
 * 
 * @param grid Reference to the Grid to save
 * @param filepath Base path for the output file
 */
void Save2file::saveToFile( Grid& grid, const std::string& filepath){
    vector<vector<short>> gridasVector;
    int height = grid.getHeight();
    int width = grid.getWidth();
    short state;
    
    // Convert grid cells to numeric values
    for (int i = 0; i < height; i++){
        vector<short> row;
        for (int j = 0; j < width; j++){
            if (!grid.getCellGrid(i,j)->isObstacle()) {
                // Normal cell
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    row.push_back(1); // alive
                } else {
                    row.push_back(0); // dead
                }
            }
            else {
                // Obstacle cell
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    row.push_back(3); // Obstacle alive
                } else {
                    row.push_back(2); // Obstacle dead
                }
            }
        }
        gridasVector.push_back(row);
    }


    // Build full file path with timestamp and generation number
    std::string fullFilePath = filepath + "" + hour + "_" + std::to_string(numberOfGenerations) + ".txt";

    // Write grid data to file
    std::ofstream outFile(fullFilePath);
    if (outFile.is_open()){
        outFile << height << " " << width << endl;
        for (const std::vector<short>& row : gridasVector){
            for (const short& cellState : row){
                outFile << cellState << " ";
            }
            outFile << "\n";
        }
        outFile.close();
    }

    // Increment generation counter for next save
    numberOfGenerations++;
}

string Save2file::getHour() {return hour;}