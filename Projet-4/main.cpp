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
    if (!SDL_CreateWindowAndRenderer("Bug Extermination", largeur, hauteur,
        0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    std::vector<SDL_Texture*> texture{};
    chargerImages(rendu, texture);

    Jeu jeu;
    Menuplay menu{ asset.pButton,true,asset.qButton,false };
    Menupause menuP({ 300, 400, 200, 50 }, true, { 300, 500, 200, 50 }, false);
	TypeScreen screen = Menu;
    std::string dossier;
    int vagues = 3;
    int niveaux = 2;
    
    constexpr float vitesse = 240.0f; 
    Uint64 precedent = SDL_GetTicksNS();

    for (int j = 0; j < niveaux; ++j)
    {
        jeu.loadLevel(j, dossier, screen);
        for (int i = 0; i < vagues; ++i)
        {
            jeu.loadWave(i, dossier, screen);



            bool enCours = true;
            while (enCours) {

                const std::string infoScore = "SCORE : " + std::to_string(jeu.player.score);

                const Uint64 maintenant = SDL_GetTicksNS();
                const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
                precedent = maintenant;
                if (screen == Menu)
                {
                    menuDemarrer(enCours, menu, screen);
                }
                if (screen == Pause)
                {
                    menuPause(enCours, menuP, screen);
				}
                if (screen == Game)
                {
                    jeu.gameplay(dt, largeur, hauteur, vitesse, enCours, screen);
                }


                if (!enCours) break;

                if (!dessiner(rendu, jeu, asset, parallax, texture, screen, menu, menuP, jeu.player.dx)) {
                    SDL_Log("Erreur lors du rendu : %s", SDL_GetError());
                    enCours = false;
                    break;
                }
                parallaxe(rendu, asset, parallax, vitesse, dt, screen);
                SDL_Delay(16);


            }
            if (jeu.player.victories == vagues * niveaux)
            {
                dessinerVictoire(rendu, asset);
                SDL_Delay(10000);
            }
        }
    }
    
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
