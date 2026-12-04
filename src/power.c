#include "../include/game.h"
#include "../include/enemy.h"
#include "../include/power.h"
#include "../include/camera.h"
#include "../include/constants.h"
#include "../include/animation.h"

void fireBallCollision();
void destroyFireball(int index){
    memset(&gameState.fireBalls[index],0,sizeof(fireBall));
    if(gameState.currentFireBallIndex==2&&index==0){
        gameState.fireBalls[0]=gameState.fireBalls[1];
    }
    gameState.currentFireBallIndex--;
}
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
        gameState.fireBalls[gameState.currentFireBallIndex].ySpeed=4;
        if(mario->mirrored){
            gameState.fireBalls[gameState.currentFireBallIndex].x=mario->x+RcameraPos;
            gameState.fireBalls[gameState.currentFireBallIndex].direction=-4;
        }else{
            gameState.fireBalls[gameState.currentFireBallIndex].x=mario->x+8+RcameraPos;//idk why adding with is further right than than the mario->x is left
            gameState.fireBalls[gameState.currentFireBallIndex].direction=4;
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
    for(int a=0;a<gameState.currentFireBallIndex;a++){
            if(gameState.fireBalls[a].w==16){continue;}
        if(gameState.fireBalls[a].x>cameraPos+width+20||gameState.fireBalls[a].x<cameraPos-20){
            destroyFireball(a);
        }
    }
    for(int i = 0;i<gameState.currentFireBallIndex;i++){
        if(gameState.fireBalls[i].w==16){
            continue;
        }
        gameState.fireBalls[i].frames++;
        if(gameState.fireBalls[i].frames%4==0){
            gameState.fireBalls[i].rotation = (gameState.fireBalls[i].rotation==3) ? 0 : gameState.fireBalls[i].rotation+1;
        }
        gameState.fireBalls[i].x+=gameState.fireBalls[i].xSpeed;
        gameState.fireBalls[i].y+=gameState.fireBalls[i].ySpeed;
        if(gameState.fireBalls[i].ySpeed<3){
            //0x50 or 80*subsubpixel is in asm max is 3
            //gameState.fireBalls[i].ySpeed+=0.5;
            gameState.fireBalls[i].ySpeed+=80*subsubpixel;
        }else{
            gameState.fireBalls[i].ySpeed=3;
        }
    }
    fireBallCollision();
}
void fireBallCollision(){
    for(int i = 0;i<gameState.currentFireBallIndex;i++){
    fireBall *fireball = &gameState.fireBalls[i];
    if(fireball->w==16){continue;}
    int fireBallTileX; //= (int)SDL_floor((fireball->x/ 16.0));
    int fireBallTileY; //= (int)SDL_floor((fireball->y) / 16.0);
        if(fireball->direction==Enemy_Left){
            fireBallTileX=((int)fireball->x)>>4;
        }else{
            fireBallTileX=((int)fireball->x+fireball->w)>>4;
        }
        fireBallTileY=((int)fireball->y+(fireball->h/2))>>4;
    //int etx = fireBallTileX*16;
    //int ety = fireBallTileY*16;

    if(fireBallTileY>14||fireBallTileY<0)goto skipCheck;
        if(tileMap[fireBallTileY][fireBallTileX].isFloor){
        int ftx = (fireBallTileX)*16;
        int fty = (fireBallTileY)*16;
        
        if(fireball->x < ftx + 16 && fireball->x + fireball->w > ftx){
            SDL_Log("good x");
            if(fireball->y < fty+16 && fireball->y + fireball->h > fty){
                if(fireball->y>fty+3){
                    AddFireBallExplosion(i);
                    //destroyFireball(i);
                    //return;
                    continue;
                }
                SDL_Log("good x");
                fireball->ySpeed=-3;//probably since 3 is max speed
                //return;
            }
        }
    }
skipCheck:
    for(int j=0;j<SPECIAL_SLOT;j++){
        //if(enemy==&gameState.enemyList[i]) continue;
        if(gameState.enemyList[j].id==FIREFLOWER||gameState.enemyList[j].id==MUSHROOM||gameState.enemyList[j].state==DEAD||(gameState.enemyList[i].id>PLATFORMSTART&&gameState.enemyList[i].id<PLATFORMEND)){
            continue;
        }
        if(fireball->x < gameState.enemyList[j].hitBox.x + gameState.enemyList[j].hitBox.w && fireball->x + fireball->w > gameState.enemyList[j].hitBox.x){
            if(fireball->y < gameState.enemyList[j].hitBox.y + gameState.enemyList[j].hitBox.h && fireball->y + fireball->h > gameState.enemyList[j].hitBox.y){
                if(gameState.enemyList[j].id!=BUZZYBEATLE){
                    //DestroyEnemy(j);
                    int direction=0;
                    if(fireball->x<gameState.enemyList[i].hitBox.x){
                    direction=Enemy_Right;
                    }else{
                    direction=Enemy_Left;
                    }
                    addInstaDeathAnimation(j,direction,gameState.scoreCombo);
                    gameState.scoreCombo++;
                }
                AddFireBallExplosion(i);
                return; 
            }
        }
    }
    }
}