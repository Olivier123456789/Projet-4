#pragma once
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

struct assets
{
	SDL_FRect fond_{ 0,0,700,900 };
	SDL_FRect border1_{ -675,0,700,900 };
	SDL_FRect border2_{ 675,0,700,900 };
};

bool dessiner(SDL_Renderer* render, Jeu& jeu, assets& f, std::vector<SDL_Texture*>& texture);

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);

void chargerImages(SDL_Renderer* rendu, std::vector<SDL_Texture*>& texture);




