#ifndef EMPRUNT_H
#define EMPRUNT_H

#include "livre.h"
#include <time.h>

typedef struct Emprunt {
    int refLivre;
    int cinAdherent;
    char dateDebut[11];
    char dateFin[11];
    struct Emprunt *prev, *next;
} Emprunt;

/* Gestion en mémoire */
Emprunt* ajouterEmprunt(Emprunt *tete, Livre *livres, int refLivre, int cinAdherent);
Emprunt* retourLivre(Emprunt *tete, Livre *livres, int refLivre, int cinAdherent);
void recalculerDisponibilites(Livre *livres, Emprunt *emprunts);
void libererEmprunts(Emprunt *tete);

/* Persistance fichiers */
Emprunt* chargerEmprunts(void);        // ← AJOUTÉ
void sauvegarderEmprunts(Emprunt *tete); // ← AJOUTÉ

/* Utilitaire date */
void dateAujourdhui(char d[11]);       // ← AJOUTÉ pour éviter les warnings

#endif
