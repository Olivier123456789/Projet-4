#include "affichage.h"
#include <cmath>
#include <string>

bool dessiner(SDL_Renderer* render, Jeu& jeu)
{
    int num = 0;
    int numenemy = 0;
    int score = 0;
    const std::string infoScore = "SCORE : " + std::to_string(score);

    SDL_SetRenderDrawColor(render, 20, 30, 48, 255);
    SDL_RenderClear(render);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderDebugText(render, jeu.point.x, jeu.point.y, infoScore.c_str());
    SDL_SetRenderDrawColor(render, 255, 180, 65, 255);
    SDL_RenderFillRect(render, &jeu.player.player);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderFillRect(render, &jeu.platformes[0]);
    SDL_RenderFillRect(render, &jeu.platformes[1]);
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    for (int i = 0; i < jeu.enemy.size(); ++i) {
        if (jeu.enemy[i].isAlive) {
            SDL_RenderFillRect(render, &jeu.enemy[i].enemy);
            SDL_RenderFillRect(render, &jeu.enemyBullet[i].balle);
        }
        for (int j = 0; j < jeu.bullet.size(); ++j)
        {
            if (jeu.bullet.size() > 0 && jeu.bullet[j].hasHit == false)
            {
                SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
                SDL_RenderFillRect(render, &jeu.bullet[j].balle);
                if (jeu.seRecouvrent(jeu.bullet[j].balle, jeu.enemy[i].enemy) && num == 0 && jeu.enemy[i].isAlive)
                {
                    jeu.bullet[j].hasHit = true;
                    jeu.enemy[i].isAlive = false;
                    score += 100;
                }
                else if (jeu.bullet[j].balle.y + jeu.bullet[j].balle.h >= 900 && num == 0)
                {
                    jeu.bullet[j].hasHit = true;
                }
            }
        }
    }

    return SDL_RenderPresent(render);
    
}

