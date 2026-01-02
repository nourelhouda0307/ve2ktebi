#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "ui_sdl.h"  // Pour ui_message en cas d'erreur
#include "emprunt.h"   // ← AJOUTE CETTE LIGNE

sqlite3* ouvrirBase(const char *nomFichier) {
    sqlite3 *db;
    int rc = sqlite3_open(nomFichier, &db);
    if (rc) {
        ui_message("Erreur : impossible d'ouvrir la base de donnees !");
        return NULL;
    }
    return db;
}

void creerTables(sqlite3 *db) {
    const char *sqlLivres =
        "CREATE TABLE IF NOT EXISTS livres ("
        "id INTEGER PRIMARY KEY,"
        "titre TEXT NOT NULL,"
        "auteur TEXT NOT NULL,"
        "nbCopies INTEGER NOT NULL,"
        "nbDisponibles INTEGER NOT NULL);";

    const char *sqlAdherents =
        "CREATE TABLE IF NOT EXISTS adherents ("
        "id INTEGER PRIMARY KEY,"
        "nom TEXT NOT NULL,"
        "prenom TEXT NOT NULL,"
        "adresse TEXT,"
        "telephone TEXT);";

    const char *sqlEmprunts =
        "CREATE TABLE IF NOT EXISTS emprunts ("
        "idLivre INTEGER,"
        "idAdherent INTEGER,"
        "dateDebut TEXT NOT NULL,"
        "dateFin TEXT,"
        "PRIMARY KEY(idLivre, idAdherent),"
        "FOREIGN KEY(idLivre) REFERENCES livres(id),"
        "FOREIGN KEY(idAdherent) REFERENCES adherents(id));";

    char *errMsg = NULL;
    sqlite3_exec(db, sqlLivres, NULL, NULL, &errMsg);
    sqlite3_exec(db, sqlAdherents, NULL, NULL, &errMsg);
    sqlite3_exec(db, sqlEmprunts, NULL, NULL, &errMsg);
}

void fermerBase(sqlite3 *db) {
    if (db) sqlite3_close(db);
}

// === LIVRES ===
Livre* chargerLivresDB(sqlite3 *db) {
    Livre *tete = NULL;
    const char *sql = "SELECT id, titre, auteur, nbCopies, nbDisponibles FROM livres ORDER BY id;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Livre *n = malloc(sizeof(Livre));
        n->id = sqlite3_column_int(stmt, 0);
        strncpy(n->titre, (const char*)sqlite3_column_text(stmt, 1), 49);
        n->titre[49] = '\0';
        strncpy(n->auteur, (const char*)sqlite3_column_text(stmt, 2), 49);
        n->auteur[49] = '\0';
        n->nbCopies = sqlite3_column_int(stmt, 3);
        n->nbDisponibles = sqlite3_column_int(stmt, 4);
        n->suivant = tete;
        tete = n;
    }
    sqlite3_finalize(stmt);
    return tete;
}

void ajouterLivreDB(sqlite3 *db, const Livre *l) {
    const char *sql = "INSERT OR REPLACE INTO livres (id, titre, auteur, nbCopies, nbDisponibles) VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, l->id);
    sqlite3_bind_text(stmt, 2, l->titre, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, l->auteur, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, l->nbCopies);
    sqlite3_bind_int(stmt, 5, l->nbDisponibles);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

void mettreAJourDisponibilite(sqlite3 *db, int idLivre, int delta) {
    const char *sql = "UPDATE livres SET nbDisponibles = nbDisponibles + ? WHERE id = ?;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, delta);
    sqlite3_bind_int(stmt, 2, idLivre);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

// === ADHÉRENTS ===
Adherent* chargerAdherentsDB(sqlite3 *db) {
    Adherent *tete = NULL;
    const char *sql = "SELECT id, nom, prenom, adresse, telephone FROM adherents ORDER BY id;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Adherent *n = malloc(sizeof(Adherent));
        n->id = sqlite3_column_int(stmt, 0);
        strncpy(n->nom, (const char*)sqlite3_column_text(stmt, 1), 49);
        n->nom[49] = '\0';
        strncpy(n->prenom, (const char*)sqlite3_column_text(stmt, 2), 49);
        n->prenom[49] = '\0';
        const char *adresse = (const char*)sqlite3_column_text(stmt, 3);
        if (adresse) strncpy(n->adresse, adresse, 99); else n->adresse[0] = '\0';
        n->adresse[99] = '\0';
        const char *tel = (const char*)sqlite3_column_text(stmt, 4);
        if (tel) strncpy(n->telephone, tel, 19); else n->telephone[0] = '\0';
        n->telephone[19] = '\0';
        n->suivant = tete;
        tete = n;
    }
    sqlite3_finalize(stmt);
    return tete;
}

void ajouterAdherentDB(sqlite3 *db, const Adherent *a) {
    const char *sql = "INSERT OR REPLACE INTO adherents (id, nom, prenom, adresse, telephone) VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, a->id);
    sqlite3_bind_text(stmt, 2, a->nom, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, a->prenom, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, a->adresse[0] ? a->adresse : NULL, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, a->telephone[0] ? a->telephone : NULL, -1, SQLITE_STATIC);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

// === EMPRUNTS ===
Emprunt* chargerEmpruntsDB(sqlite3 *db) {
    Emprunt *tete = NULL;
    const char *sql = "SELECT idLivre, idAdherent, dateDebut, dateFin FROM emprunts;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Emprunt *n = malloc(sizeof(Emprunt));
        n->idLivre = sqlite3_column_int(stmt, 0);
        n->idAdherent = sqlite3_column_int(stmt, 1);
        strncpy(n->dateDebut, (const char*)sqlite3_column_text(stmt, 2), 10);
        n->dateDebut[10] = '\0';
        const char *dateFin = (const char*)sqlite3_column_text(stmt, 3);
        if (dateFin) strncpy(n->dateFin, dateFin, 10); else strcpy(n->dateFin, "-");
        n->dateFin[10] = '\0';
        n->prev = NULL;
        n->next = tete;
        if (tete) tete->prev = n;
        tete = n;
    }
    sqlite3_finalize(stmt);
    return tete;
}

void ajouterEmpruntDB(sqlite3 *db, const Emprunt *e) {
    const char *sql = "INSERT OR REPLACE INTO emprunts (idLivre, idAdherent, dateDebut, dateFin) VALUES (?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, e->idLivre);
    sqlite3_bind_int(stmt, 2, e->idAdherent);
    sqlite3_bind_text(stmt, 3, e->dateDebut, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, strcmp(e->dateFin, "-") == 0 ? NULL : e->dateFin, -1, SQLITE_STATIC);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

void mettreAJourDateFinEmpruntDB(sqlite3 *db, int idLivre, int idAdherent) {
    char date[11];
    dateAujourdhui(date);
    const char *sql = "UPDATE emprunts SET dateFin = ? WHERE idLivre = ? AND idAdherent = ?;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, date, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, idLivre);
    sqlite3_bind_int(stmt, 3, idAdherent);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

void synchroniserDisponibilitesDB(sqlite3 *db, Livre *livres) {
    for (Livre *l = livres; l; l = l->suivant) {
        const char *sql = "UPDATE livres SET nbDisponibles = ? WHERE id = ?;";
        sqlite3_stmt *stmt;
        sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
        sqlite3_bind_int(stmt, 1, l->nbDisponibles);
        sqlite3_bind_int(stmt, 2, l->id);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }
}
