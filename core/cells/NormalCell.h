#pragma once
#include "cell.h"

class NormalCell : public Cell {
public:
    NormalCell();

    bool isObstacle();
};
