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

    class Game{
        - filepath : string
        - iterations : int
        - lastGrid : Cell***
        - lastHeight : int
        - lastWidth : int 
        - speed : int
        - pause : bool

        + Game()
        + ~Game()
        + getIteration() int
        + getFilepath() string
        + getLastGrid() Cell***
        + getLastHeight() int
        + getLastWidth() int
        + setPause(boo) void
        + addSpeed(int) void
        + getSpeed() int

        + run() void
        + reset() void
        + step() void

    }

    class Grid{
        - height : int
        - width : int 
        - grid : Cell***
        - rule : Rule*

        + Grid(string)
        + Grid(&Grid)
        + Grid(int, int)
        + ~Grid()


        + getGrid() Cell***
        + getCellGrid(int, int) Cell*
        + setGrid(Cell***) void
        + setCellGrid(int, int, int) void
        + getHeight() int
        + getWidth() int
        + getRule() Rule*
        + calculerGrid(Grid) void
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
        + ~Rule()
        + getName() string
        + getDescription() string
        + applyRule(int, bool)
    }

    class Save2File{
        - numberOfGenerations : int
        - hour : string

        + Save2File
        + saveToFile(Grid, const string&) void
        + DefineHour() void
    }

    class Console{
        - saver : Save2File

        + ShowandSave(Grid, const string&)
    }

    class GUI {
        - cellSize : int
        - gridWidth : int
        - gridHeight : int
        - gridDisplay : vector~vector~int~~
        - window : RenderWindow&
        - game : Game&
        - paused : bool
        - delayBetweenSteps : float
        
        + GUI(int, int, int, RenderWindow&, Game&)
        + initializeGrid(Grid&) void
        + renderGrid(RenderWindow&) void
        + handleEvents() void
        + togglePause() void
        + setSpeed(float) void
        + isPaused() bool
        + getDelayBetweenSteps() float
    }

    class Tests~T~ {
        - tests_reussis : int$
        - tests_rates : int$
        + printResult(bool, string) void$
        + ASSERT_EQ(T, T, string) void$
        + compareGrid(Grid&, Grid&) bool$
    }
    
    

    Cell <|-- NormalCell
    Cell <|-- Obstacle
    Grid o-- Cell
    Grid o-- Rule
    Game o-- Cell
    Rule <|-- Standard
    Rule <|-- EasyMode
    Console o-- Save2File
    Console <-- Grid
    Save2File <-- Grid
    GUI o-- Game
    GUI <-- Grid
    Tests <-- Grid
    Tests <-- Cell

```