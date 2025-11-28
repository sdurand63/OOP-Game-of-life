#include <fstream>
#include <vector>
#include <string>
#include "cell.h"
#include "grid.h"

 
Grid::Grid(string filePath){
    int actualLine = 0;
    int actualCol = 0;
    char c;
    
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
            grid = new Cell**[height];
            for (int l = 0; l < height; ++l) {
                grid[l] = new Cell*[width];
                for (int c = 0; c < width; ++c) {
                    grid[l][c] = new NormalCell();
                }
            }
            
        }


        else {
            for (int i = 0; i < line.size(); i++){
                c = line[i];
                switch (c){
                    case '0':
                        break;
                    case '1':
                        grid[actualLine-1][actualCol]->setState(true); 
                        break;
                    case '2':
                        grid[actualLine-1][actualCol] = new Obstacle(false);
                        break;
                    case '3':
                        grid[actualLine-1][actualCol] = new Obstacle(true);
                        break;
                    default:
                        break;
                }
                actualCol += 1;
            }
            actualLine += 1;
            actualCol = 0;
        }
    }
}


Cell*** Grid::getGrid(){
    return grid;
}

Cell* Grid::getCellGrid(int x, int y){
    return grid[x][y];
}

void Grid::setGrid(Cell*** G){
    grid = G;
}

void Grid::setCellGrid(int x, int y,int newState){
    grid[x][y]->setState(newState);
}