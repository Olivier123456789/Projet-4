#include "assets.h"
#include <string>

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + nom;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}

void chargerImages(SDL_Renderer* rendu, std::vector<SDL_Texture*>& texture)
{
    SDL_Texture* fond = chargerImage(rendu, "Fond-1.png");
    SDL_Texture* Ledge = chargerImage(rendu, "Ledge.png");
    SDL_Texture* bulletPlayer = chargerImage(rendu, "pixil-frame-0.png");
    SDL_Texture* bulletEnemy = chargerImage(rendu, "pixel-fireball.png");
    SDL_Texture* player = chargerImage(rendu, "player-frame.png");
    SDL_Texture* playerlife = chargerImage(rendu, "playerLives.png");
    SDL_Texture* fondMenu = chargerImage(rendu, "FondMenu.png");
    SDL_Texture* enemy1 = chargerImage(rendu, "Enemy1.png");
    SDL_Texture* enemy2 = chargerImage(rendu, "Enemy2.png");
    SDL_Texture* enemy3 = chargerImage(rendu, "Enemy3.png");
    SDL_Texture* pButton = chargerImage(rendu, "pButton.png");
    SDL_Texture* pButton1 = chargerImage(rendu, "pButton1.png");
    SDL_Texture* qButton = chargerImage(rendu, "qButton.png");
    SDL_Texture* qButton1 = chargerImage(rendu, "qButton1.png");
    SDL_Texture* rButton = chargerImage(rendu, "rButton.png");
    SDL_Texture* rButton1 = chargerImage(rendu, "rButton1.png");
    SDL_Texture* boss = chargerImage(rendu, "boss.png");

    texture.push_back(fond);
    texture.push_back(Ledge);
    texture.push_back(bulletPlayer);
    texture.push_back(bulletEnemy);
    texture.push_back(player);
    texture.push_back(playerlife);
    texture.push_back(fondMenu);
    texture.push_back(enemy1);
    texture.push_back(enemy2);
    texture.push_back(enemy3);
    texture.push_back(pButton);
    texture.push_back(pButton1);
    texture.push_back(qButton);
    texture.push_back(qButton1);
    texture.push_back(rButton);
    texture.push_back(rButton1);
    texture.push_back(boss);
}
