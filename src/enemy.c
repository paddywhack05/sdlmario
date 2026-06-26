#include "../include/enemy.h"
#include "../include/game.h"
void addEnemy(int yIndex, int xIndex){
    SDL_Log("adddddd ennemmyy y:%d,x:%d",yIndex,xIndex);
    if(gameState.currentEnemyIndex>4){
        return;
    }
    Enemy enemy ={
        .x=(float)(xIndex*16),
        .y=(float)yIndex*16,
        .selectFrect=tileMap[yIndex][xIndex].tile_frect,
        .w=tileMap[yIndex][xIndex].tile_frect.w,
        .h=tileMap[yIndex][xIndex].tile_frect.h,
    };
    memcpy(&gameState.enemyList[gameState.currentEnemyIndex],&enemy,sizeof(Enemy));
    memset((void *)&tileMap[yIndex][xIndex],0,sizeof(meta_tile));
    gameState.currentEnemyIndex++;

}