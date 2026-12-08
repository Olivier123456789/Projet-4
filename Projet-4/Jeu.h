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

using Clock = std::chrono::steady_clock;

struct Enemy
{
	SDL_FRect enemy = {0, 0, 0, 0};
	bool isAlive = true;
};

struct Bullet
{
	SDL_FRect balle = { 0, 0, 0, 0 };
	bool hasHit = false;
};

class Jeu
{
public:
	SDL_FRect carre{ 337.5f, 105.0f, 25.0f, 50.0f };
	SDL_FRect point{ 70.5f, 800.0f, 75.0f, 30.0f };
	std::vector<SDL_FRect> platformes{ {0.0f,85.0f, 900.0f, 2.0f}, {0.0f,155.0f, 900.0f, 2.0f} };
	std::vector<Enemy> enemy{ {337.5f,825.0f, 25.0f, 50.0f}, {500.5f,825.0f, 25.0f, 50.0f} };
	std::vector<Bullet> bullet{};
	void gameplay(float dt, int largeur, int hauteur, float vitesse, int& score, int num, const bool* touches, float longueur, float dx, bool& enCours);
	bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);
	bool canshoot = true;
};

