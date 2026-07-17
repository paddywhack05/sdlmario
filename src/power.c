#include "../include/game.h"
#include "../include/enemy.h"
#include "../include/power.h"
#include "../include/camera.h"
void fireBallCollision();
bool spawnFireBall(Player *mario){
    SDL_Log("running");
    if(gameState.currentFireBallIndex>=2){
        return false;
    }
    SDL_Log("running232323");
        gameState.fireBalls[gameState.currentFireBallIndex].selectFrect.x=180;
        gameState.fireBalls[gameState.currentFireBallIndex].selectFrect.y=54;
        gameState.fireBalls[gameState.currentFireBallIndex].selectFrect.w=8;
        gameState.fireBalls[gameState.currentFireBallIndex].selectFrect.h=8;
        gameState.fireBalls[gameState.currentFireBallIndex].frames=1;
        gameState.fireBalls[gameState.currentFireBallIndex].w=8;
        gameState.fireBalls[gameState.currentFireBallIndex].h=8;
        if(mario->mirrored){
            gameState.fireBalls[gameState.currentFireBallIndex].x=mario->x+RcameraPos-6;
            gameState.fireBalls[gameState.currentFireBallIndex].direction=Enemy_Left;
        }else{
            gameState.fireBalls[gameState.currentFireBallIndex].x=mario->x+mario->w+RcameraPos;
            gameState.fireBalls[gameState.currentFireBallIndex].direction=Enemy_Right;
        }
        gameState.fireBalls[gameState.currentFireBallIndex].xSpeed=gameState.fireBalls[gameState.currentFireBallIndex].direction;
        gameState.fireBalls[gameState.currentFireBallIndex].y=mario->y+4;
        gameState.currentFireBallIndex++;
        return true;
    /*for(int i = 0;i<gameState.currentFireBallIndex;i++){
        gameState.fireBalls[i].selectFrect.x=180;
        gameState.fireBalls[i].selectFrect.y=54;
        gameState.fireBalls[i].frames=1;
        if(mario->mirrored){
            gameState.fireBalls[i].x=mario->x;
            gameState.fireBalls[i].direction=Enemy_Left;
        }else{
            gameState.fireBalls[i].x=mario->x+mario->w;
            gameState.fireBalls[i].direction=Enemy_Right;
        }
    }*/
}
void FireBallAi(){
    for(int i = 0;i<gameState.currentFireBallIndex;i++){
        gameState.fireBalls[i].x+=gameState.fireBalls[i].xSpeed;
        gameState.fireBalls[i].y+=gameState.fireBalls[i].ySpeed;
    }
    fireBallCollision();
}
void fireBallCollision(){
    for(int i = 0;i<gameState.currentFireBallIndex;i++){
    fireBall *fireball = &gameState.fireBalls[i];
    //for(){

    //}
    int fireBallTileX = (int)SDL_floor((fireball->x/ 16.0));
    int fireBallTileY = (int)SDL_floor((fireball->y) / 16.0);
    //int etx = fireBallTileX*16;
    //int ety = fireBallTileY*16;
    for(int a =-2;a<2;a++/*int i =2*enemy->direction; i!=0; i+= (enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left*/){
    if(fireBallTileY>14)continue;
        if(!tileMap[fireBallTileY][fireBallTileX+a].isFloor) continue;
        int ftx = (fireBallTileX+a)*16;
        int fty = (fireBallTileY)*16;

        if(fireball->x < ftx + 16 && fireball->x + fireball->w > ftx){
            if(fireball->y < fty + 16 && fireball->y + fireball->h > fty){

                return;
            }
        }
    }
    for(int j=0;j<gameState.currentEnemyIndex;j++){
        //if(enemy==&gameState.enemyList[i]) continue;
        if(fireball->x < gameState.enemyList[j].hitBox.x + gameState.enemyList[j].hitBox.w && fireball->x + fireball->w > gameState.enemyList[j].hitBox.x){
            if(fireball->y < gameState.enemyList[j].hitBox.y + gameState.enemyList[j].hitBox.h && fireball->y + fireball->h > gameState.enemyList[j].hitBox.y){
                DestroyEnemy(j);
                return; 
            }
        }
    }
    }
}