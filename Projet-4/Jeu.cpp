#include "Jeu.h"

bool Jeu::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

void Jeu::gameplay(float dt, int largeur, int hauteur, float vitesse,bool& enCours, TypeScreen& screen)
{
    const auto cooldown = std::chrono::seconds(2);
    auto last_used = Clock::now() - cooldown;

    const bool* touches = SDL_GetKeyboardState(nullptr);
    player.dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
    player.dy = 0.0f;
    const float longueur = std::sqrt(player.dx * player.dx);

    player.playerMovement(touches, enCours, screen);
    enemy.enemyShoot(enCours, hauteur, player, screen);
    enemy.enemyMovement(dt, largeur, hauteur, vitesse, enCours, screen, player);
    if (longueur > 0.0f && screen != Pause) {
        player.player.x += player.dx / longueur * vitesse * dt;
    }
    player.player.x = std::clamp(player.player.x, 25.0f, largeur - player.player.w - 25.0f);
    player.player.y = std::clamp(player.player.y, 0.0f, hauteur - player.player.h);
    player.playerShoot(hauteur, enCours, enemy, screen);
}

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
                    enemy.enemies[num].HP = 6;
                    enemy.enemies[num].attack = 2;
                    enemy.enemies[num].enemy.w = 35.0f;
                    enemy.enemies[num].enemy.h = 75.0f;
                }
                if (enemy.enemies[num].type == Boss)
                {
                    enemy.enemies[num].HP = 20;
                    enemy.enemies[num].attack = 3;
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

void Jeu::loadLevel(int j, std::string& dossier, TypeScreen& screen)
{
    if (j == 0 && screen != GameOver)
    {
        dossier = "assets/Niveau1/";
    }
    else if (j == 1 && screen != GameOver)
    {
        dossier = "assets/Niveau2/";
    }
}

void Jeu::loadWave(int i,std::string dossier, TypeScreen& screen)
{
    if (i == 0 && screen != GameOver)
    {
        std::string file = dossier + "Vague1.txt";
        lectureFichier(file);
    }
    else if (i == 1 && screen != GameOver)
    {
        std::string file = dossier + "Vague2.txt";
        lectureFichier(file);
    }
    else if (i == 2 && screen != GameOver)
    {
        std::string file = dossier + "Vague3.txt";
        lectureFichier(file);
    }
}
