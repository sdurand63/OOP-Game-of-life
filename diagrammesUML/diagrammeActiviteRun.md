```mermaid
flowchart TD
    A[Debut]-->B[Creation de la Grid <br/> grid1]
    B-->C[Creation d'une copie <br/> de grd1 : gird2]
    C-->D[Appel de la methode <br/> calculerGrid qui renvoie la <br/> prochaine grid dans grid2]
    D-->E[grid1 = grid2]
    E-->I[incrementation de i]
    I-->F{i > iteration ?}
    F-->|Non|D
    F-->|Oui|G[Fin du jeu]
    G-->H[Fin]
```