```mermaid
flowchart TD
    A[Debut]-->B[Affichage : <br/> Bienvenue dans le jeu de <br/> la vie !]
    B-->C[Creation d'une Game]
    C-->D[Demande du chemin du <br/> fichier de la grille initiale]
    D-->E[Saisie du chemin par <br/> l'utilisateur]
    E-->F{Chemin valide ?}
    F-->|Non|D
    F-->|Oui|G[Stockage du chemin dans <br/> la variable filepath]
    G-->H[Demande du nombre <br/> d'iterations a effectuer]
    H-->I[Saisie du nombre par <br/> l'utilisateur]
    I-->J[Stockage du nombre dans <br/> la variable iterations]
    J-->K[Lancement du jeu : <br/> appel de la methode run]
    K-->L[Etat stable de la grille : <br/> Fin du jeu]
    L-->M[Fin]
```