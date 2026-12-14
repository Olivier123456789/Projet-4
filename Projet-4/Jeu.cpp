#include "Jeu.h"

bool Jeu::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

//bool Jeu::collision(int a, int b, std::vector<Enemy&> enemy)
//{
//	return seRecouvrent(enemy[a].enemy, enemy[b].enemy);
//}

void Jeu::gameplay(float dt, int largeur, int hauteur, float vitesse, int num,int numenemy, const bool* touches, float longueur, float dx, bool& enCours, TypeScreen& screen)
{
    const auto cooldown = std::chrono::seconds(2);
    auto last_used = Clock::now() - cooldown;
	//int maxBullet = 3;
 //   SDL_Event e;
	//while (SDL_PollEvent(&e)) {
 //       if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE)) 
 //       {
 //           screen = GameOver;
 //           enCours = false;
 //       }
 //       if (touches[SDL_SCANCODE_E])
 //       {
	//		screen = Pause;
	//		while (screen == Pause)
	//		{
	//			while (SDL_PollEvent(&e)) {
	//				if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
	//				{
	//					enCours = false;
	//					screen = GameOver;
	//				}
	//				if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_E)
	//				{
	//					screen = Game;
	//				}
	//			}
	//		}
 //       }
 //       if (touches[SDL_SCANCODE_UP])
 //       {
 //           player.player.y = 35.0f;
 //       }
 //       if (touches[SDL_SCANCODE_DOWN])
 //       {
 //           player.player.y = 105.0f;
 //       }
 //       if (touches[SDL_SCANCODE_SPACE] && !e.key.repeat && canshoot)
 //       {
	//		int bulletCount = 0;
	//		if (bullet.size() < maxBullet) {
	//			Bullet balle({ player.player.x, player.player.y, 32.0f, 32.0f }, false);
	//			bullet.push_back(balle);
	//			bullet[bullet.size() - 1].hasHit = false;
	//		}
	//		for (int i = 0; i < bullet.size(); ++i)
	//		{
	//			if (bullet[i].hasHit && bulletCount == 0)
	//			{
	//				bullet[i].balle.x = player.player.x;
	//				bullet[i].balle.y = player.player.y;
 //                   bulletCount = +1;
	//				bullet[i].hasHit = false;
	//			}
	//		}
 //       }
	//}
	//if (dx < 0.0f) {
 //       player.player.x = player.player.x + player.player.w;
 //       player.player.w = -(player.player.w);
	//}
	//else if (dx > 0.0f) {
 //       player.player.x = player.player.x + player.player.w;
 //       player.player.w = -(player.player.w);
    player.playerMovement(touches, enCours, screen);
	enemy.enemyShoot(enCours, hauteur, player, screen);
	enemy.enemyMovement(dt, largeur, hauteur, vitesse, enCours, screen, player);
    if (longueur > 0.0f) {
        player.player.x += dx / longueur * vitesse * dt;
    }
    player.player.x = std::clamp(player.player.x, 25.0f, largeur - player.player.w - 25.0f);
    player.player.y = std::clamp(player.player.y, 0.0f, hauteur - player.player.h);
	for (int i = 0; i < player.bullets.size(); ++i)
	{
		if (player.bullets[i].hasHit == false)
		{
			player.bullets[i].balle.y += 7;
		}
		if (player.bullets[i].balle.y >= hauteur)
		{
			player.bullets[i].hasHit = true;
		}
	}
    for (int i = 0; i < enemy.enemies.size(); ++i) {
        for (int j = 0; j < player.bullets.size(); ++j)
        {
            if (enemy.bullets.size() > 0 && player.bullets[j].hasHit == false)
            {
                if (seRecouvrent(player.bullets[j].balle, enemy.enemies[i].enemy) && num == 0 && enemy.enemies[i].isAlive)
                {
					player.bullets[j].hasHit = true;
					enemy.enemies[i].HP -= 1;
                    if (enemy.enemies[i].HP <= 0)
                    {
						enemy.enemies[i].isAlive = false;
                        player.kills += 1;
                        player.score += 100;
                    }
                }
                if (player.kills == enemy.enemies.size())
                {
                    //screen = Victory;
                    player.victories += 1;
                    num = 0;
                    numenemy = 0;
					enemy.bullets.clear();
					player.bullets.clear();
					enemy.enemies.clear();
                    player.kills = 0;
                    enCours = false;
                }
                else if (player.bullets[j].balle.y + player.bullets[j].balle.h >= 900 && num == 0)
                {
                    player.bullets[j].hasHit = true;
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

void Jeu::lectureFichier(std::string file)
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
				Enemy test({ (float)xenemy, (float)yenemy, 25.0f, 50.0f });
				enemy.enemies.push_back(test);
				enemy.enemies[num].type = static_cast<TypeEnemy>(typeenemey);
				if (enemy.enemies[num].type == Type1) {
					enemy.enemies[num].HP = 1;
				}
				else if (enemy.enemies[num].type == Type2) {
					enemy.enemies[num].HP = 2;
				}
				else if (enemy.enemies[num].type == Type3) {
					enemy.enemies[num].HP = 12;
					enemy.enemies[num].attack = 2;
					enemy.enemies[num].enemy.w = 50.0f;
					enemy.enemies[num].enemy.h = 100.0f;
				}
                if (enemy.enemies[num].enemy.x < 25.0f) {
					enemy.enemies[num].enemy.x = 25.0f;
                }
                else if (enemy.enemies[num].enemy.x > 700.0f - enemy.enemies[num].enemy.w - 25.0f) {
					enemy.enemies[num].enemy.x = 700.0f - enemy.enemies[num].enemy.w - 25.0f;
                }
				if (enemy.enemies[num].enemy.y < 500.0f) {
					enemy.enemies[num].enemy.y = 900.0f - enemy.enemies[num].enemy.h;
				}
				else if (enemy.enemies[num].enemy.y > 900.0f - enemy.enemies[num].enemy.h) {
					enemy.enemies[num].enemy.y = 900.0f - enemy.enemies[num].enemy.h;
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
