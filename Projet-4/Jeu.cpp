#include "Jeu.h"

bool Jeu::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

bool Jeu::collision(int a, int b, std::vector<Enemy&> enemy)
{
	return seRecouvrent(enemy[a].enemy, enemy[b].enemy);
}

void Jeu::gameplay(float dt, int largeur, int hauteur, float vitesse, int num,int numenemy, const bool* touches, float longueur, float dx, bool& enCours, TypeScreen& screen, EnemyBullet& enemybullet)
{
    const auto cooldown = std::chrono::seconds(2);
    auto last_used = Clock::now() - cooldown;
	int maxBullet = 3;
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
			while (screen == Pause)
			{
				while (SDL_PollEvent(&e)) {
					if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
					{
						enCours = false;
						screen = GameOver;
					}
					if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_E)
					{
						screen = Game;
					}
				}
			}
        }
        if (touches[SDL_SCANCODE_UP])
        {
            player.player.y = 35.0f;
        }
        if (touches[SDL_SCANCODE_DOWN])
        {
            player.player.y = 105.0f;
        }
        if (touches[SDL_SCANCODE_SPACE] && !e.key.repeat && canshoot)
        {
			int bulletCount = 0;
			if (bullet.size() < maxBullet) {
				Bullet balle({ player.player.x, player.player.y, 32.0f, 32.0f }, false);
				bullet.push_back(balle);
				bullet[bullet.size() - 1].hasHit = false;
			}
			for (int i = 0; i < bullet.size(); ++i)
			{
				if (bullet[i].hasHit && bulletCount == 0)
				{
					bullet[i].balle.x = player.player.x;
					bullet[i].balle.y = player.player.y;
                    bulletCount = +1;
					bullet[i].hasHit = false;
				}
			}
        }
	}
	//if (dx < 0.0f) {
 //       player.player.x = player.player.x + player.player.w;
 //       player.player.w = -(player.player.w);
	//}
	//else if (dx > 0.0f) {
 //       player.player.x = player.player.x + player.player.w;
 //       player.player.w = -(player.player.w);
	//}
	enemyShoot(enCours, hauteur,screen);
	enemyMovement(dt, largeur, hauteur, vitesse, enCours, screen);
    if (longueur > 0.0f) {
        player.player.x += dx / longueur * vitesse * dt;
    }
    player.player.x = std::clamp(player.player.x, 25.0f, largeur - player.player.w - 25.0f);
    player.player.y = std::clamp(player.player.y, 0.0f, hauteur - player.player.h);
	for (int i = 0; i < bullet.size(); ++i)
	{
		if (bullet[i].hasHit == false)
		{
			bullet[i].balle.y += 7;
		}
		if (bullet[i].balle.y >= hauteur)
		{
			bullet[i].hasHit = true;
		}
	}
    for (int i = 0; i < enemy.size(); ++i) {
        for (int j = 0; j < bullet.size(); ++j)
        {
            if (bullet.size() > 0 && bullet[j].hasHit == false)
            {
                if (seRecouvrent(bullet[j].balle, enemy[i].enemy) && num == 0 && enemy[i].isAlive)
                {
                    bullet[j].hasHit = true;
                    enemy[i].HP -= 1;
                    if (enemy[i].HP <= 0)
                    {
                        enemy[i].isAlive = false;
                        player.kills += 1;
                        player.score += 100;
                    }
                }
                if (player.kills == enemy.size())
                {
                    //screen = Victory;
                    player.victories += 1;
                    num = 0;
                    numenemy = 0;
                    bullet.clear();
                    enemybullet.clear();
                    enemy.clear();
                    player.kills = 0;
                    enCours = false;
                }
                else if (bullet[j].balle.y + bullet[j].balle.h >= 900 && num == 0)
                {
                    bullet[j].hasHit = true;
                }
            }
        }
    }
}

//void Jeu::enemyShoot(bool& enCours, int hauteur, TypeScreen& screen)
//{
//    for (int i = 0; i < enemy.size(); ++i)
//    {
//        if (enemyBullet.size() < enemy.size())
//        {
//            EnemyBullet balle({ enemy[i].enemy.x, enemy[i].enemy.y, 32.0f, 32.0f }, false);
//            enemyBullet.push_back(balle);
//        }
//        if (enemyBullet[i].balle.y <= 0 && enemy[i].isAlive || seRecouvrent(enemyBullet[i].balle, player.player) && enemy[i].isAlive)
//        {
//            enemyBullet[i].hasHit = true;
//        }
//        if (enemyBullet[i].hasHit == true && enemy[i].isAlive)
//        {
//            enemyBullet[i].balle.x = enemy[i].enemy.x;
//            enemyBullet[i].balle.y = enemy[i].enemy.y;
//            enemyBullet[i].hasHit = false;
//        }
//        else if (enemy[i].isAlive)
//        {
//            enemyBullet[i].balle.y -= 7;
//        }
//        else if (!enemy[i].isAlive)
//        {
//            enemyBullet[i].balle = { 0, 0, 0, 0 };
//        }
//        if (seRecouvrent(enemyBullet[i].balle, player.player) && enemyBullet[i].hasHit == false)
//        {
//            player.HP -= enemy[i].attack;
//            enemyBullet[i].hasHit = true;
//            if (player.HP <= 0)
//            {
//                player.isAlive = false;
//                screen = GameOver;
//                enCours = false;
//            }
//        }
//    }
//}

