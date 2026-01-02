#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "emprunt.h"
#include "livre.h"
#include "ui_sdl.h"   // Pour ui_message

/* ===== OBTENIR LA DATE DU JOUR AU FORMAT JJ/MM/AAAA ===== */
void dateAujourdhui(char d[11]) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(d, 11, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

/* ===== AJOUTER UN EMPRUNT ===== */
Emprunt* ajouterEmprunt(Emprunt *tete, Livre *livres, int refLivre, int cinAdherent) {
    Livre *l = rechercherLivre(livres, refLivre);
    if (!l) {
        ui_message("Reference du livre inconnue.");
        return tete;
    }
    if (l->nbDisponibles <= 0) {
        ui_message("Aucune copie disponible pour ce livre.");
        return tete;
    }

    Emprunt *n = malloc(sizeof(Emprunt));
    if (!n) return tete;

    n->refLivre = refLivre;
    n->cinAdherent = cinAdherent;
    dateAujourdhui(n->dateDebut);
    strcpy(n->dateFin, "-");
    n->prev = NULL;
    n->next = tete;
    if (tete) tete->prev = n;

    l->nbDisponibles--;
    ui_message("Emprunt effectue avec succes !");
    return n;
}

/* ===== RETOURNER UN LIVRE ===== */
Emprunt* retourLivre(Emprunt *tete, Livre *livres, int refLivre, int cinAdherent) {
    Emprunt *tmp = tete;
    while (tmp) {
        if (tmp->refLivre == refLivre && tmp->cinAdherent == cinAdherent &&
            strcmp(tmp->dateFin, "-") == 0) {
            dateAujourdhui(tmp->dateFin);
            Livre *l = rechercherLivre(livres, refLivre);
            if (l) l->nbDisponibles++;
            ui_message("Retour effectue avec succes !");
            return tete;
        }
        tmp = tmp->next;
    }
    ui_message("Aucun emprunt actif trouve pour cette reference et ce CIN.");
    return tete;
}

/* ===== SAUVEGARDE DANS emprunts.txt ===== */
void sauvegarderEmprunts(Emprunt *tete) {
    FILE *f = fopen("emprunts.txt", "w");
    if (!f) {
        ui_message("Erreur sauvegarde emprunts.txt");
        return;
    }

    Emprunt *e = tete;
    while (e) {
        fprintf(f, "%d %d %s %s\n",
                e->refLivre, e->cinAdherent, e->dateDebut, e->dateFin);
        e = e->next;
    }
    fclose(f);
}

/* ===== CHARGEMENT DEPUIS emprunts.txt ===== */
Emprunt* chargerEmprunts() {
    FILE *f = fopen("emprunts.txt", "r");
    if (!f) return NULL;

    Emprunt *tete = NULL;
    Emprunt *n;

    while ((n = malloc(sizeof(Emprunt)))) {
        if (fscanf(f, "%d %d %10s %10s",
                   &n->refLivre, &n->cinAdherent, n->dateDebut, n->dateFin) != 4) {
            free(n);
            break;
        }
        n->prev = NULL;
        n->next = tete;
        if (tete) tete->prev = n;
        tete = n;
    }

    fclose(f);
    return tete;
}

/* ===== RECALCULER LES DISPONIBILITÉS ===== */
void recalculerDisponibilites(Livre *livres, Emprunt *emprunts) {
    Livre *l = livres;
    while (l) {
        l->nbDisponibles = l->nbCopies;
        l = l->suivant;
    }

    Emprunt *e = emprunts;
    while (e) {
        if (strcmp(e->dateFin, "-") == 0) {
            Livre *l = rechercherLivre(livres, e->refLivre);
            if (l) l->nbDisponibles--;
        }
        e = e->next;
    }
}

/* ===== LIBÉRATION MÉMOIRE ===== */
void libererEmprunts(Emprunt *tete) {
    while (tete) {
        Emprunt *tmp = tete;
        tete = tete->next;
        free(tmp);
    }
}
