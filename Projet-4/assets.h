#pragma once
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

struct assets
{
	SDL_FRect fondMenu_{ 0,0,700,900 };
	SDL_FRect fondGame_{ 0,0,700,900 };
	SDL_FRect border1_{ -675,0,700,900 };
	SDL_FRect border2_{ 675,0,700,900 };
	SDL_FRect lives_{ 20,760,75,30 };
	SDL_FRect gameOver_{ 0,0,700,900 };
	SDL_FRect texteGameover{ 250,400,300,400 };
	SDL_FRect pause{ 0,0,700,900 };
	SDL_FRect pButton{ 100,400,200,100 };
	SDL_FRect qButton{ 400,400,200,100 };
};

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);

void chargerImages(SDL_Renderer* rendu, std::vector<SDL_Texture*>& texture);


