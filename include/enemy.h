#ifndef ENEMY_H_
#define ENEMY_H_
#include "../include/enemy.h"
#include "../include/game.h"
enum enemyState{
    ALIVE,
    DEAD
};
void addEnemy(int xIndex, int yIndex);
void stompGoomba(int i);
void DestroyEnemy(int index);
#endif