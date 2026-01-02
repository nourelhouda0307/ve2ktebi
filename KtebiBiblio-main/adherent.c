#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adherent.h"
#include "ui_sdl.h"   // Pour ui_saisir_texte et ui_message

/* ===== AJOUT CLASSIQUE AVEC CONSOLE ===== */
Adherent* ajouterAdherent(Adherent *tete) {
    Adherent *n = malloc(sizeof(Adherent));
    if (!n) return tete;

    printf("CIN : "); scanf("%d", &n->cin);
    printf("Nom : "); scanf(" %49[^\n]", n->nom);
    printf("Prenom : "); scanf(" %49[^\n]", n->prenom);
    printf("Adresse : "); scanf(" %99[^\n]", n->adresse);
    printf("Telephone : "); scanf("%19s", n->telephone);

    n->suivant = tete;
    return n;
}

/* ===== AFFICHAGE CONSOLE (debug) ===== */
void afficherAdherents(Adherent *tete) {
    if (!tete) {
        printf("AUCUN ADHERENT.\n");
        return;
    }
    while (tete) {
        printf("%d | %s %s | %s | Tel: %s\n",
               tete->cin, tete->nom, tete->prenom,
               tete->adresse, tete->telephone);
        tete = tete->suivant;
    }
}

/* ===== SAUVEGARDE DANS adherents.txt ===== */
void sauvegarderAdherents(Adherent *tete) {
    FILE *f = fopen("adherents.txt", "w");
    if (!f) {
        ui_message("Erreur sauvegarde adherents.txt");
        return;
    }

    Adherent *a = tete;
    while (a) {
        fprintf(f, "%d %s %s %s %s\n",
                a->cin, a->nom, a->prenom, a->adresse, a->telephone);
        a = a->suivant;
    }
    fclose(f);
}

/* ===== CHARGEMENT DEPUIS adherents.txt ===== */
Adherent* chargerAdherents() {
    FILE *f = fopen("adherents.txt", "r");
    if (!f) return NULL;

    Adherent *tete = NULL;
    int cin;
    char nom[50], prenom[50], adresse[100], telephone[20];

    while (fscanf(f, "%d %49s %49s %99s %19s",
                  &cin, nom, prenom, adresse, telephone) == 5) {
        Adherent *n = malloc(sizeof(Adherent));
        if (!n) break;

        n->cin = cin;
        strcpy(n->nom, nom);
        strcpy(n->prenom, prenom);
        strcpy(n->adresse, adresse);
        strcpy(n->telephone, telephone);
        n->suivant = tete;
        tete = n;
    }

    fclose(f);
    return tete;
}

/* ===== LIBÉRATION MÉMOIRE ===== */
void libererAdherents(Adherent *tete) {
    while (tete) {
        Adherent *tmp = tete;
        tete = tete->suivant;
        free(tmp);
    }
}

/* ===== AJOUT GRAPHIQUE ===== */
Adherent* ajouterAdherent_graphique(Adherent *tete) {
    Adherent *n = malloc(sizeof(Adherent));
    if (!n) return tete;

    char buffer[100];

    // CIN
    ui_saisir_texte("CIN de l'adherent :", buffer, 10);
    if (buffer[0] == '\0') { free(n); return tete; }
    int cin = atoi(buffer);

    // Vérification doublon CIN
    Adherent *tmp = tete;
    while (tmp) {
        if (tmp->cin == cin) {
            ui_message("Erreur : ce CIN existe deja !");
            free(n);
            return tete;
        }
        tmp = tmp->suivant;
    }

    n->cin = cin;

    // Nom
    ui_saisir_texte("Nom (un seul mot, sans espace) :", n->nom, 50);
    if (n->nom[0] == '\0') { free(n); return tete; }

    // Prénom
    ui_saisir_texte("Prenom (un seul mot, sans espace) :", n->prenom, 50);
    if (n->prenom[0] == '\0') { free(n); return tete; }

    // Adresse
    ui_saisir_texte("Adresse (un seul mot, sans espace) :", n->adresse, 100);
    if (n->adresse[0] == '\0') { free(n); return tete; }

    // Téléphone
    ui_saisir_texte("Telephone :", n->telephone, 20);
    if (n->telephone[0] == '\0') { free(n); return tete; }

    n->suivant = tete;
    return n;
}
