# Jeu de la Vie - POO

Ce projet C++ est une implémentation du Jeu de la Vie en C++.
Il contient un support pour l'affichage console et graphique (SFML).

## Architecture du Programme

### Structure des Répertoires

```
src/
├── core/               # Cœur du jeu
│   ├── grid.h/cpp     # Grille principale (gestion de l'état et des transitions)
│   ├── main.cpp       # Point d'entrée de l'application
│   ├── cells/         # Implémentation des cellules
│   │   ├── cell.h     # Classe abstraite Cell
│   │   ├── NormalCell # Cellules normales
│   │   └── obstacle   # Obstacles immobiles
│   └── rules/         # Règles du jeu
│       ├── rule.h     # Classe abstraite Rule
│       ├── standard   # Règles standard de Conway
│       └── easymode   # Règles simplifiées
├── console/           # Affichage en console
│   ├── console.h/cpp # Rendu texte et sauvegarde fichier
│   └── files.h/cpp   # Gestion des fichiers
├── gui/               # Interface graphique (SFML)
│   └── gui.h/cpp     # Rendu graphique et interaction utilisateur
└── tests/             # Tests unitaires
    └── tests.cpp      # Suite de tests
```

### Composants Principaux

#### 1. **Couche Cœur (core/)**

##### **Grid** (`grid.h/cpp`)
- Gère la grille du jeu (2D array de cellules)
- Applique les règles du jeu à chaque génération
- Responsable des transitions d'état
- Peut être initialisée depuis un fichier ou à partir de dimensions spécifiées

##### **Cell** (`cells/`) - Hiérarchie de Classes
```
Cell (abstraite)
├── NormalCell      # Cellules évolutives (vivantes/mortes)
└── Obstacle        # Cellules fixes (obstacles immobiles)
```
- `Cell` : classe abstraite de base
- Propriété : `cellState` (alive/dead)
- Méthode virtuelle : `isObstacle()`

##### **Rule** (`rules/`) - Pattern Strategy
```
Rule (abstraite)
├── Standard   # Règles classiques de Conway (B3S23)
└── EasyMode   # Règles simplifiées
```
- Détermine les transitions d'état selon les cellules voisines
- Implémente le pattern **Strategy** pour permettre différentes variantes du jeu

#### 2. **Couche Affichage**

##### **Console** (`console/`)
- Affiche la grille en mode texte
- Sauvegarde l'état de la grille dans des fichiers
- Classe `Save2file` pour la persistance des données

##### **GUI** (`gui/`)
- Rendu graphique via **SFML** (Simple and Fast Multimedia Library)
- Gestion de la fenêtre interactive
- Contrôle de la simulation (pause, avance manuelle, vitesse ajustable)
- Conversion de l'état de la grille en sprites graphiques

#### 3. **Point d'Entrée (main.cpp)**
- Initialise l'application
- Gère la sélection du mode d'affichage (console ou GUI)
- Orchestre la boucle principale du jeu

### Patterns de Conception Utilisés

| Pattern | Lieu | Description |
|---------|------|-------------|
| **Héritage** | `Cell`, `Rule` | Classes abstraites pour extensibilité |
| **Strategy** | `Rule` | Différentes stratégies de règles |
| **Polymorphisme** | Cellules & Règles | Gestion flexible des comportements |

### Flux de Données Principal

```
Fichier d'entrée
        ↓
    Grid (chargement)
        ↓
    Boucle principale
        ├→ Calcul des voisins
        ├→ Application des règles
        ├→ Transition d'état
        ↓
    Affichage (Console ou GUI)
        ↓
    Sauvegarde fichier (optionnel)
```

### Format des Fichiers d'Entrée

```
height width
celldata...
```

**Valeurs des cellules :**
- `0` : Cellule morte
- `1` : Cellule vivante
- `2` : Obstacle mort
- `3` : Obstacle vivant

## Technologies Utilisées

- **Langage** : C++
- **Affichage graphique** : SFML (Simple and Fast Multimedia Library)
- **Paradigme** : Programmation Orientée Objet

## Fonctionnalités

✅ Jeu de la Vie de Conway avec règles classiques et simplifiées  
✅ Affichage console en temps réel  
✅ Interface graphique interactive (SFML)  
✅ Obstacles pour moduler le comportement du jeu  
✅ Chargement/sauvegarde d'états de grille  
✅ Tests unitaires  
