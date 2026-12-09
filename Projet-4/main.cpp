#include "Jeu.h"
#include "affichage.h"
#include <SDL3/SDL_main.h>

int main(int, char**)
{
    
    constexpr int largeur = 700;
    constexpr int hauteur = 900;
    SDL_FRect fond_{ 0,0,largeur,hauteur };
    SDL_FRect border1_{ -675,0,largeur,hauteur };
    SDL_FRect border2_{ 675,0,largeur,hauteur };
    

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

    Jeu jeu;

    int num = 0;
	int numenemy = 0;
    int score = 0;
    constexpr float vitesse = 240.0f; // pixels par seconde
    Uint64 precedent = SDL_GetTicksNS();
    jeu.lectureFichier();


    bool enCours = true;
    while (enCours) {

        const std::string infoScore = "SCORE : " + std::to_string(score);

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;

        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        float dy = 0.0f;
        const float longueur = std::sqrt(dx * dx);
        
		jeu.gameplay(dt, largeur, hauteur, vitesse, score, num, touches, longueur, dx, enCours);

        if (!enCours) break;

		if (!dessiner(rendu, jeu, fond_, border1_, border2_, texture)) {
			SDL_Log("Erreur lors du rendu : %s", SDL_GetError());
			enCours = false;
            break;
		}
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
