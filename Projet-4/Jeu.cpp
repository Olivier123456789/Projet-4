#include "Jeu.h"

bool Jeu::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

void Jeu::gameplay(float dt, int largeur, int hauteur, float vitesse, int& score, int num, const bool* touches, float longueur, float dx, bool& enCours)
{
    const auto cooldown = std::chrono::seconds(2);
    auto last_used = Clock::now() - cooldown;
    SDL_Event e;
	while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE)) {
                   enCours = false;
                }
        if (touches[SDL_SCANCODE_UP])
        {
            carre.y = 35.0f;
        }
        if (touches[SDL_SCANCODE_DOWN])
        {
            carre.y = 105.0f;
        }
        if (touches[SDL_SCANCODE_SPACE] && !e.key.repeat && canshoot)
        {
            int bulletCount = 0;
            for (int i = 0; i < bullet.size(); ++i)
            {
                //if (bulletCount == 0 && (bullet[i].balle.y > hauteur || bullet[i].hasHit))
                //{
                //	bullet[i].balle = { carre.x, carre.y, 5.0f, 5.0f };
       //             bulletCount += 1;
                //}
            }
            if (bulletCount == 0)
            {
                Bullet balle({ carre.x, carre.y, 32.0f, 32.0f }, false);
                bullet.push_back(balle);
                bullet[0].hasHit = false;
                canshoot = false;
                //lectureFichier();
            }
            else
            {
                return;
            }
        }
	}
    if (longueur > 0.0f) {
        carre.x += dx / longueur * vitesse * dt;
    }
    carre.x = std::clamp(carre.x, 0.0f, largeur - carre.w);
    carre.y = std::clamp(carre.y, 0.0f, hauteur - carre.h);
    if (!canshoot)
    {
        canshoot = true;
    }
	for (int i = 0; i < bullet.size(); ++i)
	{
		if (bullet[i].hasHit == false)
		{
			bullet[i].balle.y += 7;
		}
	}
}

void Jeu::lectureFichier()
{
	std::string fileName = "assets/Vague1.txt";
	std::ifstream fichier(fileName);
	if (fichier.is_open())
	{
        int num = 0;
        int nummax = 0;
        int xenemy = 0;
        int yenemy = 0;
        std::string mot;
        fichier >> mot;std::cout << mot << std::endl;
        if (std::stoi(mot) != NAN) nummax = std::stoi(mot);
        std::cout << nummax;
        while (fichier >> mot && num < nummax) {
            if (mot == "x"){
				fichier >> xenemy;
				std::cout << "Position x du carre lue depuis le fichier : " << xenemy << std::endl;
			}
			if (mot == "y") {
				fichier >> yenemy;				
                std::cout << "Position y du carre lue depuis le fichier : " << yenemy << std::endl;
				enemy.push_back({ static_cast<float>(xenemy), static_cast<float>(yenemy), 25.0f, 50.0f });
				xenemy = 0;
                yenemy = 0;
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
