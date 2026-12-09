#pragma once
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

bool dessiner(SDL_Renderer* render, Jeu& jeu, SDL_FRect fond_);

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);





