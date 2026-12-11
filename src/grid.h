#ifndef GRID_H
#define GRID_H

#define GRID_SIZE 20

#define DEAD  0
#define ALIVE 1

typedef struct Cell {
    int status; /* DEAD ou ALIVE */
} Cell;

/* Alloue une grille GRID_SIZE x GRID_SIZE de cellules mortes. NULL si échec. */
Cell **createEmptyGrid(void);

/* Alloue une grille remplie aléatoirement (1 chance sur 2 d'être vivante). NULL si échec. */
Cell **createRandomGrid(void);

/* Alloue une grille aléatoire avec en moyenne density % de cellules vivantes (0 à 100). NULL si échec. */
Cell **createRandomGridWithDensity(int density);

/* Alloue une copie de la grille source. NULL si échec. */
Cell **copyGrid(Cell **source);

/* Libère toute la mémoire d'une grille (accepte NULL). */
void freeGrid(Cell **grid);

#endif
