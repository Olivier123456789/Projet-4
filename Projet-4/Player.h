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
#include "Menu.h"

struct Bullet
{
	SDL_FRect balle = { 0, 0, 0, 0 };
	bool hasHit = false;
};

class Enemy;

class Player
{
public:
	SDL_FRect player = { 337.5f, 105.0f, 25.0f, 50.0f };
	std::vector<Bullet> bullets;
	float dx;
	float dy;
	int HP = 15;
	int attack = 1;
	int kills = 0;
	int score = 0;
	int  victories = 0;
	bool isAlive = true;
	bool isHit = false;
	bool canshoot = true;
	void playerMovement(const bool* touches, bool& enCours, Enemy enemy, TypeScreen& screen);
	void playerShoot(int hauteur, bool& enCours, Enemy& enemy, TypeScreen& screen);
	bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);
};

