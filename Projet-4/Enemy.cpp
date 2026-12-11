#include "Enemy.h"

void Enemy::enemyShoot(bool& enCours, int hauteur, TypeScreen& screen)
{
    for (int i = 0; i < enemy.size(); ++i)
    {
        if (enemyBullet.size() < enemy.size())
        {
            EnemyBullet balle({ enemy[i].enemy.x, enemy[i].enemy.y, 32.0f, 32.0f }, false);
            enemyBullet.push_back(balle);
        }
        if (enemyBullet[i].balle.y <= 0 && enemy[i].isAlive || seRecouvrent(enemyBullet[i].balle, player.player) && enemy[i].isAlive)
        {
            enemyBullet[i].hasHit = true;
        }
        if (enemyBullet[i].hasHit == true && enemy[i].isAlive)
        {
            enemyBullet[i].balle.x = enemy[i].enemy.x;
            enemyBullet[i].balle.y = enemy[i].enemy.y;
            enemyBullet[i].hasHit = false;
        }
        else if (enemy[i].isAlive)
        {
            enemyBullet[i].balle.y -= 7;
        }
        else if (!enemy[i].isAlive)
        {
            enemyBullet[i].balle = { 0, 0, 0, 0 };
        }
        if (seRecouvrent(enemyBullet[i].balle, player.player) && enemyBullet[i].hasHit == false)
        {
            player.HP -= enemy[i].attack;
            enemyBullet[i].hasHit = true;
            if (player.HP <= 0)
            {
                player.isAlive = false;
                screen = GameOver;
                enCours = false;
            }
        }
    }
}

void Enemy::enemyMovement(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen)
{
    for (int i = 0; i < enemy.size(); ++i)
    {
        if (enemy[i].isAlive)
        {
            if (enemy[i].enemy.y <= 0 || seRecouvrent(enemy[i].enemy, player.player))
            {
                screen = GameOver;
                enCours = false;
            }
            if (enemy[i].type == Type1)
            {
                enemy[i].enemy.y -= 0.2f * vitesse * dt;
            }
            if (enemy[i].type == Type2 && !enemy[i].right)
            {
                enemy[i].enemy.x -= 0.3f * vitesse * dt;
            }
            if (enemy[i].type == Type2 && enemy[i].right)
            {
                enemy[i].enemy.x += 0.3f * vitesse * dt;
            }
            if (enemy[i].type == Type2 && enemy[i].enemy.x <= 25)
            {
                enemy[i].right = true;
            }
            else if (enemy[i].type == Type2 && enemy[i].enemy.x >= largeur - enemy[i].enemy.w - 25)
            {
                enemy[i].right = false;
            }
            if (enemy[i].type == Type3 && !enemy[i].phase2)
            {
                enemy[i].enemy.y -= 0.1f * vitesse * dt;
            }
            else if (enemy[i].type == Type3 && enemy[i].phase2)
            {
                enemy[i].enemy.y -= 0.2f * vitesse * dt;
            }
            if (enemy[i].type == Type3 && enemy[i].HP <= 5)
            {
                enemy[i].attack = 5;
                enemy[i].phase2 = true;
            }
        }
    }
}

bool Enemy::seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
        a.y < b.y + b.h && a.y + a.h > b.y;
}
