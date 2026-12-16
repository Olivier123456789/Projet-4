#include "Enemy.h"
#include "Player.h"

void Enemy::enemyShoot(bool& enCours, int hauteur, Player& player, TypeScreen& screen)
{
    for (int i = 0; i < enemies.size(); ++i)
    {
        if (bullets.size() < enemies.size())
        {
            EnemyBullet balle({ enemies[i].enemy.x, enemies[i].enemy.y, 32.0f, 32.0f}, false);
            bullets.push_back(balle);
        }
        if (enemies[i].isAlive && screen != Pause || screen != Menu)
        {
            if (enemies[i].type != Boss || enemies[i].type == Boss && player.kills == enemies.size() - 1)
            {
                if (bullets[i].balle.y <= 0 || seRecouvrent(bullets[i].balle, player.player))
                {
                    bullets[i].hasHit = true;
                }
                if (bullets[i].hasHit == true && enemies[i].isAlive)
                {
                    bullets[i].balle.x = enemies[i].enemy.x;
                    bullets[i].balle.y = enemies[i].enemy.y;
                    bullets[i].hasHit = false;
                }
            }
            bullets[i].balle.y -= 7;
        }
        else if (!enemies[i].isAlive || enemies[i].type == Boss && player.kills < enemies.size() - 1)
        {
            bullets[i].balle = { 0, 0, 0, 0 };
        }
        if (seRecouvrent(bullets[i].balle, player.player) && bullets[i].hasHit == false)
        {
            player.HP -= enemies[i].attack;
            bullets[i].hasHit = true;
            if (player.HP <= 0)
            {
                player.isAlive = false;
                screen = GameOver;
            }
        }
    }
}

void Enemy::enemyMovement(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen, Player player)
{
    if(screen != Menu)
    { 
        for (int i = 0; i < enemies.size(); ++i)
        {
            if (enemies[i].isAlive)
            {
                if (enemies[i].enemy.y <= 0 || seRecouvrent(enemies[i].enemy, player.player))
                {
                    screen = GameOver;
                }
                if (enemies[i].type == Type1 && screen != Pause || screen != Menu)
                {
                    enemies[i].enemy.y -= 0.2f * vitesse * dt;
                }
                if (enemies[i].type == Type2 && !enemies[i].right && screen != Pause || screen != Menu)
                {
                    enemies[i].enemy.x -= 0.3f * vitesse * dt;
                }
                if (enemies[i].type == Type2 && enemies[i].right && screen != Pause || screen != Menu)
                {
                    enemies[i].enemy.x += 0.3f * vitesse * dt;
                }
                if (enemies[i].type == Type2 && enemies[i].enemy.x <= 25)
                {
                    enemies[i].right = true;
                }
                else if (enemies[i].type == Type2 && enemies[i].enemy.x >= largeur - enemies[i].enemy.w - 25)
                {
                    enemies[i].right = false;
                }
                if (enemies[i].type == Type3 && screen != Pause || screen != Menu)
                {
                    enemies[i].enemy.y -= 0.1f * vitesse * dt;
                }
                if (enemies[i].type == Boss && !enemies[i].phase2 && screen != Pause || screen != Menu)
                {
                    enemies[i].enemy.y -= 0.1f * vitesse * dt;
                }
                else if (enemies[i].type == Boss && enemies[i].phase2 && screen != Pause || screen != Menu)
                {
                    enemies[i].enemy.y -= 0.3f * vitesse * dt;
                }
                if (enemies[i].type == Boss && enemies[i].HP <= 10)
                {
                    enemies[i].attack = 5;
                    enemies[i].phase2 = true;
                }
            }
        }
    }
}

bool Enemy::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}

bool Enemy::collision(int a, int b)
{
    return seRecouvrent(enemies[a].enemy, enemies[b].enemy);
}
