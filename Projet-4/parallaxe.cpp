#include "parallaxe.h"


void parallaxe(SDL_Renderer* rendu, assets& f, Parallaxe& p, float vitesse, float dt, TypeScreen screen)
{
    if (screen != Pause)
    {
        f.fond_.y -= vitesse * dt * 0.2;
        p.fond_.y -= vitesse * dt * 0.2;
        f.border1_.y -= vitesse * dt * 0.5;
        p.border1_.y -= vitesse * dt * 0.5;
        f.border2_.y -= vitesse * dt * 0.5;
        p.border2_.y -= vitesse * dt * 0.5;
        if (f.fond_.y <= -900)
        {
            f.fond_.y = 900;
        }
        if (f.border1_.y <= -900)
        {
            f.border1_.y = 900;
        }
        if (f.border2_.y <= -900)
        {
            f.border2_.y = 900;
        }
        if (p.fond_.y <= -900)
        {
            p.fond_.y = 900;
        }
        if (p.border1_.y <= -900)
        {
            p.border1_.y = 900;
        }
        if (p.border2_.y <= -900)
        {
            p.border2_.y = 900;
        }
    }
}
