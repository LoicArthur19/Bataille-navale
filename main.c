#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **creerGrille(int lignes, int colonnes) {
    char **grille = malloc(lignes * sizeof(char*));
    for (int i = 0; i < lignes; i++)
        grille[i] = malloc(colonnes * sizeof(char));
    return grille;
}

void libererGrille(char **grille, int lignes) {
    for (int i = 0; i < lignes; i++)
        free(grille[i]);
    free(grille);
}

void initialiserGrille(char **grille, int lignes, int colonnes) {
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            grille[i][j] = '~';
}

void afficherGrille(char **grille, int lignes, int colonnes, int cacherBateaux) {
    printf("  ");
    for (int i = 0; i < colonnes; i++) printf("%d ", i);
    printf("\n");
    for (int i = 0; i < lignes; i++) {
        printf("%d ", i);
        for (int j = 0; j < colonnes; j++) {
            if (cacherBateaux && grille[i][j] == 'B')
                printf("~ ");
            else
                printf("%c ", grille[i][j]);
        }
        printf("\n");
    }
}

int placerBateau(char **grille, int lignes, int colonnes, int x, int y, int taille, char orientation) {
    if (orientation == 'H') {
        if (y + taille > colonnes) return 0;
        for (int i = 0; i < taille; i++)
            if (grille[x][y + i] != '~') return 0;
        for (int i = 0; i < taille; i++)
            grille[x][y + i] = 'B';
    } else if (orientation == 'V') {
        if (x + taille > lignes) return 0;
        for (int i = 0; i < taille; i++)
            if (grille[x + i][y] != '~') return 0;
        for (int i = 0; i < taille; i++)
            grille[x + i][y] = 'B';
    } else return 0;
    return 1;
}

int tirer(char **grille, int x, int y) {
    if (grille[x][y] == 'B') {
        grille[x][y] = 'X';
        printf("Touché !\n");
        return 1;
    } else if (grille[x][y] == '~') {
        grille[x][y] = 'O';
        printf("Manqué !\n");
        return 0;
    } else {
        printf("Déjà tiré ici !\n");
        return -1;
    }
}

int flotteDetruite(char **grille, int lignes, int colonnes) {
    for (int i = 0; i < lignes; i++)
        for (int j = 0; j < colonnes; j++)
            if (grille[i][j] == 'B')
                return 0;
    return 1;
}

void placerBateauxManuellement(char **grille, int lignes, int colonnes, char *nomJoueur) {
    int nbBateaux = 2;
    int tailles[] = {2, 3};

    printf("\n%s, placez vos bateaux !\n", nomJoueur);
    afficherGrille(grille, lignes, colonnes, 0);

    for (int b = 0; b < nbBateaux; b++) {
        int x, y;
        char orientation;
        int ok = 0;
        do {
            printf("Bateau %d (taille %d) - Entrez x y et orientation (H=horizontal, V=vertical) : ", b + 1, tailles[b]);
            scanf("%d %d %c", &x, &y, &orientation);
            ok = placerBateau(grille, lignes, colonnes, x, y, tailles[b], orientation);
            if (!ok)
                printf("⚠️  Placement invalide, réessayez.\n");
        } while (!ok);
        afficherGrille(grille, lignes, colonnes, 0);
    }
}

int main() {
    int lignes, colonnes;
    char joueur1[50], joueur2[50];

    printf("=== 🌊 Bataille Navale en C 🌊 ===\n\n");

    printf("Entrez le nombre de lignes : ");
    scanf("%d", &lignes);
    printf("Entrez le nombre de colonnes : ");
    scanf("%d", &colonnes);

    printf("\nJoueur 1, entrez votre nom : ");
    scanf("%s", joueur1);
    printf("Joueur 2, entrez votre nom : ");
    scanf("%s", joueur2);

    char **grille1 = creerGrille(lignes, colonnes);
    char **grille2 = creerGrille(lignes, colonnes);

    initialiserGrille(grille1, lignes, colonnes);
    initialiserGrille(grille2, lignes, colonnes);

    placerBateauxManuellement(grille1, lignes, colonnes, joueur1);
    printf("\n=== Tour de %s terminé, passez le clavier à %s ===\n\n", joueur1, joueur2);
#ifdef _WIN32
    system("pause"); system("cls");
#else
    printf("Appuyez sur Entrée pour continuer...");
    getchar(); getchar();
    system("clear");
#endif

    placerBateauxManuellement(grille2, lignes, colonnes, joueur2);
    printf("\n=== Début de la bataille ! ===\n");

    int x, y, tour = 1;
    while (1) {
        if (tour == 1) {
            printf("\n%s, à vous de jouer !\n", joueur1);
            afficherGrille(grille2, lignes, colonnes, 1);
            printf("Entrez les coordonnées x y : ");
            scanf("%d %d", &x, &y);
            if (x < 0 || x >= lignes || y < 0 || y >= colonnes) {
                printf("Coordonnées invalides !\n");
                continue;
            }
            tirer(grille2, x, y);
            if (flotteDetruite(grille2, lignes, colonnes)) {
                printf("\n🏆 %s a gagné ! Tous les bateaux de %s sont coulés.\n", joueur1, joueur2);
                break;
            }
            tour = 2;
        } else {
            printf("\n%s, à vous de jouer !\n", joueur2);
            afficherGrille(grille1, lignes, colonnes, 1);
            printf("Entrez les coordonnées x y : ");
            scanf("%d %d", &x, &y);
            if (x < 0 || x >= lignes || y < 0 || y >= colonnes) {
                printf("Coordonnées invalides !\n");
                continue;
            }
            tirer(grille1, x, y);
            if (flotteDetruite(grille1, lignes, colonnes)) {
                printf("\n🏆 %s a gagné ! Tous les bateaux de %s sont coulés.\n", joueur2, joueur1);
                break;
            }
            tour = 1;
        }
    }

    libererGrille(grille1, lignes);
    libererGrille(grille2, lignes);
    return 0;
}
