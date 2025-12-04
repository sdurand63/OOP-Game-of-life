#include "files.h"

void Save2file::DefineHour(){
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm* parts = std::localtime(&now_c);

    std::ostringstream oss;
    oss << std::put_time(parts, "%Y%m%d_%H%M%S");
    hour = oss.str();
}



void Save2file::saveToFile( Grid grid, const std::string& filepath){
    vector<vector<short>> gridasVector;
    int height = grid.getHeight();
    int width = grid.getWidth();
    short state;
    // Cell*** gridasCell = grid.getGrid(); // Unused
    for (int i = 0; i < height; i++){
        vector<short> row;
        for (int j = 0; j < width; j++){
            if (!grid.getCellGrid(i,j)->isObstacle()) {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    row.push_back(1); // alive
                } else {
                    row.push_back(0); // dead
                }
            }
            else {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    row.push_back(3); // Obstacle alive
                } else {
                    row.push_back(2); // Obstacle dead
                }
            }
        }
        gridasVector.push_back(row);
    }


    std::string fullFilePath = filepath + "" + hour + "_" + std::to_string(numberOfGenerations) + ".txt";

    std::ofstream outFile(fullFilePath);
    if (outFile.is_open()){
        outFile << height << " " << width << "\n";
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