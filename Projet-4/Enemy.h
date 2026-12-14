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

struct EnemyBullet
{
	SDL_FRect balle = { 0, 0, 0, 0 };
	bool hasHit = false;
};

class Player;

class Enemy
{
public :
	SDL_FRect enemy = { 0, 0, 0, 0 };
	std::vector<Enemy> enemies{};
	std::vector<EnemyBullet> bullets{};
	int HP = 1;
	int attack = 1;
	TypeEnemy type;
	bool isAlive = true;
	bool phase2 = false;
	bool right = false;
	void enemyShoot(bool& enCours, int hauteur, Player& player, TypeScreen& screen);
	void enemyMovement(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen, Player player);
	bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);
	bool collision(int a, int b);
};

