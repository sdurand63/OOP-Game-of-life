#include <fstream>
#include <vector>
#include <iostream>
using namespace std;
#include "cell.h"
#include "grid.h"
#include "rule.h"

 
Grid::Grid(string filePath){
    int currentLine = 0;
    int currentCol = 0;
    char c;
    
    std::ifstream file(filePath);
    std::string line;


    while (std::getline(file, line)){

        if (currentLine == 0) {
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

            currentLine += 1;
            grid = new Cell**[height];
            for (int l = 0; l < height; ++l) {
                grid[l] = new Cell*[width];
                for (int c = 0; c < width; ++c) {
                    grid[l][c] = new NormalCell(0);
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
                        grid[currentLine-1][currentCol]->setState(1); 
                        break;
                    case '2':
                        delete grid[currentLine-1][currentCol];
                        grid[currentLine-1][currentCol] = new Obstacle(0);
                        break;
                    case '3':
                        delete grid[currentLine-1][currentCol];
                        grid[currentLine-1][currentCol] = new Obstacle(1);
                        break;
                    default:
                        continue;
                }
                currentCol += 1;
            }
            currentLine += 1;
            currentCol = 0;
        }
    }
    cout << "Grille chargee avec succes !" << endl;

    cout << "Avec quelle regle voulez-vous jouer ?" << endl;
    cout << "1. Classique - 2. EasyMode : ";
    int ruleChoice;
    cin >> ruleChoice;
    switch (ruleChoice){
        case 1:
            rule = new Standard();
            break;
        case 2:
            rule = new EasyMode();
            break;
        default:
            rule = new Standard();
            break;
    }
    cout <<endl;
}

Grid::Grid(int h, int w){
    height = h;
    width = w;
    grid = new Cell**[height];
    for (int l = 0; l < height; ++l) {
        grid[l] = new Cell*[width];
        for (int c = 0; c < width; ++c) {
            grid[l][c] = new NormalCell(0);
        }
    }
    cout << "Grille chargee avec succes !" << endl;

    cout << "Avec quelle regle voulez-vous jouer ?" << endl;
    cout << "1. Classique - 2. EasyMode : ";
    int ruleChoice;
    cin >> ruleChoice;
    switch (ruleChoice){
        case 1:
            rule = new Standard();
            break;
        case 2:
            rule = new EasyMode();
            break;
        default:
            rule = new Standard();
            break;
    }
    cout <<endl;
}

Grid::Grid(Grid& other){
    height = other.getHeight();
    width = other.getWidth();
    rule = other.getRule()->clone();
    grid = new Cell**[height];
    for (int l = 0; l < height; ++l) {
        grid[l] = new Cell*[width];
        for (int c = 0; c < width; ++c) {
            Cell* otherCell = other.getCellGrid(l, c);
            if (otherCell->isObstacle()){
                grid[l][c] = new Obstacle(otherCell->getState());
            }
            else {
                grid[l][c] = new NormalCell(otherCell->getState());
            }
        }
    }
}

Grid& Grid::operator=(Grid& other){
    if (this == &other) {
        return *this;
    }
    
    // Free existing resources
    for (int l = 0; l < height; ++l) {
        for (int c = 0; c < width; ++c) {
            delete grid[l][c];
        }
        delete[] grid[l];
    }
    delete[] grid;
    delete rule;
    
    // Copy from other
    height = other.getHeight();
    width = other.getWidth();
    rule = other.getRule()->clone();
    grid = new Cell**[height];
    for (int l = 0; l < height; ++l) {
        grid[l] = new Cell*[width];
        for (int c = 0; c < width; ++c) {
            Cell* otherCell = other.getCellGrid(l, c);
            if (otherCell->isObstacle()){
                grid[l][c] = new Obstacle(otherCell->getState());
            }
            else {
                grid[l][c] = new NormalCell(otherCell->getState());
            }
        }
    }
    return *this;
}

Grid::~Grid(){
    for (int l = 0; l < height; ++l) {
        for (int c = 0; c < width; ++c) {
            delete grid[l][c];
        }
        delete[] grid[l];
    }
    delete[] grid;
    delete rule;
}

Cell*** Grid::getGrid(){
    return grid;
}

Cell* Grid::getCellGrid(int line, int col){
    return grid[line][col];
}

void Grid::setGrid(Cell*** G){
    grid = G;
}

void Grid::setCellGrid(int x, int y,int newState){
    if (newState == 2 || newState == 3){
        delete grid[x][y];
        grid[x][y] = new Obstacle(newState - 2);
    }
    else {
        grid[x][y]->setState(newState);
    }
}

int Grid::getHeight(){
    return height;
}

int Grid::getWidth(){
    return width;
}

Rule* Grid::getRule(){
    return rule;
}


void Grid::calculerGrid(Grid* grid2){
    int cpt;
    bool state;
    int line, col;
    for (int line=0 ; line<height ; line++){
        for (int col=0 ; col<width ; col++){
            if (getCellGrid(line,col)->isObstacle()){
                continue;
            }
            else {
                cpt=0;
                for (int i=-1 ; i<2 ; i++){
                    for (int j=-1 ; j<2 ; j++){
                        if (i==0 && j==0){
                            continue;
                        }
                        int x = (line + i + height) % height;
                        int y = (col + j + width) % width;
                        if (getCellGrid(x,y)->getState() == 1) cpt++;
                    }
                }
                state = getCellGrid(line,col)->getState();
                if (rule->applyRule(cpt, state)){
                    grid2->setCellGrid(line,col, !state);
                }
                else {
                    continue;
                }
            }
        }
    }

}

