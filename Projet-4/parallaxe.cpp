#include "parallaxe.h"


void parallaxe(SDL_Renderer* rendu, assets& f, Parallaxe& p, float vitesse, float dt, TypeScreen screen)
{
    if (screen != Pause)
    {
        f.fondGame_.y -= vitesse * dt * 0.2;
        p.fond_.y -= vitesse * dt * 0.2;
        f.border1_.y -= vitesse * dt * 0.5;
        p.border1_.y -= vitesse * dt * 0.5;
        f.border2_.y -= vitesse * dt * 0.5;
        p.border2_.y -= vitesse * dt * 0.5;
        f.fondMenu_.y -= vitesse * dt * 0.2;
        p.fondMenu_.y -= vitesse * dt * 0.2;
        if (f.fondGame_.y <= -900)
        {
            f.fondGame_.y = 900;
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
        if (f.fondMenu_.y <= -900)
        {
            f.fondMenu_.y = 900;
        }
        if (p.fondMenu_.y <= -900)
        {
            p.fondMenu_.y = 900;
        }
    }
}
