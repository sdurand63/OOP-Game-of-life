# Jeu de la Vie - POO  
This project is for educational purposes only.  
Français

Ce projet C++ est une implémentation du Jeu de la Vie en C++.  
Il contient un support pour l'affichage console et graphique (SFML).  

Le Jeu de la vie est un automate cellulaire où chaque cellule d’une grille vit, meurt ou naît automatiquement suivant des règles simples basées sur l'état de ses voisines.

## Architecture du Programme

### 📁 Structure des Répertoires

```
src/
├── core/                   # Cœur du jeu
│   ├── grid.h/cpp           # Grille principale (gestion de l'état et des transitions)
│   ├── main.cpp             # Point d'entrée de l'application
│   ├── cells/               # Implémentation des cellules
│   │   ├── cell.h/cpp        # Classe abstraite Cell
│   │   ├── NormalCell.h/cpp  # Cellules normales
│   │   └── obstacle          # Obstacles immobiles
│   └── rules/               # Règles du jeu
│       ├── rule.h            # Classe abstraite Rule
│       ├── standard          # Règles standard de Conway
│       └── easymode          # Règles simplifiées
|
├── console/                # Affichage en console
│   ├── console.h/cpp        # Rendu texte et sauvegarde fichier
│   └── files.h/cpp          # Gestion des fichiers
|
├── gui/                    # Interface graphique (SFML)
│   └── gui.h/cpp            # Rendu graphique et interaction utilisateur
|
└── tests/                  # Tests unitaires
    └── tests.cpp            # Suite de tests
```

### 🔧 Composants Principaux

#### 1. ⚙️ **Couche Cœur (core/)**

##### **Cell** (`cells/`) - Hiérarchie de Classes

Cell est la classe abstraite qui regroupe tous les types de Cell. 
Ici, deux types sont implémenés : 
- NormalCell : cellule normale 
- Obstacle : ne peut pas changer d'état 

Les types héritent de la classe mère Cell.  
  

<u>Attributs :</u>      
- cellState stockant l'état de la cellule  
  
<u>Méthodes : </u>  
- setters/getters 
- isObstacle() permettant de vérifier si la cellule est un obstacle    


##### **Rule** (`rules/`) - Pattern Strategy

Rule est la classe abstraite regroupant les différentes règles/variantes disponibles
Ici, deux règles sont implémentées :  
- La règle Standard de Conway 
- Une variante plus simple

La règle est sélectionnée lors du lancement du jeu.


##### **Grid** (`grid.h/cpp`)

Grid est la classe centrale du jeu et gère la grille 2D de cellules.  
- Elle applique les règles du jeu à chaque génération
- Elle est responsable des transitions d'état
- Elle peut être initialisée depuis un fichier, à partir de dimensions spécifiées, ou à partir d'une autre grille dans le jeu

<u>Attributs :</u>
- height la hauteur
- width la largeur
- grid le tableau de Cell
- rule la règle choisie  
  
<u>Methodes : </u> 
- getters/setters
- calculerGrid qui actualise la grille selon les règles

#### 2. 🖥️ **Couche Affichage**

##### **Console** (`console/`)
C'est le mode permettant l'affichage dans la console et la sauvegarde de la partie.  
La grille est affichée à chaque itération et sauvegardée dans un fichier horodaté dans un dossier outpout.

<u>Légende console :</u>
- ‎O alive
- ‎- dead
- ‎X obstacle alive
- ‎# obstacle dead


##### **GUI** (`gui/`)

C'est la classe gérant le rendu graphique via **SFML** (Simple and Fast Multimedia Library).   
Elle permet :
- Gestion de la fenêtre interactive
- Contrôle de la simulation (pause, avance manuelle, vitesse ajustable)
- Affichage des commandes en mode graphique


### 🔄Flux de Données Principal

Le programme principal (main.cpp) gère le déroulé du programme. On demande d'abord le chemin de la grille initiale, puis le mode de jeu (graphique ou console).  
  
Pour les détails, se référer aux diagrammes UML fournis dans le dossier 'diagrams'.  
Résumé du flux de données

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

### 📄 Format des Fichiers d'Entrée


**Valeurs des cellules :**
- `0` : Cellule morte
- `1` : Cellule vivante
- `2` : Obstacle mort
- `3` : Obstacle vivant

```
nombreDeLigne nombreDeColonnes
grille 

Exemple 

4 5
0 0 1 0 0
0 2 0 0 0
0 0 1 1 0
0 1 3 0 0
```

Une grille test est fournie avec le programme.

### 🧪 Tests unitaires

Le programme contient un ensemble de 25 tests unitaires permettant de tester les méthodes des classes.   
Respecter les précisions au début de l'execution des tests.

### ▶️ Execution

Prérequis :
Librairie graphique SFML :
- sudo apt-get install libsfml-dev
- sudo apt install clang  
  

Pour executer le programme depuis le terminal :
- Etre dans le dossier POO_Jeu_de_la_vie  

  
Pour executer le programme :  
- g++ -o exe_jeudelavie src/core/main.cpp src/core/grid.cpp src/core/cells/cell.cpp src/core/cells/NormalCell.cpp src/core/cells/obstacle.cpp src/core/rules/easymode.cpp src/core/rules/standard.cpp src/console/console.cpp src/console/files.cpp src/gui/gui.cpp -lsfml-graphics -lsfml-window -lsfml-system -O4 
- ./exe_jeudelavie 
- chemin de la grille test : grille_test.txt  
  

Pour executer les tests unitaires :  
- g++ -o exe_tests src/tests/tests.cpp src/core/grid.cpp src/console/files.cpp src/gui/gui.cpp src/core/cells/cell.cpp src/core/cells/NormalCell.cpp src/core/cells/obstacle.cpp src/core/rules/easymode.cpp src/core/rules/standard.cpp -lsfml-graphics -lsfml-window -lsfml-system
- ./exe_tests

## 🛠️ Technologies Utilisées

- **Langage** : C++
- **Affichage graphique** : SFML (Simple and Fast Multimedia Library)
- **Paradigme** : Programmation Orientée Objet

## ⭐ Fonctionnalités

✅ Jeu de la Vie de Conway avec règles classiques et simplifiées  
✅ Affichage console en temps réel  
✅ Interface graphique interactive (SFML)  
✅ Obstacles pour moduler le comportement du jeu  
✅ Chargement/sauvegarde d'états de grille  
✅ Tests unitaires  
