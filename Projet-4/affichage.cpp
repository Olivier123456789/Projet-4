#include "affichage.h"
#include <cmath>
#include <string>

bool dessiner(SDL_Renderer* render, Jeu& jeu, SDL_FRect fond_)
{
    SDL_Texture* fond = chargerImage(render, "Fond-1.png");
    SDL_Texture* Ledge = chargerImage(render, "Ledge.png");
    int num = 0;
    int numenemy = 0;
    int score = 0;
    const std::string infoScore = "SCORE : " + std::to_string(score);

    SDL_RenderTexture(render, fond, nullptr, &fond_);
    SDL_RenderTexture(render, Ledge, nullptr, &jeu.platformes[0]);
    SDL_RenderTexture(render, Ledge, nullptr, &jeu.platformes[1]);
    SDL_SetRenderDrawColor(render, 255, 180, 65, 255);
    SDL_RenderFillRect(render, &jeu.carre);
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    if (jeu.enemy[0].isAlive) {
        SDL_RenderFillRect(render, &jeu.enemy[0].enemy);
    }
    if (jeu.bullet.size() > 0 && jeu.bullet[0].hasHit == false)
    {
        SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
        SDL_RenderFillRect(render, &jeu.bullet[0].balle);
        if (jeu.seRecouvrent(jeu.bullet[0].balle, jeu.enemy[0].enemy) && num == 0 && jeu.enemy[0].isAlive)
        {
            jeu.bullet[0].hasHit = true;
            jeu.enemy[0].isAlive = false;
            score += 100;
        }
        else if (jeu.bullet[0].balle.y + jeu.bullet[0].balle.h >= 900 && num == 0)
        {
            jeu.bullet[0].hasHit = true;
        }
    }
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderDebugText(render, jeu.point.x, jeu.point.y, infoScore.c_str());
    return SDL_RenderPresent(render);
    
}

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + nom;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}
