```mermaid
classDiagram
    Cell <|-- NormalCell
    Cell <|-- Obstacle
    Grid o-- Cell

    class Cell{
        # bool cellState
        
    }
    class NormalCell{

    }
    class Obstacle{

    }
    class Grid{

    }

```