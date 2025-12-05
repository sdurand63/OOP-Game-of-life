```mermaid
classDiagram

    class Cell{
        # cellState : bool

        + Cell(bool)

        + getState() bool
        + setState(bool) void
        + virtual isObstacle() bool
    }

    class NormalCell{
        + NormalCell(bool)
        + isObstacle() bool
    }

    class Obstacle{
        + Obstacle(bool)
        + isObstacle() bool
    }

    class Grid{
        - height : int
        - width : int 
        - grid : Cell***‎ 
        - rule : Rule*‎ 

        + Grid(string)
        + Grid(int, int)
        + Grid(&Grid)
        + ~Grid()


        + getGrid() Cell***‎ 
        + getCellGrid(int, int) Cell*‎ 
        + setGrid(Cell***‎ ) void
        + setCellGrid(int, int, int) void
        + getHeight() int
        + getWidth() int
        + getRule() Rule*‎ 
        + calculerGrid(Grid) void
    }


        + getGrid() Cell***
        + getCellGrid(int, int) Cell*
        + setGrid(Cell***) void
        + setCellGrid(int, int, bool) void
        + calculerGrid(Grid)
    }

    class Game{
        - filepath : string
        - iterations : int

        + Game()
        + getIterations() int
        + getFilepath() string
        + run() void
    }

```