#include "affichage.h"
#include <cmath>
#include <string>

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    const std::string infoScore = "SCORE : " + std::to_string(jeu.player.score);
    const std::string infoPV = " x " + std::to_string(jeu.player.HP);
    int num = 0;
    int numenemy = 0;
   
        SDL_RenderTexture(render, texture[0], nullptr, &f.fond_);
        SDL_RenderTexture(render, texture[0], nullptr, &parallax.fond_);
        SDL_RenderTexture(render, texture[1], nullptr, &jeu.platformes[0]);
        SDL_RenderTexture(render, texture[1], nullptr, &jeu.platformes[1]);
        SDL_RenderTexture(render, texture[4], nullptr, &jeu.player.player);
        SDL_RenderTexture(render, texture[1], nullptr, &f.border1_);
        SDL_RenderTexture(render, texture[1], nullptr, &parallax.border1_);
        SDL_RenderTexture(render, texture[1], nullptr, &f.border2_);
        SDL_RenderTexture(render, texture[1], nullptr, &parallax.border2_);
        for (int i = 0; i < jeu.enemy.enemies.size(); ++i) {
            if (jeu.enemy.enemies[i].isAlive) {
                SDL_RenderFillRect(render, &jeu.enemy.enemies[i].enemy);
                SDL_RenderTexture(render, texture[3], nullptr, new SDL_FRect(jeu.enemy.bullets[i].balle.x, jeu.enemy.bullets[i].balle.y, jeu.enemy.bullets[i].balle.h, jeu.enemy.bullets[i].balle.w));
            }
            for (int j = 0; j < jeu.player.bullets.size(); ++j)
            {
                if (jeu.player.bullets.size() > 0 && jeu.player.bullets[j].hasHit == false)
                {
                    SDL_RenderTexture(render, texture[2], nullptr, new SDL_FRect(jeu.player.bullets[j].balle.x, jeu.player.bullets[j].balle.y, jeu.player.bullets[j].balle.h, jeu.player.bullets[j].balle.w));
                }
            }
        }
    
        if (screen == GameOver)
        {
            SDL_RenderClear(render);
            SDL_SetRenderDrawColor(render, 30, 0, 75, 255);
            SDL_RenderFillRect(render, &f.gameOver_);
            SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
            return SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "GAME OVER")
                && SDL_RenderPresent(render);
        }

        else if (screen == Victory)
        {
            SDL_RenderClear(render);
            SDL_SetRenderDrawColor(render, 30, 0, 75, 255);
            SDL_RenderFillRect(render, &f.gameOver_);
            SDL_SetRenderDrawColor(render, 0, 255, 0, 255);
            return SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "VICTOIRE !")
                && SDL_RenderPresent(render);
        }
    
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    SDL_RenderTexture(render, texture[5], nullptr, &f.lives_);
    return SDL_RenderDebugText(render, jeu.point.x, jeu.point.y, infoScore.c_str())
    && SDL_RenderDebugText(render, jeu.point.x, jeu.point.y - 30, infoPV.c_str())
    && SDL_RenderPresent(render);
    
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

 void chargerImages(SDL_Renderer* rendu, std::vector<SDL_Texture*>& texture)
{
    SDL_Texture* fond = chargerImage(rendu, "Fond-1.png");
    SDL_Texture* Ledge = chargerImage(rendu, "Ledge.png");
    SDL_Texture* bulletPlayer = chargerImage(rendu, "pixil-frame-0.png");
    SDL_Texture* bulletEnemy = chargerImage(rendu, "pixel-fireball.png");
    SDL_Texture* player = chargerImage(rendu, "player-frame.png");
    SDL_Texture* playerlife = chargerImage(rendu, "playerLives.png");
    texture.push_back(fond);
    texture.push_back(Ledge);
    texture.push_back(bulletPlayer);
    texture.push_back(bulletEnemy);
    texture.push_back(player);
    texture.push_back(playerlife);
}

 void parallaxe(SDL_Renderer* rendu, assets& f, Parallaxe& p, float vitesse, float dt)
 {
     f.fond_.y -= vitesse * dt * 0.2;
     p.fond_.y -= vitesse * dt * 0.2;
     f.border1_.y -= vitesse * dt * 0.5;
     p.border1_.y -= vitesse * dt * 0.5;
     f.border2_.y -= vitesse * dt * 0.5;
     p.border2_.y -= vitesse * dt * 0.5;
     if (f.fond_.y <= -900)
     {
         f.fond_.y = 900;
     }
     if (f.border1_.y <= -900)
     {
         f.border1_.y = 900;
     }
     if (f.border2_.y <= -900)
     {
         f.border2_.y = 900;
     }
     if (p.fond_.y <= -900)
     {
         p.fond_.y = 900;
     }
     if (p.border1_.y <= -900)
     {
         p.border1_.y = 900;
     }
     if (p.border2_.y <= -900)
     {
         p.border2_.y = 900;
     }
 }
