#ifndef SETTINGS_H
#define SETTINGS_H

/* Réglages du jeu, modifiables depuis le menu « Paramètres ». */
typedef struct Settings {
    char aliveSymbol; /* caractère affiché pour une cellule vivante */
    char deadSymbol;  /* caractère affiché pour une cellule morte */
    int density;      /* pourcentage de cellules vivantes d'une grille aléatoire (0 à 100) */
    int torus;        /* 1 si les bords sont toriques, 0 sinon */
} Settings;

/* Retourne les réglages courants (jamais NULL). */
Settings *getSettings(void);

#endif
