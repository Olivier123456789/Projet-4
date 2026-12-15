#include "Player.h"
#include "Enemy.h"

void Player::playerMovement(const bool* touches, bool& enCours, TypeScreen& screen)
{
	int maxbullet = 100;
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
		{
			screen = GameOver;
			enCours = false;
		}
		if (touches[SDL_SCANCODE_E])
		{
			screen = Pause;
			//while (screen == Pause)
			//{
			//	while (SDL_PollEvent(&e)) {
			//		if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
			//		{
			//			enCours = false;
			//			screen = GameOver;
			//		}
			//		if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_E)
			//		{
			//			screen = Game;
			//		}
			//	}
			//}
		}
		if (touches[SDL_SCANCODE_UP])
		{
			player.y = 35.0f;
		}
		if (touches[SDL_SCANCODE_DOWN])
		{
			player.y = 105.0f;
		}
		if (touches[SDL_SCANCODE_SPACE] && !e.key.repeat && canshoot)
		{
			int bulletCount = 0;
			if (bullets.size() < maxbullet) {
				Bullet balle({ player.x, player.y, 32.0f, 32.0f }, false);
				bullets.push_back(balle);
				bullets[bullets.size() - 1].hasHit = false;
			}
			for (int i = 0; i < bullets.size(); ++i)
			{
				if (bullets[i].hasHit && bulletCount == 0)
				{
					bullets[i].balle.x = player.x;
					bullets[i].balle.y = player.y;
					bulletCount = +1;
					bullets[i].hasHit = false;
				}
			}
		}
	}
}

void Player::playerShoot(int hauteur, int num, int numenemy, bool& enCours, Enemy& enemy)
{
	for (int i = 0; i < bullets.size(); ++i)
	{
		if (bullets[i].hasHit == false)
		{
			bullets[i].balle.y += 7;
		}
		if (bullets[i].balle.y >= hauteur)
		{
			bullets[i].hasHit = true;
		}
	}
	for (int i = 0; i < enemy.enemies.size(); ++i) {
		for (int j = 0; j < bullets.size(); ++j)
		{
			if (enemy.bullets.size() > 0 && bullets[j].hasHit == false)
			{
				if (seRecouvrent(bullets[j].balle, enemy.enemies[i].enemy) && num == 0 && enemy.enemies[i].isAlive)
				{
					if (enemy.enemies[i].type != Boss || enemy.enemies[i].type == Boss && kills == enemy.enemies.size() - 1)
					{
						bullets[j].hasHit = true;
						enemy.enemies[i].HP -= attack;
						if (enemy.enemies[i].HP <= 0)
						{
							enemy.enemies[i].isAlive = false;
							kills += 1;
							score += 100;
						}
					}
				}
				if (kills == enemy.enemies.size())
				{
					victories += 1;
					num = 0;
					numenemy = 0;
					enemy.bullets.clear();
					bullets.clear();
					enemy.enemies.clear();
					kills = 0;
					enCours = false;
				}
				else if (bullets[j].balle.y + bullets[j].balle.h >= 900 && num == 0)
				{
					bullets[j].hasHit = true;
				}
			}
		}
	}
}

bool Player::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
	return a.x < b.x + b.w && a.x + a.w > b.x &&
		a.y < b.y + b.h && a.y + a.h > b.y;
}
