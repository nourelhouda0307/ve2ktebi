#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livre.h"
#include "ui_sdl.h"   // Pour ui_saisir_texte

/* ===== AJOUT CLASSIQUE AVEC CONSOLE (tu peux la garder ou la supprimer) ===== */
Livre* ajouterLivre(Livre *tete) {
    Livre *n = malloc(sizeof(Livre));
    if (!n) return tete;

    printf("Reference : "); scanf("%d", &n->ref);
    printf("Titre : "); scanf(" %49[^\n]", n->titre);
    printf("Auteur : "); scanf(" %49[^\n]", n->auteur);
    printf("Nombre de copies : "); scanf("%d", &n->nbCopies);

    n->nbDisponibles = n->nbCopies;
    n->suivant = tete;
    return n;
}

/* ===== RECHERCHE PAR REFERENCE ===== */
Livre* rechercherLivre(Livre *tete, int ref) {
    while (tete) {
        if (tete->ref == ref) return tete;
        tete = tete->suivant;
    }
    return NULL;
}

/* ===== AFFICHAGE CONSOLE (debug) ===== */
void afficherLivres(Livre *tete) {
    if (!tete) {
        printf("AUCUN LIVRE.\n");
        return;
    }
    printf("=============================================\n");
    printf("| REF | Titre                | Auteur               | Dispo / Total |\n");
    printf("=============================================\n");
    while (tete) {
        printf("| %3d | %-20s | %-20s | %3d / %3d |\n",
               tete->ref, tete->titre, tete->auteur,
               tete->nbDisponibles, tete->nbCopies);
        tete = tete->suivant;
    }
    printf("=============================================\n");
}

/* ===== SAUVEGARDE DANS livres.txt ===== */
void sauvegarderLivres(Livre *tete) {
    FILE *f = fopen("livres.txt", "w");
    if (!f) return;

    Livre *l = tete;
    while (l) {
        fprintf(f, "%d %s %s %d %d\n",
                l->ref, l->titre, l->auteur,
                l->nbCopies, l->nbDisponibles);
        l = l->suivant;
    }
    fclose(f);
}

/* ===== CHARGEMENT DEPUIS livres.txt ===== */
Livre* chargerLivres() {
    FILE *f = fopen("livres.txt", "r");
    if (!f) return NULL;  // Fichier n'existe pas → liste vide

    Livre *tete = NULL;
    int ref, nbCopies, nbDisponibles;
    char titre[50], auteur[50];

    while (fscanf(f, "%d %49s %49s %d %d",
                  &ref, titre, auteur, &nbCopies, &nbDisponibles) == 5) {
        Livre *n = malloc(sizeof(Livre));
        if (!n) break;

        n->ref = ref;
        strcpy(n->titre, titre);
        strcpy(n->auteur, auteur);
        n->nbCopies = nbCopies;
        n->nbDisponibles = nbDisponibles;
        n->suivant = tete;
        tete = n;
    }

    fclose(f);
    return tete;
}

/* ===== LIBÉRATION MÉMOIRE ===== */
void libererLivres(Livre *tete) {
    while (tete) {
        Livre *tmp = tete;
        tete = tete->suivant;
        free(tmp);
    }
}

/* ===== AJOUT GRAPHIQUE (utilisé dans le menu principal) ===== */
Livre* ajouterLivre_graphique(Livre *tete) {
    Livre *n = malloc(sizeof(Livre));
    if (!n) return tete;

    char buffer[100];

    // Reference
    ui_saisir_texte("Reference du livre :", buffer, 10);
    if (buffer[0] == '\0') { free(n); return tete; }
    int ref = atoi(buffer);

        // Vérification doublon
    if (rechercherLivre(tete, ref) != NULL) {
        ui_message("Erreur : cette reference existe deja !");
        free(n);
        return tete;
    }

    n->ref = ref;
    // Titre
    ui_saisir_texte("Titre du livre :", n->titre, 50);
    if (n->titre[0] == '\0') { free(n); return tete; }

    // Auteur
    ui_saisir_texte("Auteur :", n->auteur, 50);
    if (n->auteur[0] == '\0') { free(n); return tete; }

    // Nombre de copies
    ui_saisir_texte("Nombre de copies :", buffer, 10);
    if (buffer[0] == '\0') { free(n); return tete; }
    n->nbCopies = atoi(buffer);
    n->nbDisponibles = n->nbCopies;

    n->suivant = tete;
    return n;
}
