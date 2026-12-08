#include "Jeu.h"
#include <SDL3/SDL_main.h>

int main(int, char**)
{
    constexpr int largeur = 700;
    constexpr int hauteur = 900;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Decouverte SDL", largeur, hauteur,
        0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Jeu jeu;

    int num = 0;
	int numenemy = 0;
    int score = 0;
    constexpr float vitesse = 240.0f; // pixels par seconde
    Uint64 precedent = SDL_GetTicksNS();


    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT || (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_ESCAPE)) {
                enCours = false;
            }
        }
        if (!enCours) break;

        const std::string infoScore = "SCORE : " + std::to_string(score);

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;

        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        float dy = 0.0f;
        const float longueur = std::sqrt(dx * dx);
        
		jeu.gameplay(dt, largeur, hauteur, vitesse, score, num, touches, longueur, dx);

        SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
        SDL_RenderClear(rendu);
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderDebugText(rendu, jeu.point.x, jeu.point.y, infoScore.c_str());
        SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255);
        SDL_RenderFillRect(rendu, &jeu.carre);
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderFillRect(rendu, &jeu.platformes[0]);
        SDL_RenderFillRect(rendu, &jeu.platformes[1]);
        SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
        if (jeu.enemy[0].isAlive) {
            SDL_RenderFillRect(rendu, &jeu.enemy[0].enemy);
        }
        if (jeu.bullet.size() > 0 && jeu.bullet[0].hasHit == false)
        {
            SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
            SDL_RenderFillRect(rendu, &jeu.bullet[0].balle);
            if (jeu.seRecouvrent(jeu.bullet[0].balle, jeu.enemy[0].enemy) && num == 0 && jeu.enemy[0].isAlive)
            {
                jeu.bullet[0].hasHit = true;
                jeu.enemy[0].isAlive = false;
                score += 100;
            }
            else if (jeu.bullet[0].balle.y + jeu.bullet[0].balle.h >= hauteur && num == 0)
            {
                jeu.bullet[0].hasHit = true;
            }
        }
     
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
