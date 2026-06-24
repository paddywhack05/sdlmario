#include "../include/enemy.h"
#include "../include/game.h"
void addEnemy(Enemy enemy){
    memcpy(&gameState.tempSprites[gameState.currentSpriteIndex],&enemy,sizeof(Enemy));
}