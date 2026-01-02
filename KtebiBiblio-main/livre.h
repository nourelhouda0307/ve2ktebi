#ifndef LIVRE_H
#define LIVRE_H

typedef struct Livre {
    int ref;
    char titre[50];
    char auteur[50];
    int nbCopies;
    int nbDisponibles;
    struct Livre *suivant;
} Livre;

Livre* ajouterLivre(Livre *tete);
Livre* supprimerLivre(Livre *tete, int ref);
Livre* rechercherLivre(Livre *tete, int ref);
void afficherLivres(Livre *tete);
void sauvegarderLivres(Livre *tete);
Livre* chargerLivres();
void libererLivres(Livre *tete);

Livre* ajouterLivre_graphique(Livre *tete);
#endif
