#include "Jeu.h"

bool Jeu::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

void Jeu::gameplay(float dt, int largeur, int hauteur, float vitesse, int& score, int num, const bool* touches, float longueur, float dx)
{
    if (touches[SDL_SCANCODE_UP])
    {
        carre.y = 35.0f;
    }
    if (touches[SDL_SCANCODE_DOWN])
    {
        carre.y = 105.0f;
    }
    if (touches[SDL_SCANCODE_SPACE])
    {
        if (bullet.size() > 0)
        {
            bullet.pop_back();
        }
        Bullet balle({ carre.x, carre.y, 5.0f, 5.0f }, false);
        bullet.push_back(balle);
        bullet[0].hasHit = false;
    }
    if (longueur > 0.0f) {
        carre.x += dx / longueur * vitesse * dt;
    }
    carre.x = std::clamp(carre.x, 0.0f, largeur - carre.w);
    carre.y = std::clamp(carre.y, 0.0f, hauteur - carre.h);
    if (bullet.size() > 0)
    {
        bullet[0].balle.y += 7;
    }
}
