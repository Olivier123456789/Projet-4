#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <array>
#include <cstddef>
#include <chrono>
#include <fstream>
#include "Types.h"
#include "Enemy.h"
#include "Player.h"

using Clock = std::chrono::steady_clock;

class Jeu 
{
public:
	Enemy enemy;
	Player player;
	SDL_FRect point{ 70.5f, 800.0f, 75.0f, 30.0f };
	std::vector<SDL_FRect> platformes{ {0.0f,85.0f, 900.0f, 2.0f}, {0.0f,155.0f, 900.0f, 2.0f} };
	void gameplay(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen);
	void lectureFichier(std::string file);
	void loadLevel(int j, std::string& dossier, TypeScreen& screen);
	void loadWave(int i, std::string dossier, TypeScreen& screen);
	bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);
	bool canshoot = true;
};

