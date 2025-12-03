#pragma once
#include "cell.h"

class Obstacle : public Cell {
public:
    Obstacle(bool s_i);

    bool isObstacle();
};
