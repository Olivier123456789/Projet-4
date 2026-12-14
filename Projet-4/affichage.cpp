#include "affichage.h"
#include <cmath>
#include <string>

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    const std::string infoScore = "SCORE : " + std::to_string(jeu.player.score);
    const std::string infoPV = " x " + std::to_string(jeu.player.HP);
   
        SDL_RenderTexture(render, texture[0], nullptr, &f.fond_);
        SDL_RenderTexture(render, texture[0], nullptr, &parallax.fond_);
        SDL_RenderTexture(render, texture[1], nullptr, &jeu.platformes[0]);
        SDL_RenderTexture(render, texture[1], nullptr, &jeu.platformes[1]);
        SDL_RenderTexture(render, texture[4], nullptr, &jeu.player.player);
        SDL_RenderTexture(render, texture[1], nullptr, &f.border1_);
        SDL_RenderTexture(render, texture[1], nullptr, &parallax.border1_);
        SDL_RenderTexture(render, texture[1], nullptr, &f.border2_);
        SDL_RenderTexture(render, texture[1], nullptr, &parallax.border2_);
		if (!dessinerEnemy(render, jeu, f, parallax, texture, screen)) return false;
		if (!dessinerBullet(render, jeu, f, parallax, texture, screen)) return false;
        if (screen == GameOver)
        {
            dessinerDefaite(render, f);
			SDL_Delay(2000);
            return SDL_RenderPresent(render);
        }
        if (screen == Victory)
        {
            dessinerVictoire(render, f);
			SDL_Delay(2000);
			return SDL_RenderPresent(render);
        }
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    SDL_RenderTexture(render, texture[5], nullptr, &f.lives_);
    return SDL_RenderDebugText(render, jeu.point.x, jeu.point.y, infoScore.c_str())
    && SDL_RenderDebugText(render, jeu.point.x, jeu.point.y - 30, infoPV.c_str())
    && SDL_RenderPresent(render);
    
}

void dessinerVictoire(SDL_Renderer* render, assets& f)
{
    SDL_RenderClear(render);
    SDL_SetRenderDrawColor(render, 30, 0, 75, 255);
    SDL_RenderFillRect(render, &f.gameOver_);
    SDL_SetRenderDrawColor(render, 0, 255, 0, 255);
    SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "VICTOIRE !");
    SDL_RenderPresent(render);
}

void dessinerDefaite(SDL_Renderer* render, assets& f)
{
    SDL_RenderClear(render);
    SDL_SetRenderDrawColor(render, 30, 0, 75, 255);
    SDL_RenderFillRect(render, &f.gameOver_);
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "GAME OVER");
    SDL_RenderPresent(render);
}

bool dessinerEnemy(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    for (int i = 0; i < jeu.enemy.size(); ++i) {
        if (jeu.enemy[i].isAlive) {
            SDL_RenderFillRect(render, &jeu.enemy[i].enemy);
            SDL_RenderTexture(render, texture[3], nullptr, new SDL_FRect(jeu.enemyBullet[i].balle.x, jeu.enemyBullet[i].balle.y, jeu.enemyBullet[i].balle.h, jeu.enemyBullet[i].balle.w));
        }
    }
	return true;
}

bool dessinerBullet(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    for (int j = 0; j < jeu.bullet.size(); ++j)
    {
        if (jeu.bullet.size() > 0 && jeu.bullet[j].hasHit == false)
        {
            SDL_RenderTexture(render, texture[2], nullptr, new SDL_FRect(jeu.bullet[j].balle.x, jeu.bullet[j].balle.y, jeu.bullet[j].balle.h, jeu.bullet[j].balle.w));
        }
    }
    return true;
}



 
