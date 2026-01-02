#include "ui_sdl.h"
#include "livre.h"
#include "adherent.h"
#include "emprunt.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>

SDL_Window *win = NULL;
SDL_Renderer *ren = NULL;
TTF_Font *font = NULL;
TTF_Font *fontTitle = NULL;

void renderText(const char *text, int x, int y, SDL_Color color, TTF_Font *f) {
    SDL_Surface *surf = TTF_RenderText_Blended(f, text, color);
    if (!surf) return;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_Rect dst = {x, y, surf->w, surf->h};
    SDL_RenderCopy(ren, tex, NULL, &dst);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

void ui_init() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    win = SDL_CreateWindow("Ktebi - Gestion Bibliotheque", SDL_WINDOWPOS_CENTERED,
                           SDL_WINDOWPOS_CENTERED, 900, 700, SDL_WINDOW_SHOWN);
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    SDL_StartTextInput();
    font = TTF_OpenFont("arial.ttf", 20);
    fontTitle = TTF_OpenFont("arial.ttf", 36);
    if (!font || !fontTitle) {
        printf("Police manquante ! Copie arial.ttf dans le dossier de l'exe.\n");
    }
}

void ui_quit() {
    if (font) TTF_CloseFont(font);
    if (fontTitle) TTF_CloseFont(fontTitle);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_StopTextInput();
    TTF_Quit();
    SDL_Quit();
}

void ui_message(const char *msg) {
    SDL_Event e;
    int running = 1;
    SDL_Color white = {255,255,255,255};
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN)) {
                running = 0;
            }
        }
        SDL_SetRenderDrawColor(ren, 40, 40, 60, 255);
        SDL_RenderClear(ren);
        renderText("MESSAGE", 350, 150, white, fontTitle);
        renderText(msg, 100, 250, white, font);
        renderText("Appuyez sur ENTREE pour continuer", 200, 500, white, font);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
}

void ui_afficher_livres(Livre *tete) {
    SDL_Event e;
    int running = 1, y = 100;
    SDL_Color white = {255,255,255,255};
    char ligne[256];

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)) {
                running = 0;
            }
        }
        SDL_SetRenderDrawColor(ren, 30, 30, 50, 255);
        SDL_RenderClear(ren);
        renderText("LISTE DES LIVRES", 300, 30, white, fontTitle);
        renderText("ECHAP pour retourner", 20, 650, white, font);
        y = 100;
        if (!tete) {
            renderText("AUCUN LIVRE", 350, y, white, font);
        } else {
            Livre *l = tete;
            while (l && y < 600) {
                sprintf(ligne, "Ref: %d | %s | %s | %d/%d disponibles",
                        l->ref, l->titre, l->auteur, l->nbDisponibles, l->nbCopies);
                renderText(ligne, 50, y, white, font);
                y += 40;
                l = l->suivant;
            }
            if (y >= 600) {
                renderText("... (liste trop longue)", 50, y, white, font);
            }
        }
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
}

void ui_afficher_adherents(Adherent *tete) {
    SDL_Event e;
    int running = 1, y = 100;
    SDL_Color white = {255,255,255,255};
    char ligne[300];

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)) {
                running = 0;
            }
        }
        SDL_SetRenderDrawColor(ren, 30, 30, 50, 255);
        SDL_RenderClear(ren);
        renderText("LISTE DES ADHERENTS", 280, 30, white, fontTitle);
        renderText("ECHAP pour retourner", 20, 650, white, font);
        y = 100;
        if (!tete) {
            renderText("AUCUN ADHERENT", 350, y, white, font);
        } else {
            Adherent *a = tete;
            while (a && y < 600) {
                sprintf(ligne, "CIN: %d | %s %s | %s | Tel: %s",
                        a->cin, a->nom, a->prenom, a->adresse, a->telephone);
                renderText(ligne, 50, y, white, font);
                y += 50;
                a = a->suivant;
            }
        }
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
}

void ui_afficher_emprunts(Emprunt *tete) {
    SDL_Event e;
    int running = 1, y = 100;
    SDL_Color white = {255,255,255,255};
    char ligne[200];

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)) {
                running = 0;
            }
        }
        SDL_SetRenderDrawColor(ren, 30, 30, 50, 255);
        SDL_RenderClear(ren);
        renderText("LISTE DES EMPRUNTS", 300, 30, white, fontTitle);
        renderText("ECHAP pour retourner", 20, 650, white, font);
        y = 100;
        if (!tete) {
            renderText("AUCUN EMPRUNT", 350, y, white, font);
        } else {
            Emprunt *e = tete;
            while (e && y < 600) {
                sprintf(ligne, "Livre %d -> Adherent %d | %s -> %s",
                        e->refLivre, e->cinAdherent, e->dateDebut,
                        strcmp(e->dateFin,"-")==0 ? "En cours" : e->dateFin);
                renderText(ligne, 50, y, white, font);
                y += 40;
                e = e->next;
            }
        }
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
}

