#pragma once
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

bool dessiner(SDL_Renderer* render, Jeu& jeu, SDL_FRect fond_, SDL_FRect bord1, SDL_FRect bord2, std::vector<SDL_Texture*>& texture);

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);

void chargerImages(SDL_Renderer* rendu, std::vector<SDL_Texture*>& texture);




