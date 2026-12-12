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

using Clock = std::chrono::steady_clock;

enum TypeEnemy
{
	Type1,
	Type2,
	Type3
};

enum TypeScreen
{
	Game,
	Pause,
	Victory,
	GameOver
};

struct Player
{
	SDL_FRect player = { 0, 0, 0, 0 };
	int HP = 10;
	int kills = 0;
	int score = 0;
	int  victories = 0;
	bool isAlive = true;
	bool isHit = false;
};

struct Enemy
{
	SDL_FRect enemy = {0, 0, 0, 0};
	int HP = 1;
	int attack = 1;
	TypeEnemy type;
	bool isAlive = true;
	bool phase2 = false;
	bool right = false;
};

struct Bullet
{
	SDL_FRect balle = { 0, 0, 0, 0 };
	bool hasHit = false;
};

struct EnemyBullet
{
	SDL_FRect balle = { 0, 0, 0, 0 };
	bool hasHit = false;
};

class Jeu
{
public:
	Player player{ 337.5f, 105.0f, 25.0f, 50.0f };
	SDL_FRect point{ 70.5f, 800.0f, 75.0f, 30.0f };
	std::vector<SDL_FRect> platformes{ {0.0f,85.0f, 900.0f, 2.0f}, {0.0f,155.0f, 900.0f, 2.0f} };
	std::vector<Enemy> enemy{};
	std::vector<Bullet> bullet{};
	std::vector<EnemyBullet> enemyBullet{};
	void gameplay(float dt, int largeur, int hauteur, float vitesse, int num, int numeney, const bool* touches, float longueur, float dx, bool& enCours, TypeScreen& screen);
	void enemyShoot(bool& enCours, int hauteur, TypeScreen& screen);
	void enemyMovement(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen);
	void lectureFichier(std::string file);
	bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);
	bool collision(int a, int b);
	bool canshoot = true;
};

