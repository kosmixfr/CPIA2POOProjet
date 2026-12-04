# Documentation du code

Toutes les sources sont dans `src/`. Les diagrammes UML sont dans [conception.md](conception.md).

## Sommaire

1. [Vue d'ensemble](#1-vue-densemble)
2. [Modèle : cellules, grille](#2-modèle)
3. [Simulation et jeu](#3-simulation-et-jeu)
4. [Fichiers](#4-fichiers)
5. [Interface graphique](#5-interface-graphique)
6. [Programme principal](#6-programme-principal)
7. [Tests](#7-tests)
8. [Gestion de la mémoire](#8-gestion-de-la-mémoire)
9. [Limites connues](#9-limites-connues)

## 1. Vue d'ensemble

| Fichiers | Contenu | Utilise SFML |
|---|---|---|
| `Cellule.h/.cpp` | `Cellule`, `CelluleVivante`, `CelluleMorte` | non |
| `Grille.h/.cpp` | `Grille` | non |
| `Simulation.h/.cpp` | `step`, `same_state`, `run_console` | non |
| `Jeu.h/.cpp` | `Game`, `max_iter` | non |
| `FileManager.h/.cpp` | `FileManager` | non |
| `GameDrawable.h` | interface `GameDrawable` | oui |
| `GrilleDrawable.h/.cpp` | `GrilleDrawable` | oui |
| `Affichage.h/.cpp` | `Affichage` | oui |
| `Fenetre.h/.cpp` | `Fenetre` | oui |
| `Tests.h/.cpp` | `check_after_iterations`, `run_tests` | non |
| `Program.h/.cpp` | `Program` | via `Fenetre` |
| `main.cpp` | `main` | non |

**Coordonnées :** `x` est la colonne et `y` la ligne. `(0, 0)` est en haut à gauche.
Les constructeurs et `getAt` prennent `(largeur, hauteur)` ou `(x, y)`, alors que
les fichiers commencent par `lignes colonnes`.

## 2. Modèle

### `Cellule` (classe abstraite)

Une cellule connaît sa position et sa grille. Son état est donné par sa classe réelle.

| Membre | Rôle |
|---|---|
| `int x, y` | position dans la grille (protégés) |
| `Grille *parentGrid` | grille qui contient la cellule (protégé) |

| Fonction | Rôle |
|---|---|
| `Cellule(int x, int y, Grille *parent)` | construit la cellule |
| `virtual bool isAlive() = 0` | indique si la cellule est vivante |
| `virtual void MakeAlive() = 0` | rend vivante la case de cette cellule |
| `virtual void MakeDead() = 0` | rend morte la case de cette cellule |
| `void update(Cellule *nextState)` | compte les voisines vivantes, applique la règle de Conway (vivante avec 3 voisines ; avec 2 voisines, elle garde la vie si elle l'avait ; morte sinon) et écrit le résultat dans `nextState` (la cellule de même position dans la grille suivante) |
| `std::vector<Cellule *> getNeighbors()` | retourne les voisines : 8 au centre, 5 sur un bord, 3 dans un coin |

### `CelluleVivante` et `CelluleMorte`

| Fonction | `CelluleVivante` | `CelluleMorte` |
|---|---|---|
| `isAlive()` | `true` | `false` |
| `MakeAlive()` | ne fait rien | `parentGrid->setAlive(x, y, true)` |
| `MakeDead()` | `parentGrid->setAlive(x, y, false)` | ne fait rien |

**Attention :** changer d'état remplace l'objet. Après un `MakeAlive()` ou un `MakeDead()`,
l'ancien pointeur peut désigner une cellule détruite : il ne faut plus l'utiliser.

### `Grille`

| Membre | Rôle |
|---|---|
| `int width, height` | dimensions |
| `std::vector<std::vector<Cellule *>> Grid` | cellules, indexées `Grid[y][x]` |

| Fonction | Rôle |
|---|---|
| `Grille(int w, int h)` | crée une grille de cellules mortes |
| `~Grille()` | détruit toutes les cellules |
| `Cellule *getAt(int x, int y)` | retourne la cellule, ou `nullptr` hors de la grille |
| `void setAlive(int x, int y, bool alive)` | remplace la cellule si son état doit changer ; sans effet hors de la grille |
| `void Copy(Grille &other)` | recopie les états d'une grille de même taille |
| `int getWidth() const`, `int getHeight() const` | dimensions |

La copie par constructeur et par `=` est interdite (`= delete`), pour éviter
que deux grilles détruisent les mêmes cellules.

## 3. Simulation et jeu

### Fonctions de `Simulation.h`

#### `bool step(Grille &current, Grille &next)`

Calcule une itération. `next` est une grille de travail de même taille.

1. `next.Copy(current)` : les deux grilles sont identiques.
2. Chaque cellule de `current` appelle `update` : elle lit ses voisines dans `current`
   et écrit dans `next`. `current` n'est pas modifiée pendant le calcul.
3. Les deux grilles sont comparées.
4. `current.Copy(next)` : `current` reçoit le nouvel état.

Retourne `false` si rien n'a changé (automate stable).

#### `bool same_state(Grille &a, Grille &b)`

`true` si les deux grilles ont les mêmes dimensions et les mêmes états.

#### `bool run_console(Grille &grille, FileManager &fichiers, const std::string &inputPath, int iterations)`

Mode console.

- Crée le dossier `<inputPath>_out`.
- Supprime les `iter_1.txt`, `iter_2.txt`, ... d'une exécution précédente.
- Écrit `iter_k.txt` après chaque itération `k`, pour `k` de 1 à `iterations`.
- S'arrête après la première itération sans changement (son fichier est écrit).
- Retourne `false` si le dossier ou un fichier ne peut pas être écrit.

`grille` est modifiée : elle contient le dernier état à la fin.

### `Game` (`Jeu.h`)

Logique du mode graphique, sans aucun affichage.
`max_iter` (1000) est le nombre maximal d'itérations de ce mode.

| Fonction | Rôle |
|---|---|
| `Game(Grille *grille)` | prend possession de la grille et crée la grille de travail |
| `~Game()` | détruit la grille reçue |
| `void update()` | une itération avec `step` ; sans effet si le jeu est terminé |
| `bool isFinished() const` | `true` si l'automate est stable ou si `max_iter` est atteint |
| `int getIteration() const` | nombre d'itérations effectuées |
| `Grille &getGrid()` | grille courante |

## 4. Fichiers

Format, identique en entrée et en sortie :

```
<lignes> <colonnes>
0 0 1 ...
...
```

| Fonction | Rôle |
|---|---|
| `Grille *load(std::istream &in) const` | lit une grille depuis un flux |
| `Grille *load(const std::string &path) const` | ouvre le fichier puis lit la grille |
| `void save(Grille &grille, std::ostream &out) const` | écrit la grille |
| `bool prepareOutput(const std::string &inputPath)` | crée `<inputPath>_out` et supprime les anciens `iter_k.txt` |
| `bool saveIteration(Grille &grille, int k) const` | écrit `iter_k.txt` dans ce dossier |

Les deux fonctions de lecture retournent `nullptr` en cas d'erreur, sinon une grille
**à libérer avec `delete`**. Sont refusés : fichier absent ou vide, dimensions
nulles, négatives, non numériques ou supérieures à `TAILLE_MAX` (1000), valeur
différente de `0` et `1`, valeurs manquantes ou en trop.

La lecture sépare les valeurs par les espaces **et** les retours à la ligne : la
disposition en lignes de la matrice n'est pas contrôlée.

## 5. Interface graphique

### `GameDrawable`

Interface : `virtual void draw(sf::RenderTarget &target, float x, float y, float size) = 0`.
`(x, y)` est le coin haut-gauche et `size` la taille d'une cellule en pixels.

### `GrilleDrawable`

Hérite de `GameDrawable` et garde une référence sur la grille à dessiner.

| Fonction | Rôle |
|---|---|
| `GrilleDrawable(Grille &grille)` | associe la grille |
| `draw(...)` | un carré par cellule : blanc si vivante, gris foncé si morte |

### `Affichage`

Seule classe qui manipule la fenêtre SFML.

| Fonction | Rôle |
|---|---|
| `Affichage(Grille &grille)` | calcule la taille des cellules (20 px au plus, la grille tenant dans 1200 × 800) et ouvre la fenêtre à 60 images/s |
| `bool isOpen() const`, `void close()` | état et fermeture de la fenêtre |
| `std::optional<sf::Event> pollEvent()` | prochain événement, s'il y en a un |
| `void afficher(int iteration, int delai, bool termine)` | met à jour le titre et redessine la grille |

### `Fenetre`

| Fonction | Rôle |
|---|---|
| `Fenetre(Game &game, int delai)` | borne le délai et crée l'`Affichage` |
| `void run()` | boucle principale : événements, mise à jour, affichage |
| `void handleEvents()` | fermeture, Échap, Haut (délai ÷ 2), Bas (délai × 2) |
| `void shouldUpdate()` | appelle `game.update()` quand le délai est écoulé |
| `void changerDelai(int nouveau)` | borne le délai entre 20 et 5000 ms |

Quand le jeu est terminé, la fenêtre reste ouverte et son titre se termine par « termine ».

## 6. Programme principal

`main` crée un `Program` et retourne le résultat de `run()`.

| Fonction | Rôle |
|---|---|
| `int run()` | demande le mode et le fichier, charge la grille et lance le mode choisi |
| `std::string demander(const std::string &question)` | pose une question et lit la réponse (privée) |
| `int runConsole(Grille &grille, const std::string &path)` | demande le nombre d'itérations et appelle `run_console` (privée) |
| `int runGraphique(Grille *grille)` | demande le délai, crée `Game` et `Fenetre` (privée) |

Lancé avec `./cocasse`, le programme pose les questions suivantes :

| Question | Réponses |
|---|---|
| mode | `1` graphique, `2` console, `3` tests unitaires |
| fichier d'entrée | chemin du fichier (modes 1 et 2) |
| délai en ms | mode graphique, Entrée pour 200 ms |
| nombre d'itérations | mode console |

Déroulement : saisie des réponses, chargement avec `FileManager::load`, puis soit
`run_console`, soit création de `Game` et de `Fenetre`. Le code de retour est 0
en cas de succès, 1 en cas d'erreur.

## 7. Tests

| Fonction | Rôle |
|---|---|
| `bool check_after_iterations(const std::string &initial, const std::string &expected, int iterations)` | charge les deux grilles (au format fichier), fait `iterations` itérations et compare ; `false` si une grille est invalide |
| `bool run_tests()` | lance tous les cas, affiche `[OK]` ou `[FAIL]`, retourne `true` si tout réussit |

Cas couverts : cellule seule, blinker (1 et 2 itérations), bloc stable, planeur,
et six contenus de fichier invalides.

Pour ajouter un test, ajouter une ligne `{nom, initial, attendu, itérations}`
dans le tableau `cases` de `run_tests`.

Lancement : `make test`.

## 8. Gestion de la mémoire

| Objet | Créé par | Détruit par |
|---|---|---|
| cellules | `Grille` (constructeur, `setAlive`) | `Grille` (`setAlive`, destructeur) |
| grille initiale, mode graphique | `FileManager::load` | `Game` |
| grille initiale, mode console | `FileManager::load` | `Program::run` |
| grilles des tests | `FileManager::load` | `check_after_iterations`, `run_tests` |

## 9. Limites connues

- **Performance :** `getNeighbors` alloue un `vector` par cellule et par itération, et
  chaque changement d'état fait un `new` et un `delete`. `step` parcourt aussi la grille
  plusieurs fois (deux copies et une comparaison).
- **Arguments :** ils sont lus avec `std::atoi`, donc `10abc` est accepté comme 10.
  Une option inconnue ou sans valeur est prise pour le nom du fichier.
- **Oscillateurs :** seul un état identique au précédent arrête le jeu. Un blinker
  tourne jusqu'au maximum.
- **Fin des tests invalides :** les six cas affichent le même libellé, on ne voit pas
  directement lequel échoue.
