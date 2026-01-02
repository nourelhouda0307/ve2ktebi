#ifndef UI_SDL_H
#define UI_SDL_H

#include "livre.h"
#include "adherent.h"
#include "emprunt.h"

void ui_init();
void ui_quit();
int ui_menu_principal();
void ui_afficher_livres(Livre *tete);
void ui_afficher_adherents(Adherent *tete);
void ui_afficher_emprunts(Emprunt *tete);
void ui_message(const char *msg);
int ui_saisir_entier(const char *message);

// ← AJOUTE CETTE LIGNE ICI :
char* ui_saisir_texte(const char *message, char *buffer, int max_len);

#endif
