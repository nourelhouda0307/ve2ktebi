#ifndef DATABASE_H
#define DATABASE_H

#include "sqlite3.h"
#include "livre.h"
#include "adherent.h"
#include "emprunt.h"

sqlite3* ouvrirBase(const char *nomFichier);
void creerTables(sqlite3 *db);
void fermerBase(sqlite3 *db);

// Livres
Livre* chargerLivresDB(sqlite3 *db);
void ajouterLivreDB(sqlite3 *db, const Livre *l);
void mettreAJourDisponibilite(sqlite3 *db, int idLivre, int delta);

// Adhérents
Adherent* chargerAdherentsDB(sqlite3 *db);
void ajouterAdherentDB(sqlite3 *db, const Adherent *a);

// Emprunts
Emprunt* chargerEmpruntsDB(sqlite3 *db);
void ajouterEmpruntDB(sqlite3 *db, const Emprunt *e);
void mettreAJourDateFinEmpruntDB(sqlite3 *db, int idLivre, int idAdherent);

// Optionnel : synchroniser toutes les disponibilités
void synchroniserDisponibilitesDB(sqlite3 *db, Livre *livres);

#endif
