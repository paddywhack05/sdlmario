#ifndef ENEMY_H_
#define ENEMY_H_
#include "../include/enemy.h"
#include "../include/game.h"
enum enemyState{
    ALIVE,
    DEAD,
    SLIDING,
    SHELL,
};
enum enemyDirection{
    Enemy_Left=-1,
    Enemy_Right=1,
};
enum enemyTexture{
    MUSHROOM=1,
    FIREFLOWER,
    STAR,
    ONEUP,
};
enum layer{
    BACKGROUND,
    FOREGROUND,
};
extern int powerUpIndex;
void addEnemy(int xIndex, int yIndex);
void marioCollision(Player *mario,int index);
void DestroyEnemy(int index);
void enemyAI();
void SpawnPowerUp(Player *mario,int tileY, int tileX);
void SpawnStar(Player *mario,int tileY, int tileX);
#endif