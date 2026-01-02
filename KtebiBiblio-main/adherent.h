#ifndef ADHERENT_H
#define ADHERENT_H

typedef struct Adherent {
    int cin;
    char nom[50];
    char prenom[50];
    char adresse[100];
    char telephone[20];
    struct Adherent *suivant;
} Adherent;

Adherent* ajouterAdherent(Adherent *tete);
void afficherAdherents(Adherent *tete);
void sauvegarderAdherents(Adherent *tete);
Adherent* chargerAdherents();
void libererAdherents(Adherent *tete);
Adherent* ajouterAdherent_graphique(Adherent *tete);
#endif
