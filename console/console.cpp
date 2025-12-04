#include "console.h"   
#include <sys/stat.h>  // Pour mkdir

#ifdef _WIN32
#include <direct.h>
#endif

void Console::ShowandSave(Grid grid, const std::string& filepath){
    // Créer le dossier output s'il n'existe pas
    #ifdef _WIN32
        _mkdir("output");
    #else
        mkdir("output", 0777);
    #endif
    
    int height = grid.getHeight();
    int width = grid.getWidth();
    std::cout << "O for alive, - for dead, X for obstacle alive, # for obstacle dead" << std::endl;
    std::cout << "Current Grid State:" << std::endl;

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++){
            if (!grid.getCellGrid(i,j)->isObstacle()) {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    std::cout << "O "; // alive
                } else {
                    std::cout << "- "; // dead
                }
            }
            else {
                if (grid.getCellGrid(i,j)->getState() == 1) {
                    std::cout << "X "; // Obstacle alive
                } else {
                    std::cout << "# "; // Obstacle dead
                }
            }
        }
        std::cout << std::endl;
    }

    saver.saveToFile(grid, filepath);
}