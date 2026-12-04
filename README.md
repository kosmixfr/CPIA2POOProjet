# Jeu de la vie (C++17, SFML 3)

## Compilation

    make            # build debug
    make release    # build optimisé
    make test       # tests unitaires

## Utilisation

    ./cocasse

Le programme demande le mode (1 = graphique, 2 = console, 3 = tests), puis le
fichier d'entrée, puis le délai en ms (graphique) ou le nombre d'itérations (console).

- Mode graphique : Haut / Bas pour accélérer / ralentir, Échap pour quitter.
  Délai par défaut : 200 ms ; maximum : 1000 itérations (`max_iter` dans `src/Jeu.h`).
  La simulation s'arrête quand l'automate est stable ou au maximum ;
  la fenêtre reste ouverte sur le dernier état.
- Mode console : écrit `iter_1.txt` à `iter_N.txt` dans `<fichier>_out/`
  (moins si l'automate devient stable).

## Format d'entrée

    <lignes> <colonnes>
    une ligne de 0/1 séparés par des espaces par ligne de la grille

Exemples dans `exemples/`.

## Organisation

| Fichiers (dans `src/`) | Responsabilité |
|---|---|
| `Cellule` | `Cellule`, `CelluleVivante`, `CelluleMorte` |
| `Grille` | les cellules |
| `Jeu` | classe `Game` : itérations et arrêt |
| `Simulation` | calcul d'une itération, mode console |
| `FileManager` | lecture / écriture |
| `GameDrawable`, `GrilleDrawable`, `Affichage`, `Fenetre` | interface graphique |
| `Program` | saisie et choix du mode |
| `Tests` | tests unitaires |

Documentation du code : [docs/code.md](docs/code.md). Diagrammes : [docs/conception.md](docs/conception.md).