//void Jeu::enemyMovement(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen)
//{
//	for (int i = 0; i < enemy.size(); ++i)
//	{
//        if (enemy[i].isAlive)
//        {
//            if (enemy[i].enemy.y <= 0 || seRecouvrent(enemy[i].enemy, player.player))
//            {
//                screen = GameOver;
//                enCours = false;
//            }
//            if (enemy[i].type == Type1)
//            {
//                enemy[i].enemy.y -= 0.2f * vitesse * dt;
//            }
//            if (enemy[i].type == Type2 && !enemy[i].right)
//            {
//                enemy[i].enemy.x -= 0.3f * vitesse * dt;
//            }
//            if (enemy[i].type == Type2 && enemy[i].right)
//            {
//                enemy[i].enemy.x += 0.3f * vitesse * dt;
//            }
//            if (enemy[i].type == Type2 && enemy[i].enemy.x <= 25)
//            {
//                enemy[i].right = true;
//            }
//            else if (enemy[i].type == Type2 && enemy[i].enemy.x >= largeur - enemy[i].enemy.w - 25)
//            {
//                enemy[i].right = false;
//            }
//			if (enemy[i].type == Type3 && !enemy[i].phase2)
//			{
//				enemy[i].enemy.y -= 0.1f * vitesse * dt;
//			}
//            else if (enemy[i].type == Type3 && enemy[i].phase2)
//            {
//                enemy[i].enemy.y -= 0.2f * vitesse * dt;
//            }
//            if (enemy[i].type == Type3 && enemy[i].HP <= 5)
//            {
//                enemy[i].attack = 5;
//                enemy[i].phase2 = true;
//            }
//        }
//	}
//}

void Jeu::lectureFichier(std::string file, std::vector<Enemy&> enemy)
{
	std::string fileName = file;
	std::ifstream fichier(fileName);
	if (fichier.is_open())
	{
        int num = 0;
        int nummax = 0;
        int xenemy = 0;
        int yenemy = 0;
        int typeenemey = 0;
        std::string mot;
        fichier >> mot;
        if (std::stoi(mot) != NAN) nummax = std::stoi(mot);
        std::cout << nummax;
        while (fichier >> mot && num < nummax) {
            if (mot == "type") {
                fichier >> mot;
				typeenemey = std::stoi(mot) - 1;
                std::cout << "Type de l'ennemi lu depuis le fichier : " << typeenemey << std::endl;
            }
            if (mot == "x"){
				fichier >> xenemy;
				std::cout << "Position x du carre lue depuis le fichier : " << xenemy << std::endl;
			}
            if (mot == "y") {
                fichier >> yenemy;
                std::cout << "Position y du carre lue depuis le fichier : " << yenemy << std::endl;
                enemy.push_back({ static_cast<float>(xenemy), static_cast<float>(yenemy), 25.0f, 50.0f });
				enemy[num].type = static_cast<TypeEnemy>(typeenemey);
				if (enemy[num].type == Type1) {
					enemy[num].HP = 1;
				}
				else if (enemy[num].type == Type2) {
					enemy[num].HP = 2;
				}
				else if (enemy[num].type == Type3) {
					enemy[num].HP = 12;
					enemy[num].attack = 2;
					enemy[num].enemy.w = 50.0f;
					enemy[num].enemy.h = 100.0f;
				}
                if (enemy[num].enemy.x < 25.0f) {
                    enemy[num].enemy.x = 25.0f;
                }
                else if (enemy[num].enemy.x > 700.0f - enemy[num].enemy.w - 25.0f) {
                    enemy[num].enemy.x = 700.0f - enemy[num].enemy.w - 25.0f;
                }
				if (enemy[num].enemy.y < 500.0f) {
					enemy[num].enemy.y = 900.0f - enemy[num].enemy.h; 
				}
				else if (enemy[num].enemy.y > 900.0f - enemy[num].enemy.h) {
					enemy[num].enemy.y = 900.0f - enemy[num].enemy.h;
				}
				xenemy = 0;
                yenemy = 0;
                typeenemey = 0;
                num += 1;
			}
        }
		fichier.close();
	}
	else
	{
		std::cout << "Impossible d'ouvrir le fichier " << fileName << std::endl;
	}
}
