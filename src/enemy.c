#include "../include/enemy.h"
#include "../include/game.h"
#include "../include/camera.h"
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
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=(float)(xIndex*16)+2,
        .hitBox.y=(float)(yIndex*16)+4,
    };
    memcpy(&gameState.enemyList[gameState.currentEnemyIndex],&enemy,sizeof(Enemy));
    memset((void *)&tileMap[yIndex][xIndex],0,sizeof(meta_tile));
    gameState.currentEnemyIndex++;

}
void stompGoomba(Player *mario,int index){
    //42
    mario->ySpeed = -4;
    gameState.enemyList[index].frames=0;
    gameState.enemyList[index].state=DEAD;
    gameState.enemyList[index].selectFrect.x=32;
}
void fillEnemyGaps(int removedIndex){
    if(removedIndex==gameState.currentEnemyIndex-1||gameState.currentEnemyIndex-1==0){
        return;
    }
    for(int i = removedIndex+1;i<gameState.currentEnemyIndex;i++){
        //gameState.tempSprites[i-1]=gameState.tempSprites[i];
        memcpy(&gameState.enemyList[i-1],&gameState.enemyList[i],sizeof(Enemy));
        memset(&gameState.enemyList[i],0,sizeof(Enemy));
    }
}
void DestroyEnemy(int index){
        memset((void *)&gameState.enemyList[index],0,sizeof(Enemy));
        fillEnemyGaps(index);
        gameState.currentEnemyIndex--;
}

void enemyCollision(Enemy *enemy){
    //enemy;
    enemy->x;
    enemy->y;
    int enemyTileX = (int)SDL_floor((enemy->x/ 16.0));
    int enemyTileY = (int)SDL_floor((enemy->y) / 16.0);
    //int etx = enemyTileX*16;
    //int ety = enemyTileY*16;
    for(int i =-2;i<2;i++/*int i =2*enemy->direction; i!=0; i+= (enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left*/){

        if(!tileMap[enemyTileY][enemyTileX+i].isFloor) continue;
        int etx = (enemyTileX+i)*16;
        int ety = (enemyTileY)*16;

        if(enemy->x < etx + 16 && enemy->x + enemy->w > etx){
            if(enemy->y < ety + 16 && enemy->y + enemy->h > ety){
                enemy->direction = (enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
                enemy->x+=enemy->direction;
                enemy->frames=0;
                return;
            }
        }
    }
    for(int i=0;i<gameState.currentEnemyIndex;i++){
        if(enemy==&gameState.enemyList[i]) continue;
        if(enemy->hitBox.x < gameState.enemyList[i].hitBox.x + gameState.enemyList[i].hitBox.w && enemy->hitBox.x + enemy->hitBox.w > gameState.enemyList[i].hitBox.x){
            if(enemy->hitBox.y < gameState.enemyList[i].hitBox.y + gameState.enemyList[i].hitBox.h && enemy->hitBox.y + enemy->hitBox.h > gameState.enemyList[i].hitBox.y){
                enemy->direction = (enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
                gameState.enemyList[i].direction=(gameState.enemyList[i].direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
                return; 
            }
        }
    }
}

void moveEnemy(){
    for(int i=0;i<gameState.currentEnemyIndex;i++){
        //enemyCollision(&gameState.enemyList[i]);
        if(gameState.enemyList[i].state==ALIVE&& gameState.enemyList[i].frames>=1){
            //enemyCollision(&gameState.enemyList[i]);
            gameState.enemyList[i].x+=gameState.enemyList[i].direction;
            gameState.enemyList[i].hitBox.x=gameState.enemyList[i].x+2;
            enemyCollision(&gameState.enemyList[i]);
            gameState.enemyList[i].frames=0;
        }else{
            gameState.enemyList[i].frames++;
        }
    }
}
void enemyAI(){
    moveEnemy();
}