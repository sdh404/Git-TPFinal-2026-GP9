/*
 * Game of Life — réglages du jeu
 */

#include "settings.h"

/* Valeurs par défaut : X, ., 50 %, bords non toriques */
static Settings settings = { 'X', '.', 50, 0 };

Settings *getSettings(void)
{
    return &settings;
}
