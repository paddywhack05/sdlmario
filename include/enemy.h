#ifndef ENEMY_H_
#define ENEMY_H_
#include "../include/enemy.h"
#include "../include/game.h"
enum enemyState{
    ALIVE,
    DEAD
};
enum enemyDirection{
    Enemy_Left=-1,
    Enemy_Right=1,
};
void addEnemy(int xIndex, int yIndex);
void stompGoomba(Player *mario,int i);
void DestroyEnemy(int index);
void enemyAI();
#endif