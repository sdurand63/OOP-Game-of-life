```mermaid
sequenceDiagram
    actor User
    participant Main
    participant File as ifstream
    participant Console
    participant GUI
    participant Grid
    participant Window as RenderWindow

    User->>Main: Lance le programme
    Main->>User: "Bienvenue dans le jeu de la vie !"
    
    loop Validation fichier
        User->>Main: Saisit chemin fichier
        Main->>File: Ouvre fichier
        alt Fichier invalide
            File-->>Main: Erreur
            Main->>User: "Erreur : filepath invalide"
        else Fichier valide
            File-->>Main: OK
        end
    end
    
    Main->>User: "Choisissez le mode (1=Console, 2=Graphique)"
    User->>Main: Saisit choix mode
    
    alt Mode Console (1)
        User->>Main: Saisit nombre d'itérations
        Main->>Grid: new Grid(filepath)
        Main->>Grid: new Grid(*grid) [gridNext]
        Main->>Console: new Console()
        
        loop Pour chaque itération
            Main->>Console: ShowandSave(*grid, "output/grid_")
            Console-->>Main: Affichage + sauvegarde
            Main->>Grid: calculerGrid(gridNext)
            Grid-->>Main: Grille mise à jour
            Main->>User: "Appuyez sur Entrée..."
            User->>Main: Entrée
        end
        
        Main->>User: "Simulation terminée !"
        Main->>Grid: delete grid, gridNext
        
    else Mode Graphique (2)
        Main->>Grid: new Grid(filepath)
        Main->>Grid: new Grid(*grid) [gridNext]
        Main->>Window: new RenderWindow()
        Main->>GUI: new GUI()
        Main->>GUI: initializeGrid(*grid)
        Main->>User: Affiche contrôles
        
        loop Tant que fenêtre ouverte
            Main->>GUI: handleEvents()
            GUI-->>Main: Événements traités
            
            alt Step manuel demandé
                Main->>Grid: calculerGrid(gridNext)
                Grid-->>Main: Grille mise à jour
                Main->>GUI: initializeGrid(*grid)
            else Pas en pause ET délai écoulé
                Main->>Grid: calculerGrid(gridNext)
                Grid-->>Main: Grille mise à jour
                Main->>GUI: initializeGrid(*grid)
            end
            
            Main->>GUI: renderGrid(window)
            GUI->>Window: Affiche grille
        end
        
        Main->>Grid: delete grid, gridNext
    end
    
    Main->>User: Fin du programme

```