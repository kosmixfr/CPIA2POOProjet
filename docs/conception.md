# Conception

## Diagramme de classes

```mermaid
classDiagram
    class Cellule {
        <<abstract>>
        #x
        #y
        +isAlive() bool
        +MakeAlive()
        +MakeDead()
        +update(nextState)
        +getNeighbors()
    }
    class Grille {
        -width
        -height
        +getAt(x, y) Cellule
        +setAlive(x, y, alive)
        +Copy(other)
    }
    class Game {
        -iteration
        -stable
        +update()
        +isFinished() bool
        +getGrid() Grille
    }
    class GameDrawable {
        <<abstract>>
        +draw(target, x, y, size)
    }
    class GrilleDrawable
    class FileManager {
        -outputDir
        +load(source) Grille
        +save(grille, out)
        +prepareOutput(inputPath) bool
        +saveIteration(grille, k) bool
    }
    class Program {
        +run() int
        -demander(question) string
        -runConsole(grille, path) int
        -runGraphique(grille) int
    }
    class Affichage {
        -cell
        +isOpen() bool
        +close()
        +pollEvent() Event
        +afficher(iteration, delai, termine)
    }
    class Fenetre {
        -delai
        +run()
    }

    Cellule <|-- CelluleVivante
    Cellule <|-- CelluleMorte
    GameDrawable <|-- GrilleDrawable
    Grille *-- Cellule
    Cellule --> Grille
    Game *-- Grille
    Program *-- FileManager
    FileManager ..> Grille
    Program ..> Game
    Program ..> Fenetre
    Fenetre --> Game
    Fenetre *-- Affichage
    Affichage *-- GrilleDrawable
    GrilleDrawable --> Grille
```

## Diagramme d'activité

```mermaid
flowchart TD
    A([Début]) --> T{Mode tests ?}
    T -- oui --> U[Lancer les tests] --> Z([Fin])
    T -- non --> B{Saisie valide ?}
    B -- non --> E[Afficher l'erreur] --> Z
    B -- oui --> D[Lire le fichier]
    D --> F{Fichier valide ?}
    F -- non --> E
    F -- oui --> H{Mode console ?}

    H -- oui --> I{N itérations faites ?}
    I -- non --> J[Calculer une itération] --> K[Écrire dans un fichier] --> S{Stable ?}
    S -- non --> I
    S -- oui --> Z
    I -- oui --> Z

    H -- non --> L{Fenêtre ouverte ?}
    L -- non --> Z
    L -- oui --> M[Traiter les événements]
    M --> N{Délai écoulé et jeu non terminé ?}
    N -- oui --> O[Calculer une itération] --> P[Dessiner la grille]
    N -- non --> P
    P --> L
```

## Diagramme de séquence (mode graphique)

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant M as Program
    participant F as Fenetre
    participant J as Game
    participant G as Grille
    participant C as Cellule
    participant A as Affichage
    participant D as GrilleDrawable

    U->>M: lance le programme (main appelle run) et saisit mode et fichier
    M->>G: FileManager charge la grille (load)
    M->>J: créer(grille)
    M->>F: créer(game, delai) puis run()
    loop tant que la fenêtre est ouverte
        U->>F: touches (vitesse, quitter)
        opt délai écoulé et jeu non terminé
            F->>J: update()
            loop pour chaque cellule
                J->>C: update(nextState)
                C->>G: getAt(voisines)
                C->>C: appliquer la règle de Conway
                C->>C: nextState MakeAlive() ou MakeDead()
            end
            J->>G: Copy(grille suivante)
        end
        F->>A: afficher(iteration, delai, termine)
        A->>D: draw()
        D->>G: lire les cellules
    end
```
