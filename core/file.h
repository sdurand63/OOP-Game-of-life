#include <fstream>
#include <vector>
#include <string>
#include "cell.h"
#include "grid.h"
//Obstacle non géré pour l'instant


Grid Parser(std::string filePath){
    int width, height;
    int actualLine = 0;
    int actualCol = 0;
    char c;
    Cell*** grid0 = nullptr;
    
    std::ifstream file(filePath);
    std::string line;


        while (std::getline(file, line)){

        if (actualLine == 0) {
            std::string linetext;
            std::string columntext;
            bool readingline = true;
            for (int i = 0; i < line.size(); i++){
                char c = line[i];
                if (c == ' '){
                    readingline = false;
                }
                else {
                    if (readingline){
                        linetext += c;
                    }
                    else {
                        columntext += c;
                    }
                }
            }
            width = std::stoi(columntext);
            height = std::stoi(linetext);

            actualLine += 1;
            grid0 = new Cell**[height];
            for (int l = 0; l < height; ++l) {
                grid0[l] = new Cell*[width];
                for (int c = 0; c < width; ++c) {
                    grid0[l][c] = new Cell();
                }
            }
            
        }


        else {
        for (int i = 0; i < line.size(); i++){
            c = line[i];
            if (c == '1'){  //Cell alive
                grid0[actualLine-1][actualCol]->setState(true); 
                actualCol += 1;
            }
            else if (c == '0'){ //Cell dead
                actualCol += 1;
            }
    }
    actualLine += 1;
    actualCol = 0;
}
        }
    Grid OriginalGrid(height, width, grid0);
    return OriginalGrid;
}


