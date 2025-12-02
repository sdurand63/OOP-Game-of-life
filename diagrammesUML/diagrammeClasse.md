```mermaid
classDiagram
    Cell <|-- NormalCell
    Cell <|-- Obstacle
    Grid o-- Cell

    class Cell{
        # cellState : bool

        + Cell(bool)

        + getState() bool
        + setState(bool) void
        + virtual isObstacle() bool
    }

    class NormalCell{
        + NormalCell()
        + isObstacle() bool
    }

    class Obstacle{
        + Obstacle()
        + isObstacle() bool
    }

    class Grid{
        - height : int
        - width : int 
        - grid : Cell***

        + Grid(string)
        + Grid(Grid)

        + getGrid() Cell***
        + getCellGrid(int, int) : Cell*
        + setGrid(Cell***) : void
        + setCellGrid(int, int, bool) : void
        + calculerGrid(Grid)
    }

    class Game{
        - filepath : string
        - iterations : int

        + Game()
        + getIteration() : int
        + getFilepath() : string
        + run() : void
    }

    class Rule{
        
    }

```