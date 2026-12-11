#include "Jeu.h"
#include "affichage.h"
#include <SDL3/SDL_main.h>

int main(int, char**)
{
    
    constexpr int largeur = 700;
    constexpr int hauteur = 900;
    
	assets asset;
	Parallaxe parallax;
    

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

    std::vector<SDL_Texture*> texture{};
    chargerImages(rendu, texture);

    Jeu jeu;
	TypeScreen screen = Game;
    int num = 0;
	int numenemy = 0;
    int vagues = 2;
    
    constexpr float vitesse = 240.0f; // pixels par seconde
    Uint64 precedent = SDL_GetTicksNS();
    
    for (int i = 0; i < vagues; ++i)
    {
        if (i == 0)
        {
            std::string file = "assets/Vague1.txt";
            jeu.lectureFichier(file);
        }
        else
        {
            std::string file = "assets/Vague2.txt";
            jeu.lectureFichier(file);
        }
        bool enCours = true;
        while (enCours) {

            const std::string infoScore = "SCORE : " + std::to_string(jeu.player.score);

            const Uint64 maintenant = SDL_GetTicksNS();
            const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
            precedent = maintenant;

            const bool* touches = SDL_GetKeyboardState(nullptr);
            float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
            float dy = 0.0f;
            const float longueur = std::sqrt(dx * dx);

            jeu.gameplay(dt, largeur, hauteur, vitesse, num, numenemy, touches, longueur, dx, enCours, screen);

            if (!enCours) break;

            if (!dessiner(rendu, jeu, asset, parallax, texture, screen)) {
                SDL_Log("Erreur lors du rendu : %s", SDL_GetError());
                enCours = false;
                break;
            }
            parallaxe(rendu, asset, parallax, vitesse, dt);
            SDL_Delay(16);
        }
        if (jeu.player.victories == vagues)
        {
            screen = Victory;
        }
        else if (screen == GameOver)
        {
            dessinerDefaite(rendu, asset);
            SDL_Delay(5000);
        }
        else if (screen == Victory)
        {
            dessinerVictoire(rendu, asset);
            SDL_Delay(5000);
        }
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
