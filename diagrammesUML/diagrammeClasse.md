```mermaid
classDiagram
    Cell <|-- NormalCell
    Cell <|-- Obstacle
    Grid o-- Cell
    Grid o-- Rule
    Game o-- Grid
    Rule <|-- Standard
    Rule <|-- EasyMode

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
        - rule : Rule*

        + Grid(string)
        + Grid(Grid)

        + getGrid() Cell***
        + getCellGrid(int, int) Cell*
        + setGrid(Cell***) void
        + setCellGrid(int, int, bool) void
        + calculerGrid(Grid) void
    }

    class Game{
        - filepath : string
        - iterations : int
        - lastGrid : Cell***

        + Game()
        + getIteration() int
        + getFilepath() string
        + run() void
    }

    class Rule{
        + virtual getName() string
        + virtual getDescription() string
        + virtual applyRule(int, bool) bool
    }

    class Standard{
        + getName() string
        + getDescription() string
        + applyRule(int, bool)
    }

    class EasyMode{
        + getName() string
        + getDescription() string
        + applyRule(int, bool)
    }

    class Files{
        
    }

```