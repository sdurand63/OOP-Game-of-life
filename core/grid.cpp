#include <fstream>
#include <vector>
#include <iostream>
using namespace std;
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
            string linetext;
            string columntext;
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
            width = stoi(columntext);
            height = stoi(linetext);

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

void Grid::setCellGrid(int x, int y,bool newState){
    grid[x][y]->setState(newState);
}

int Grid::getHeight(){
    return height;
}

int Grid::getWidth(){
    return width;
}


void Grid::calculerGrid(Grid grid2){
    int cpt;
    bool state;
    for (int x=0 ; x<height ; x++){
        for (int y=0 ; x<width ; x++){
            if (getCellGrid(x,y)->isObstacle()){
                continue;
            }
            else {
                cpt=0;
                for (int i=-1 ; i<2 ; i++){
                    for (int j=-1 ; j<2 ; j++){
                        if (getCellGrid(x+i, y+j)->getState() == 1){
                            cpt++;
                        }
                    }
                }

                state = getCellGrid(x,y)->getState();
                if (state == 0 && cpt == 3){
                    grid2.setCellGrid(x, y,1);
                }
                else if (state == 1 && cpt != 2 && cpt !=3){
                    grid2.setCellGrid(x, y,0);
                }
                else {
                    continue;
                }
            }
        }
    }
   
}