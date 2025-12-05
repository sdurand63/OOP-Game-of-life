```mermaid
flowchart TD
    Start([Début]) --> Welcome[Afficher message bienvenue]
    Welcome --> AskFilepath[Demande du chemin <br/>  du fichier]
    AskFilepath --> AskFile{Fichier valide ?}
    AskFile -->|Non| ErrorFile[Afficher erreur fichier]
    ErrorFile --> AskFile
    AskFile -->|Oui| AskMode[Demander choix mode <br/> affichage]
    
    AskMode --> ValidateMode{Mode valide<br/>1 ou 2 ?}
    ValidateMode -->|Non| ErrorMode[Afficher erreur choix]
    ErrorMode --> ValidateMode
    ValidateMode -->|Oui| CheckMode{Mode = 1<br/>Console ?}
    
    CheckMode -->|Oui| ModeConsole[Mode Console]
    ModeConsole --> AskIter[Demander nombre itérations]
    AskIter --> CreateGridC[Créer grid et gridNext]
    CreateGridC --> LoopConsole{i < iterations ?}
    LoopConsole -->|Oui| ShowSave[Afficher et <br/> sauvegarder grille]
    ShowSave --> CalcC[Calculer prochaine <br/> génération]
    CalcC --> SwapC[Échanger grid et gridNext]
    SwapC --> PauseC[Attendre touche Entrée]
    PauseC --> IncrC[i++]
    IncrC --> LoopConsole
    LoopConsole -->|Non| EndConsole[Afficher fin simulation]
    EndConsole --> CleanC[Libérer mémoire]
    CleanC ----> End([Fin])
    
    CheckMode -->|Non| ModeGraphique[Mode Graphique]
    ModeGraphique --> CreateGridG[Créer grid et gridNext]
    CreateGridG --> CreateWindow[Créer fenêtre SFML]
    CreateWindow --> InitGUI[Initialiser GUI]
    InitGUI --> ShowControls[Afficher contrôles]
    ShowControls --> LoopWindow{Fenêtre ouverte ?}
    
    LoopWindow -->|Oui| HandleEvents[Gérer événements clavier]
    HandleEvents --> CheckStep{Step manuel<br/>demandé ?}
    CheckStep -->|Oui| CalcStep[Calculer génération]
    CalcStep --> SwapStep[Échanger grilles]
    SwapStep --> UpdateStep[Mettre à jour affichage]
    UpdateStep --> ClearFlags[Effacer flags]
    ClearFlags --> CheckPause
    
    CheckStep -->|Non| CheckPause{Non pausé ET<br/>délai écoulé ?}
    CheckPause -->|Oui| CalcAuto[Calculer génération]
    CalcAuto --> SwapAuto[Échanger grilles]
    SwapAuto --> UpdateAuto[Mettre à jour affichage]
    UpdateAuto --> ResetClock[Réinitialiser horloge]
    ResetClock --> Render
    
    CheckPause -->|Non| Render[Afficher grille]
    Render --> LoopWindow
    
    LoopWindow -->|Non| CleanG[Libérer mémoire]
    CleanG ----> End
    
```