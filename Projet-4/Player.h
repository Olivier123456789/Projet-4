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

struct Bullet
{
	SDL_FRect balle = { 0, 0, 0, 0 };
	bool hasHit = false;
};

class Player
{
public:
	SDL_FRect player = { 0, 0, 0, 0 };
	int HP = 10;
	int kills = 0;
	int score = 0;
	int  victories = 0;
	bool isAlive = true;
	bool isHit = false;
	bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);
};

