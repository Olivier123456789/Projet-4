#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

struct Enemy
{
    SDL_FRect enemy = { 0,0,0,0 };
    bool isAlive = true;
};

bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

bool hashit(const SDL_FRect& a)
{
    return 0;
}

int main(int, char**)
{
    constexpr int largeur = 700;
    constexpr int hauteur = 900;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Decouverte SDL", largeur, hauteur,
        0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_FRect carre{ 337.5f, 105.0f, 25.0f, 50.0f };
    std::vector<SDL_FRect> platformes{ {0.0f,85.0f, 900.0f, 2.0f}, {0.0f,155.0f, 900.0f, 2.0f} };
    std::vector<Enemy> enemy{ {337.5f,825.0f, 25.0f, 50.0f} };
    std::vector<SDL_FRect> bullet{};
    int num = 0;
	int numenemy = 0;
    constexpr float vitesse = 240.0f; // pixels par seconde
    Uint64 precedent = SDL_GetTicksNS();


    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT || (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_ESCAPE)) {
                enCours = false;
            }
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;

        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        float dy = 0.0f;
        const float longueur = std::sqrt(dx * dx);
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
            SDL_FRect balle{ carre.x, carre.y, 5.0f, 5.0f };
            bullet.push_back(balle);
        }
        if (longueur > 0.0f) {
            carre.x += dx / longueur * vitesse * dt;
        }
        carre.x = std::clamp(carre.x, 0.0f, largeur - carre.w);
        carre.y = std::clamp(carre.y, 0.0f, hauteur - carre.h);
        if (bullet.size() > num)
        {
            bullet[num].y += 7;
        }

        SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
        SDL_RenderClear(rendu);
        SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255);
        SDL_RenderFillRect(rendu, &carre);
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderFillRect(rendu, &platformes[0]);
        SDL_RenderFillRect(rendu, &platformes[1]);
        SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
        if (enemy[0].isAlive) {
            SDL_RenderFillRect(rendu, &enemy[0].enemy);
        }
        if (bullet.size() > 0 && num == 0)
        {
            SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
            SDL_RenderFillRect(rendu, &bullet[0]);
            if (seRecouvrent(bullet[0], enemy[0].enemy) && num == 0 && enemy[0].isAlive)
            {
                std::cout << "Collision!" << std::endl;
                num += 1;
                bullet.pop_back();
                enemy[0].isAlive = false;
            }
            else if (bullet[0].y + bullet[0].h >= hauteur && num == 0)
            {
                num += 1;
            }
        }
        if (num != 0)
        {
            bullet.pop_back();
            num = 0;
        }
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
