#include <stdio.h>
#include <stdlib.h>
#include "fichier.h"

/*
FORMAT DU FICHIER livres.txt
Chaque ligne :
id titre auteur disponible
Exemple :
1 C_Programming_Kernighan 1
2 Algorithms_Cormen 0
*/

void sauvegarderLivres(Livre *tete) {
    FILE *f = fopen("liv.txt", "w");
    if (!f) {
        printf("Erreur ouverture fichier livres.txt\n");
        return;
    }

   while (tete != NULL) {
        fprintf(f, "%d %s %s %d %d\n",
                tete->id,
                tete->titre,
                tete->auteur,
                tete->nbCopies,
                tete->nbDisponibles);
        tete = tete->suivant;
    }


    fclose(f);
}

Livre* chargerLivres() {
    FILE *f = fopen("liv.txt", "r");
    Livre *tete = NULL;

    if (!f) return NULL;

    while (!feof(f)) {
        Livre *n = malloc(sizeof(Livre));
        if (fscanf(f, "%d %s %s %d %d",
                   &n->id,
                   n->titre,
                   n->auteur,
                   &n->nbCopies,
                   &n->nbDisponibles) == 5) {

            n->suivant = tete;
            tete = n;
        } else {
            free(n);
        }
    }

    fclose(f);
    return tete;
}



/*
#include <stdio.h>
#include <stdlib.h>
#include "fichier.h"

void sauvegarderLivres(Livre *tete) {
    FILE *f = fopen("livres.dat", "wb");
    while (tete != NULL) {
        fwrite(tete, sizeof(Livre), 1, f);
        tete = tete->suivant;
    }
    fclose(f);
}

Livre* chargerLivres() {
    FILE *f = fopen("livres.dat", "rb");
    Livre *tete = NULL, temp;

    if (!f) return NULL;

    while (fread(&temp, sizeof(Livre), 1, f)) {
        Livre *nouv = (Livre*)malloc(sizeof(Livre));
        *nouv = temp;
        nouv->suivant = tete;
        tete = nouv;
    }
    fclose(f);
    return tete;
}
*/
