#include <stdio.h>
#include "ui_sdl.h"
#include "livre.h"
#include "adherent.h"
#include "emprunt.h"

int main() {
    ui_init();

    // Chargement depuis les fichiers texte
    Livre *livres = chargerLivres();
    Adherent *adherents = chargerAdherents();
    Emprunt *emprunts = chargerEmprunts();

    recalculerDisponibilites(livres, emprunts);

    int choix;

    do {
        choix = ui_menu_principal();

        switch (choix) {
            case 1: // Ajouter un livre
                livres = ajouterLivre_graphique(livres);
                if (livres != NULL) {
                    sauvegarderLivres(livres);
                    ui_message("Livre ajoute avec succes !");
                } else {
                    ui_message("Ajout annule.");
                }
                break;

            case 2: // Afficher les livres
                ui_afficher_livres(livres);
                break;

            case 3: // Ajouter un adhérent
                adherents = ajouterAdherent_graphique(adherents);
                if (adherents != NULL) {
                    sauvegarderAdherents(adherents);
                    ui_message("Adherent ajoute avec succes !");
                } else {
                    ui_message("Ajout annule.");
                }
                break;

            case 4: // Afficher les adhérents
                ui_afficher_adherents(adherents);
                break;

            case 5: // Emprunter un livre
            {
                int refL = ui_saisir_entier("Reference du livre a emprunter :");
                if (refL == -1) {
                    ui_message("Operation annulee.");
                    break;
                }
                int cinA = ui_saisir_entier("CIN de l'adherent :");
                if (cinA == -1) {
                    ui_message("Operation annulee.");
                    break;
                }

                Emprunt *avant = emprunts;
                emprunts = ajouterEmprunt(emprunts, livres, refL, cinA);

                if (emprunts != avant) {
                    sauvegarderEmprunts(emprunts);
                    sauvegarderLivres(livres);
                    ui_message("Emprunt effectue avec succes !");
                } else {
                    ui_message("Echec : reference inconnue ou aucune copie disponible.");
                }
                break;
            }

            case 6: // Retourner un livre
            {
                int refL = ui_saisir_entier("Reference du livre a retourner :");
                if (refL == -1) { ui_message("Operation annulee."); break; }
                int cinA = ui_saisir_entier("CIN de l'adherent :");
                if (cinA == -1) { ui_message("Operation annulee."); break; }

                retourLivre(emprunts, livres, refL, cinA);
                sauvegarderEmprunts(emprunts);
                sauvegarderLivres(livres);
                ui_message("Retour effectue avec succes !");
                break;
            }

            case 7: // Afficher les emprunts
                ui_afficher_emprunts(emprunts);
                break;

            case 8: // Recalculer disponibilités
                recalculerDisponibilites(livres, emprunts);
                sauvegarderLivres(livres);
                ui_message("Disponibilites recalculees !");
                break;

            case 0:
                ui_message("Au revoir ! Merci d'avoir utilise Ktebi.");
                break;

            default:
                break;
        }
    } while (choix != 0);

    // Libération mémoire
    libererLivres(livres);
    libererAdherents(adherents);
    libererEmprunts(emprunts);

    ui_quit();
    return 0;
}
