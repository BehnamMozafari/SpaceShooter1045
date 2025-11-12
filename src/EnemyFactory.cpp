#include "EnemyFactory.hpp"
#include "splashkit.h"
#include "utils.hpp"

Enemy *EnemyFactory::CreateRandomEnemy(Player *player_target)
{
    int side = rnd(3);
    point_2d position;
    double rotation;

    switch (side)
    {
    case 0: // Top
        position = {(double)rnd(kScreenWidth), -50};
        rotation = rnd(70, 110);
        break;
    case 1: // Left
        position = {-50, (double)rnd(kScreenHeight)};
        rotation = rnd(-20, 20);
        break;
    case 2: // Right
        position = {kScreenWidth + 50, (double)rnd(kScreenHeight)};
        rotation = rnd(160, 200);
        break;
    }

    int random_number = rnd(0, 9);

    if (random_number < 7)
    {
        return new Enemy(position, rotation);
    }
    else if (random_number < 8)
    {
        return new HomingEnemy(position, player_target);
    }
    else
    {
        return new RotatingEnemy(position);
    }
}