#pragma once
#include <vector>
#include "../core/grid.h"
#include <string>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <fstream>





class Save2file {

    private:
        int numberOfGenerations;
        std::string hour;

    public:
        Save2file(){
            numberOfGenerations = 0;
            DefineHour();
        };
        
        std::string getHour() {
            return hour;
        }

        void saveToFile( Grid grid, const std::string& filepath);
        void DefineHour();
};