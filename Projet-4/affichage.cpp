#include "affichage.h"
#include <cmath>
#include <string>

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen, float dx)
{
    const std::string infoScore = "SCORE : " + std::to_string(jeu.player.score);
    const std::string infoPV = " x " + std::to_string(jeu.player.HP);
   
    if (screen == Game || screen == Pause)
    {
        SDL_RenderTexture(render, texture[0], nullptr, &f.fond_);
        SDL_RenderTexture(render, texture[0], nullptr, &parallax.fond_);
        SDL_RenderTexture(render, texture[1], nullptr, &jeu.platformes[0]);
        SDL_RenderTexture(render, texture[1], nullptr, &jeu.platformes[1]);
        if (!dessinerJoueur(render, jeu, f, texture, dx)) return false;
        SDL_RenderTexture(render, texture[1], nullptr, &f.border1_);
        SDL_RenderTexture(render, texture[1], nullptr, &parallax.border1_);
        SDL_RenderTexture(render, texture[1], nullptr, &f.border2_);
        SDL_RenderTexture(render, texture[1], nullptr, &parallax.border2_);
        if (!dessinerEnemy(render, jeu, f, parallax, texture, screen)) return false;
        if (!dessinerBullet(render, jeu, f, parallax, texture, screen)) return false;

        SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
        SDL_RenderTexture(render, texture[5], nullptr, &f.lives_);
        return SDL_RenderDebugText(render, jeu.point.x, jeu.point.y, infoScore.c_str())
            && SDL_RenderDebugText(render, jeu.point.x, jeu.point.y - 30, infoPV.c_str())
            && SDL_RenderPresent(render);
    }
    if (screen == Pause)
    {
        dessinerPause(render, f);
    }
    if (screen == GameOver)
    {
        dessinerDefaite(render, f);
        SDL_Delay(2000);
    }
    if (screen == Victory)
    {
        dessinerVictoire(render, f);
        SDL_Delay(2000);
    }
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

void dessinerPause(SDL_Renderer* render, assets& f)
{
    SDL_BLENDMODE_BLEND;
    SDL_SetRenderDrawColor(render, 0, 0, 0, 100);
    SDL_RenderFillRect(render, &f.pause);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "PAUSE");
    SDL_RenderPresent(render);
}

bool dessinerEnemy(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    for (int i = 0; i < jeu.enemy.enemies.size(); ++i) {
        if (jeu.enemy.enemies[i].isAlive) {
            SDL_RenderFillRect(render, &jeu.enemy.enemies[i].enemy);
            SDL_RenderTexture(render, texture[3], nullptr, new SDL_FRect(jeu.enemy.bullets[i].balle.x, jeu.enemy.bullets[i].balle.y, jeu.enemy.bullets[i].balle.h, jeu.enemy.bullets[i].balle.w));
        }
    }
	return true;
}

bool dessinerBullet(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    for (int j = 0; j < jeu.player.bullets.size(); ++j)
    {
        if (jeu.player.bullets.size() > 0 && jeu.player.bullets[j].hasHit == false)
        {
            SDL_RenderTexture(render, texture[2], nullptr, new SDL_FRect(jeu.player.bullets[j].balle.x, jeu.player.bullets[j].balle.y, jeu.player.bullets[j].balle.h, jeu.player.bullets[j].balle.w));
        }
    }
    return true;
}

bool dessinerJoueur(SDL_Renderer* render, Jeu& jeu, assets& f, std::vector<SDL_Texture*>& texture, float dx)
{
    SDL_RenderTexture(render, texture[4], nullptr, &jeu.player.player);
    if (dx > 0)
    {
        return SDL_RenderTexture(render, texture[4], nullptr, &jeu.player.player);
    }
    if (dx < 0)
    {
        return SDL_RenderTextureRotated(render,texture[4],nullptr,&jeu.player.player, 0.0, nullptr,SDL_FLIP_HORIZONTAL);
    }
}

 
