#pragma once
#include "assets.h"
#include "parallaxe.h"
#include "Types.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

struct Parallaxe
{
	SDL_FRect fond_{ 0,900,700,900 };
	SDL_FRect border1_{ -675,900,700,900 };
	SDL_FRect border2_{ 675,900,700,900 };
	SDL_FRect fondMenu_{ 0,899,700,900 };
};

void parallaxe(SDL_Renderer* rendu, assets& f, Parallaxe& p, float vitesse, float dt, TypeScreen screen);
