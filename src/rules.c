/*
 * Game of Life — règles du jeu
 *
 * Règles de Conway :
 *  - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
 *  - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante ;
 *  - dans tous les autres cas, la cellule meurt (ou reste morte).
 */

#include <stddef.h>
#include "rules.h"
#include "settings.h"

int countNeighboursAlive(Cell **grid, int row, int col)
{
    int count = 0;

    /*
     * On parcourt le carré 3x3 centré sur la cellule :
     *   (-1,-1) (-1,0) (-1,+1)
     *   ( 0,-1)   X    ( 0,+1)
     *   (+1,-1) (+1,0) (+1,+1)
     */
    int torus = getSettings()->torus;

    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if (i == row && j == col) {
                continue; /* la cellule elle-même n'est pas sa propre voisine */
            }

            int r = i;
            int c = j;
            if (torus) {
                /* Bords toriques : on « replie » la grille (-1 devient GRID_SIZE - 1, GRID_SIZE devient 0) */
                r = (i + GRID_SIZE) % GRID_SIZE;
                c = (j + GRID_SIZE) % GRID_SIZE;
            } else if (i < 0 || j < 0 || i >= GRID_SIZE || j >= GRID_SIZE) {
                continue; /* hors de la grille */
            }

            if (grid[r][c].status == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

int nextState(int status, int neighboursAlive)
{
    if (status == DEAD && neighboursAlive == 3) {
        return ALIVE;
    }
    if (status == ALIVE && (neighboursAlive == 2 || neighboursAlive == 3)) {
        return ALIVE;
    }
    return DEAD;
}

int nextGeneration(Cell **grid)
{
    /* On calcule la génération suivante à partir d'une copie figée */
    Cell **snapshot = copyGrid(grid);
    if (snapshot == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbours = countNeighboursAlive(snapshot, i, j);
            grid[i][j].status = nextState(snapshot[i][j].status, neighbours);
        }
    }

    freeGrid(snapshot);
    return 0;
}