int ui_menu_principal() {
    SDL_Event e;
    int running = 1;
    SDL_Color white = {255,255,255,255};

    SDL_Rect boutons[9];
    for (int i = 0; i < 9; i++) {
        boutons[i] = (SDL_Rect){300, 120 + i*60, 300, 50};
    }

    const char *labels[9] = {
        "1. Ajouter un livre",
        "2. Afficher les livres",
        "3. Ajouter un adherent",
        "4. Afficher les adherents",
        "5. Emprunter un livre",
        "6. Retourner un livre",
        "7. Afficher les emprunts",
        "8. Recalculer disponibilites",
        "0. Quitter"
    };

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                return 0;  // Croix rouge → quitte proprement
            }
            if (e.type == SDL_MOUSEBUTTONDOWN) {
                int x = e.button.x, y = e.button.y;
                for (int i = 0; i < 9; i++) {
                    if (SDL_PointInRect(&(SDL_Point){x,y}, &boutons[i])) {
                        if (i == 8) return 0;
                        return i + 1;  // 1 à 9, i=8 → retourne 9 → mais on veut 0 pour quitter
                    }
                }
                if (SDL_PointInRect(&(SDL_Point){x,y}, &boutons[8])) {
                    return 0;  // Bouton 0. Quitter
                }
            }
        }

        SDL_SetRenderDrawColor(ren, 20, 30, 50, 255);
        SDL_RenderClear(ren);
        renderText("KTEBI - Gestion de Bibliotheque", 180, 30, white, fontTitle);

        for (int i = 0; i < 9; i++) {
            SDL_SetRenderDrawColor(ren, 0, 100, 200, 255);
            SDL_RenderFillRect(ren, &boutons[i]);
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            SDL_RenderDrawRect(ren, &boutons[i]);
            renderText(labels[i], boutons[i].x + 20, boutons[i].y + 15, white, font);
        }

        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
    return 0;
}

int ui_saisir_entier(const char *message) {
    SDL_Event e;
    int running = 1;
    char input[20] = "";
    int valeur = 0;
    SDL_Color white = {255, 255, 255, 255};

    SDL_StartTextInput();

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
                valeur = -1;
            }
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_RETURN && strlen(input) > 0) {
                    valeur = atoi(input);
                    running = 0;
                } else if (e.key.keysym.sym == SDLK_BACKSPACE && strlen(input) > 0) {
                    input[strlen(input) - 1] = '\0';
                } else if (e.key.keysym.sym == SDLK_ESCAPE) {
                    running = 0;
                    valeur = -1;
                }
            } else if (e.type == SDL_TEXTINPUT) {
                if (strlen(input) < 19) {
                    strcat(input, e.text.text);
                }
            }
        }

        SDL_SetRenderDrawColor(ren, 40, 40, 80, 255);
        SDL_RenderClear(ren);
        renderText("SAISIE", 380, 100, white, fontTitle);
        renderText(message, 200, 200, white, font);
        char ligne[100];
        sprintf(ligne, "Saisissez : %s_", input);
        renderText(ligne, 300, 300, white, fontTitle);
        renderText("ENTREE pour valider | ECHAP pour annuler", 150, 400, white, font);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    SDL_StopTextInput();
    return valeur;
}

char* ui_saisir_texte(const char *message, char *buffer, int max_len) {
    SDL_Event e;
    int running = 1;
    strcpy(buffer, "");
    SDL_Color white = {255, 255, 255, 255};

    SDL_StartTextInput();

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                strcpy(buffer, "");
                running = 0;
            }
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_RETURN && strlen(buffer) > 0) {
                    running = 0;
                } else if (e.key.keysym.sym == SDLK_BACKSPACE && strlen(buffer) > 0) {
                    buffer[strlen(buffer) - 1] = '\0';
                } else if (e.key.keysym.sym == SDLK_ESCAPE) {
                    strcpy(buffer, "");
                    running = 0;
                }
            } else if (e.type == SDL_TEXTINPUT) {
                if (strlen(buffer) < max_len - 1) {
                    strcat(buffer, e.text.text);
                }
            }
        }

        SDL_SetRenderDrawColor(ren, 30, 30, 70, 255);
        SDL_RenderClear(ren);
        renderText("SAISIE", 380, 100, white, fontTitle);
        renderText(message, 150, 200, white, font);
        char aff[200];
        sprintf(aff, "%s_", buffer);
        renderText(aff, 200, 300, white, fontTitle);
        renderText("ENTREE = Valider | ECHAP = Annuler", 120, 450, white, font);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    SDL_StopTextInput();
    return buffer;
}
