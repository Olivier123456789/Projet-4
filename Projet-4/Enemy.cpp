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
        if (enemies[i].isAlive && screen != Pause)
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
                bullets[i].balle.y -= 7;
            }
            if (enemies[i].type == Boss && player.kills == enemies.size() - 1)
            {
                bossShoot(enCours, i, player, screen);
            }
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
                enCours = false;
            }
        }
    }
}

void Enemy::bossShoot(bool& enCours, int i, Player& player, TypeScreen& screen)
{
    if (enemies[i].phase2 && enemies[i].notphase2)
    {
        bosscount += 2;
        enemies[i].notphase2 == false;
        for (int j = 0; j < bosscount; ++j)
        {
            if (bossbullets.size() < bosscount && j >= bosscount-2)
            {
                EnemyBullet balle({ (j + 1) * 100, enemies[i].enemy.y, 32.0f, 32.0f }, false);
                bossbullets.push_back(balle);
                bossbullets[j].dir = 1;
            }
        }
    }
    for (int j = 0; j < bosscount; ++j)
    {
        if (bossbullets.size() < bosscount)
        {
            EnemyBullet balle({ (j + 1) * 100, enemies[i].enemy.y, 32.0f, 32.0f }, false);
            bossbullets.push_back(balle);
            bossbullets[j].dir = 1;
        }
        if (bossbullets[j].balle.y <= 0 || seRecouvrent(bossbullets[j].balle, player.player))
        {
            bossbullets[j].hasHit = true;
        }
        if (bossbullets[j].hasHit)
        {
            bossbullets[j].balle.y = enemies[i].enemy.y;
            bossbullets[j].hasHit = false;
        }
        if (bossbullets[j].balle.x <= 25 || bossbullets[j].balle.x + bossbullets[j].balle.w >= 675)
        {
            bossbullets[j].dir = -(bossbullets[j].dir);
        }
        bossbullets[j].balle.y -= 7;
        bossbullets[j].balle.x -= 7 * bossbullets[j].dir;
        if (seRecouvrent(bossbullets[j].balle, player.player) && bossbullets[j].hasHit == false)
        {
            player.HP -= enemies[i].attack;
            bossbullets[j].hasHit = true;
            if (player.HP <= 0)
            {
                player.isAlive = false;
                screen = GameOver;
                enCours = false;
            }
        }
    }

    
}

void Enemy::enemyMovement(float dt, int largeur, int hauteur, float vitesse, bool& enCours, TypeScreen& screen, Player player)
{
    for (int i = 0; i < enemies.size(); ++i)
    {
        if (enemies[i].isAlive)
        {
            if (screen != Pause)
            {
                if (enemies[i].enemy.y <= 0 || seRecouvrent(enemies[i].enemy, player.player))
                {
                    screen = GameOver;
                    enCours = false;
                }
                if (enemies[i].type == Type1)
                {
                    enemies[i].enemy.y -= 0.2f * vitesse * dt;
                }
                if (enemies[i].type == Type2 && !enemies[i].right || enemies[i].type == Boss && !enemies[i].right)
                {
                    enemies[i].enemy.x -= 0.3f * vitesse * dt;
                }
                if (enemies[i].type == Type2 && enemies[i].right || enemies[i].type == Boss && enemies[i].right)
                {
                    enemies[i].enemy.x += 0.3f * vitesse * dt;
                }
                if (enemies[i].type == Type2 && enemies[i].enemy.x <= 25 ||
                    enemies[i].type == Boss && enemies[i].enemy.x <= 25)
                {
                    enemies[i].right = true;
                }
                else if (enemies[i].type == Type2 && enemies[i].enemy.x >= largeur - enemies[i].enemy.w - 25 || 
                    enemies[i].type == Boss && enemies[i].enemy.x >= largeur - enemies[i].enemy.w - 25)
                {
                    enemies[i].right = false;
                }
                if (enemies[i].type == Type3)
                {
                    enemies[i].enemy.y -= 0.1f * vitesse * dt;
                }
                else if (enemies[i].type == Boss && enemies[i].phase2)
                {
                    vitesse = 400.0f;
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
