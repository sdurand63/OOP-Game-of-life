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


    class Rule{
        + virtual applyRule(int, bool) bool
        + virtual getRuleName() string
        + virtual getDescription() string
    }

    class Standard{
        + applyRule(int, bool)
        + getName() string
        + getDescription() string
    }

    class EasyMode{
        + applyRule(int, bool)        
        + getName() string
        + getDescription() string
    }

    class Save2File{
        - numberOfGenerations : int
        - hour : string

        + Save2File
        + saveToFile(Grid&, const string&) void
        + DefineHour() void
        + getHour() string
    }

    class Console{
        - saver : Save2File

        + ShowandSave(Grid&, const string&)
    }

    class GUI {
        - cellSize : int
        - gridWidth : int
        - gridHeight : int
        - gridDisplay : vector~vector~int~~
        - window : RenderWindow&
        - paused : bool
        - delayBetweenSteps : float
        - shouldStep : bool
        
        + GUI(int, int, int, RenderWindow&)
        + initializeGrid(Grid&) void
        + renderGrid(RenderWindow&) void
        + handleEvents() void
        + togglePause() void
        + setSpeed(float) void
        + isPaused() bool
        + getDelayBetweenSteps() float
        + stepRequested() bool
        + clearFlag() void
        + getGridDisplay() vector~vector~int~~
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
    Rule <|-- Standard
    Rule <|-- EasyMode
    Grid o-- Cell
    Grid o-- Rule
    Console o-- Save2File
    Console <-- Grid
    Save2File <-- Grid
    GUI <-- Grid
    Tests <-- Grid
    Tests <-- Cell

```