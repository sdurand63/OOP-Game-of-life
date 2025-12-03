#include "cell.h"
#include "grid.h"
#include "game.h"
#include <iostream>
using namespace std;


int main(){
    
    cout << "Bienvenue dans le jeu de la vie !" << endl;
    Game Game1();

    Game1.run();
    
    return 0;
}