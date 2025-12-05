//Implementation of the Save2file class
#include "files.h"


//Captures the current timestamp for file naming
void Save2file::DefineHour(){
    // Get current hour
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm* parts = std::localtime(&now_c);

    // Format to string YYYYMMDD_HHMMSS
    std::ostringstream oss;
    oss << std::put_time(parts, "%Y%m%d_%H%M%S");
    hour = oss.str();
}


//Saves the current grid state to a text file
//Cell values: 0=dead, 1=alive, 2=obstacle dead, 3=obstacle alive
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
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    row.push_back(1);
                } else {
                    row.push_back(0);
                }
            }
            else {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    row.push_back(3);
                } else {
                    row.push_back(2);
                }
            }
        }
        gridasVector.push_back(row);
    }

    std::string fullFilePath = filepath + "" + hour + "_" + std::to_string(numberOfGenerations) + ".txt";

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

    numberOfGenerations++;
}

string Save2file::getHour() {return hour;}