#include <fstream>
#include <vector>
#include <string>
#include "../core/cell.h"

void Parser(std::string filePath){
    int width, height; //a enlever
    int actualLine = 0;
    int actualCol = 0;
    char c;
    Cell*** grid = nullptr; // Pourquoi ici ? Pourquoi nullptr ? Reprendre PROSIT
    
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

        actualLine += 1; // pq tu incremente ici ?
        Cell*** grid = new Cell**[height]; // Pourquoi tu initialises pas direct Cell**[height][width] ? 
        for (int l = 0; l < height; ++l) {
            grid[l] = new Cell*[width];
            for (int c = 0; c < width; ++c) { // Et après tu laisse cette boucle pr initialiser tt a 0
                grid[l][c] = new Cell();
            }
        }
        
    }

    else {
        for (int i = 0; i < line.size(); i++){
            if (c == 1){
                grid[actualLine][actualCol]->setState(true);
                actualCol += 1;
            }
            else if (c == 0){
                actualCol += 1;
            }
        }
    }
actualLine += 1;
actualCol = 0;
        }

}


