#pragma once
#include "Player.h"
#include "Enemy.h"
#include "Jeu.h"
#include "assets.h"
#include "parallaxe.h"
#include "Menu.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen, Menuplay& menu, float dx);


bool dessinerBullet(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen);

void dessinerVictoire(SDL_Renderer* render, assets& f);
void dessinerDefaite(SDL_Renderer* render, assets& f);
void dessinerPause(SDL_Renderer* render, assets& f);

bool isFlipped(float dx);
bool isSelected(Menuplay& menu);


bool dessinerEnemy(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen);
bool dessinerJoueur(SDL_Renderer* render, Jeu& jeu, assets& f, std::vector<SDL_Texture*>& texture, float dx);








