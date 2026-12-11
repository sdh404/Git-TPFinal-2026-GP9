/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

/* Demande les nouveaux symboles des cellules vivantes et mortes. */
static void changeSymbols(void)
{
    Settings *settings = getSettings();

    char alive = askChar("Symbole des cellules vivantes : ");
    char dead = askChar("Symbole des cellules mortes : ");
    while (dead == alive) {
        printf("Les deux symboles doivent être différents.\n");
        dead = askChar("Symbole des cellules mortes : ");
    }
    settings->aliveSymbol = alive;
    settings->deadSymbol = dead;
    printf("Symboles mis à jour : vivante = '%c', morte = '%c'.\n", alive, dead);
}

/* Remplace la grille par une grille aléatoire de densité choisie. La grille est conservée en cas d'erreur. */
static void newRandomGrid(Cell ***grid, int *generation)
{
    Settings *settings = getSettings();

    int density = askInt("Densité de cellules vivantes (0 à 100 %) : ");
    while (density < 0 || density > 100) {
        printf("La densité doit être comprise entre 0 et 100.\n");
        density = askInt("Densité de cellules vivantes (0 à 100 %) : ");
    }

    Cell **newGrid = createRandomGridWithDensity(density);
    if (newGrid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la nouvelle grille, l'ancienne est conservée.\n");
        return;
    }

    freeGrid(*grid);
    *grid = newGrid;
    *generation = 0;
    settings->density = density;
    printf("Nouvelle grille générée avec %d %% de cellules vivantes.\n", density);
}

/* Sous-menu « Paramètres ». La grille et le compteur peuvent être remplacés. */
static void settingsMenu(Cell ***grid, int *generation)
{
    int choice = -1;

    while (choice != 0) {
        printSettingsMenu();
        choice = askInt("Votre choix : ");

        switch (choice) {
            case 0:
                break;
            case 1:
                changeSymbols();
                printGrid(*grid, *generation);
                break;
            case 2:
                newRandomGrid(grid, generation);
                printGrid(*grid, *generation);
                break;
            case 3:
                getSettings()->torus = !getSettings()->torus;
                printf("Bords toriques %s.\n", getSettings()->torus ? "activés" : "désactivés");
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }
}

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 5:
                settingsMenu(&grid, &generation);
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
