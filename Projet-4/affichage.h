#pragma once
#include "Player.h"
#include "Enemy.h"
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

struct assets
{
	SDL_FRect fond_{ 0,0,700,900 };
	SDL_FRect border1_{ -675,0,700,900 };
	SDL_FRect border2_{ 675,0,700,900 };
	SDL_FRect lives_{ 20,760,75,30 };
	SDL_FRect gameOver_{ 0,0,700,900 };
	SDL_FRect texteGameover{ 250,400,300,400 };
};

struct Parallaxe
{
	SDL_FRect fond_{ 0,900,700,900 };
	SDL_FRect border1_{ -675,900,700,900 };
	SDL_FRect border2_{ 675,900,700,900 };
};

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, Parallaxe& parallax, std::vector<SDL_Texture*>& texture, TypeScreen screen);

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);

void chargerImages(SDL_Renderer* rendu, std::vector<SDL_Texture*>& texture);

void parallaxe(SDL_Renderer* rendu, assets& f, Parallaxe& p, float vitesse, float dt);




