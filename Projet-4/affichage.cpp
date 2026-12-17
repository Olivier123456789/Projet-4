#include "affichage.h"
#include <cmath>
#include <string>

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen, float dx)
{
    const std::string infoScore = "SCORE : " + std::to_string(jeu.player.score);
    const std::string infoPV = " x " + std::to_string(jeu.player.HP);

    if (screen == Game)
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
        SDL_SetRenderDrawColor(render, 0, 0, 0, 10);
        dessinerPause(render, f);
    }
    if (screen == GameOver)
    {
        dessinerDefaite(render, f);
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
    SDL_SetRenderDrawBlendMode(render, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(render, 71, 17, 8, 25);
    SDL_RenderFillRect(render, &f.gameOver_);
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "GAME OVER");
    SDL_RenderPresent(render);
}

void dessinerPause(SDL_Renderer* render, assets& f)
{
    SDL_SetRenderDrawBlendMode(render, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(render, 0, 0, 0, 100);
    SDL_RenderFillRect(render, &f.pause);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderDebugText(render, f.texteGameover.x, f.texteGameover.y, "PAUSE");
    SDL_RenderDebugText(render, f.texteGameover.x - 100, f.texteGameover.y + 30, "E : Reprendre la partie              Echap : Quitter le jeu");
    SDL_RenderPresent(render);

}

bool dessinerEnemy(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen)
{
    for (int i = 0; i < jeu.enemy.enemies.size(); ++i) {
        if (jeu.enemy.enemies[i].isAlive && jeu.enemy.enemies[i].type != Boss ||
            jeu.enemy.enemies[i].isAlive && jeu.enemy.enemies[i].type == Boss && jeu.player.kills == jeu.enemy.enemies.size()-1) 
        {
            int o = 0;
            if (jeu.enemy.enemies[i].type == Type1) { o = 6; }
            if (jeu.enemy.enemies[i].type == Type2) { o = 7; }
            if (jeu.enemy.enemies[i].type == Type3) { o = 8; }
            SDL_RenderTexture(render, texture[o], nullptr, new SDL_FRect(jeu.enemy.enemies[i].enemy.x, jeu.enemy.enemies[i].enemy.y, jeu.enemy.enemies[i].enemy.w, jeu.enemy.enemies[i].enemy.h));
            //SDL_RenderFillRect(render, &jeu.enemy.enemies[i].enemy);
            SDL_RenderTexture(render, texture[3], nullptr, new SDL_FRect(jeu.enemy.bullets[i].balle.x, jeu.enemy.bullets[i].balle.y,
                jeu.enemy.bullets[i].balle.h, jeu.enemy.bullets[i].balle.w));
            if (jeu.enemy.bosscount > 0 && jeu.player.kills == jeu.enemy.enemies.size() - 1)
            {
                for (int j = 0; j < jeu.enemy.bosscount; ++j)
                {
                    if(jeu.enemy.bossbullets.size() != 0)
                        SDL_RenderTexture(render, texture[3], nullptr, new SDL_FRect(jeu.enemy.bossbullets[j].balle.x, jeu.enemy.bossbullets[j].balle.y,
                            jeu.enemy.bossbullets[j].balle.h, jeu.enemy.bossbullets[j].balle.w));
                }
            }   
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
            SDL_RenderTexture(render, texture[2], nullptr, new SDL_FRect(jeu.player.bullets[j].balle.x, jeu.player.bullets[j].balle.y, jeu.player.bullets[j].balle.w, jeu.player.bullets[j].balle.h));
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

 
