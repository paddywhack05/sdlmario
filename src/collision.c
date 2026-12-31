#include"../include/marioMovement.h"
#include "../include/game.h"
#include "../include/constants.h"
#include "../include/camera.h"
#include "../include/level.h"
#include "../include/animation.h"
#include "../include/collision.h"
#include "../include/enemy.h"
#include "../include/mario.h"
#include "../include/tiles.h"
#include <SDL3/SDL.h>
    int marioTileX = 0;
    int marioTileY = 0;
    float realMarioX = 0;
    SDL_FPoint pointArray[7];
int setPoints(Player *mario){
    int size = getMarioPoints(mario,pointArray);
    for(int i = 0;i<size;i++){
        pointArray[i].x+=RcameraPos;//no jittering
    }
    return size;
}

void checkMarioFloorPos(Player *mario,SDL_FPoint LegPoint/*,SDL_FPoint rightLegPoint*/){
        if((LegPoint.x > (marioTileX)*16 && LegPoint.x < (((marioTileX)*16)+16)) /*|| (rightLegPoint.x > (marioTileX+i)*16 && rightLegPoint.x < (((marioTileX+i)*16)+16))*/){
            if(mario->y+mario->h <= 6+(marioTileY*16)){//2 frame standing jump clips if this isnot changed

            //SDL_Log("cooliding with da floor");
            int RealMarioHeight=mario->h;
        if(mario->crouched){
            RealMarioHeight = 32;
        }
            mario->y=(marioTileY*16)-RealMarioHeight+1;
            //mario->ySpeed=0;
            mario->grounded=true;
            //if(mario->ySpeed>0){
                mario->ySpeed=0;
            //}
            gameState.scoreCombo=0;
            return;
            }
        }
}

void hitBlock(Player *mario, meta_tile* tile_hit,int yIndex,int xIndex){
    int y=yIndex*16, x=xIndex*16;
    if(tile_hit->tile_type==INVBLOCK||tile_hit->tile_type==INVCOINBLOCK||tile_hit->tile_type==INVPOWERBLOCK||tile_hit->tile_type==INVSTARBLOCK||tile_hit->tile_type==INVONEUPBLOCK){
        if(tile_hit->tile_type==INVCOINBLOCK){
            incrementCoins(mario);
            addCoinAnimation(y-16,x+4);
            mario->score+=200;
        }
        if(tile_hit->tile_type==INVPOWERBLOCK){
            SpawnPowerUp(mario,yIndex,xIndex);
            //incrementCoins(mario);
            //addCoinAnimation(y-16,x+4);
            //mario->score+=200;
        }
        if(tile_hit->tile_type==INVSTARBLOCK){
            SpawnStar(mario,yIndex,xIndex);
        }
        if(tile_hit->tile_type==INVONEUPBLOCK){
            SpawnOneUp(mario,yIndex,xIndex);
        }
        (*tile_hit) = pLevelTiles[EMPTYBLOCK];
        AddBlockBounce(tile_hit,y,x);
    }
    if(tile_hit->tile_type==QUESTIONBLOCK||tile_hit->tile_type==COINQUESTIONBLOCK||tile_hit->tile_type==POWERQUESTIONBLOCK||tile_hit->tile_type==STARQUESTIONBLOCK){
            if(tileMap[yIndex-1][xIndex].tile_type==COIN){
                incrementCoins(mario);
                addCoinAnimation(y-16,x+4);
                mario->score+=200;
                memset((void *)&tileMap[yIndex-1][xIndex],0,sizeof(meta_tile));
            }
        
        if(tile_hit->tile_type==COINQUESTIONBLOCK){
            incrementCoins(mario);
            addCoinAnimation(y-16,x+4);
            mario->score+=200;
        }
        if(tile_hit->tile_type==POWERQUESTIONBLOCK){
            SpawnPowerUp(mario,yIndex,xIndex);
            //incrementCoins(mario);
            //addCoinAnimation(y-16,x+4);
            //mario->score+=200;
        }
        if(tile_hit->tile_type==STARQUESTIONBLOCK){
            SpawnStar(mario,yIndex,xIndex);
        }
        (*tile_hit) = pLevelTiles[EMPTYQUESTIONBLOCK];
        //memcpy(tile_hit,&pLevelTiles[EMPTYQUESTIONBLOCK],sizeof(meta_tile));
        //tile_hit->tile_type=EMPTYQUESTIONBLOCK;
        //tile_hit->tile_frect.x=349;
        //tile_hit->tile_frect.y=78;
        AddBlockBounce(tile_hit,y,x);
    }
    if(tile_hit->tile_type==BRICKBLOCK||tile_hit->tile_type==FULLBRICKBLOCK||
        tile_hit->tile_type==MULTICOINBLOCK||tile_hit->tile_type==MULTICOINFULLBLOCK||
        tile_hit->tile_type==POWERUPBLOCK||tile_hit->tile_type==POWERUPFULLBLOCK||
        tile_hit->tile_type==STARBLOCK||tile_hit->tile_type==STARFULLBLOCK||
        tile_hit->tile_type==ONEUPBLOCK||tile_hit->tile_type==ONEUPFULLBLOCK
    ){

        if((tile_hit->tile_type==MULTICOINBLOCK||tile_hit->tile_type==MULTICOINFULLBLOCK)){
            /*
            in the original smb1 I think the tiles had state like if they had never been hit. Mine dont so if 2 multi coin blocks
            are on the same screen and you go hit one then the other it goes on forever. The timer gets reset when you hit the other
            block. But I dont think there are ever two on one screen in smb1 so it should be fine maybe the same bug exists there aswell
            and it was intentional to space them out to avoid an infinite coin glitch.
            */
            if(gameState.multiCoin.blockPointer==NULL||gameState.multiCoin.blockPointer!=tile_hit){
                gameState.multiCoin.timer=11;
                gameState.multiCoin.blockPointer=tile_hit;
            }else if(!gameState.multiCoin.timer){
                //tile_hit->tile_type=EMPTYQUESTIONBLOCK;
                //tile_hit->tile_frect.x=51;
                //tile_hit->tile_frect.y=16;
                (*tile_hit) = pLevelTiles[EMPTYBLOCK];

                incrementCoins(mario);//bad but works
                addCoinAnimation(y-16,x+4);
                mario->score+=200;
            }
            if(tile_hit->tile_type==MULTICOINBLOCK||tile_hit->tile_type==MULTICOINFULLBLOCK){
            incrementCoins(mario);
            addCoinAnimation(y-16,x+4);
            mario->score+=200;
            }
    }
        if(tile_hit->tile_type==POWERUPBLOCK||tile_hit->tile_type==POWERUPFULLBLOCK){
                //tile_hit->tile_type=EMPTYQUESTIONBLOCK;
                //tile_hit->tile_frect.x=51;
                //tile_hit->tile_frect.y=16;
                (*tile_hit) = pLevelTiles[EMPTYBLOCK];
                SpawnPowerUp(mario,yIndex,xIndex);
        }
        if(tile_hit->tile_type==STARBLOCK||tile_hit->tile_type==STARFULLBLOCK){
                //tile_hit->tile_type=EMPTYQUESTIONBLOCK;
                //tile_hit->tile_frect.x=51;
                //tile_hit->tile_frect.y=16;
                (*tile_hit) = pLevelTiles[EMPTYBLOCK];
                SpawnStar(mario,yIndex,xIndex);
        }
        if(tile_hit->tile_type==ONEUPBLOCK||tile_hit->tile_type==ONEUPFULLBLOCK){
            SDL_Log("sdsdsasaada");
                (*tile_hit) = pLevelTiles[EMPTYBLOCK];
                SpawnOneUp(mario,yIndex,xIndex);
        }
        if(!mario->isBig||(tile_hit->tile_type==MULTICOINBLOCK||tile_hit->tile_type==MULTICOINFULLBLOCK||tile_hit->tile_type==POWERUPBLOCK||tile_hit->tile_type==POWERUPFULLBLOCK||tile_hit->tile_type==STARBLOCK||tile_hit->tile_type==STARFULLBLOCK||tile_hit->tile_type==EMPTYQUESTIONBLOCK||tile_hit->tile_type==EMPTYBLOCK)){
            AddBlockBounce(tile_hit,y,x);
            SDL_Log("dont break");
        }else{
            SDL_Log("break block id %d",tile_hit->tile_type);
            AddBrickFragments(tile_hit,y,x);
           // yIndex-1  xIndex;
           int xPindex=xIndex*16;
           int yPindex=(yIndex-1)*16;
           for(int i = 0; i<SPECIAL_SLOT+1;i++){
            if(gameState.enemyList[i].state==DEAD) continue;
            if(xPindex < gameState.enemyList[i].hitBox.x + gameState.enemyList[i].hitBox.w && xPindex + 16 > gameState.enemyList[i].hitBox.x){
                if(yPindex < gameState.enemyList[i].hitBox.y + gameState.enemyList[i].hitBox.h && yPindex + 16 > gameState.enemyList[i].hitBox.y){
                    //if(!(gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==FIREFLOWER)){ dont need check because powerups wont be in these index
                        int direction;
                        int xSpeed;
                        if(xPindex<gameState.enemyList[i].hitBox.x){
                        direction=Enemy_Right;
                        xSpeed=1;
                        }else{
                        direction=Enemy_Left;
                        xSpeed=-1;
                        }
                    if(gameState.enemyList[i].id==ONEUP){
                        gameState.enemyList[i].ySpeed=-3;
                        gameState.enemyList[i].direction=direction;
                        gameState.enemyList[i].xSpeed=xSpeed;
                    }else{
                    addInstaDeathAnimation(i,direction,gameState.scoreCombo);
                    }
                    //}
                }
            }
        }
        }
        if(tileMap[yIndex-1][xIndex].tile_type==COIN){
            incrementCoins(mario);
            addCoinAnimation(y-16,x+4);
            mario->score+=200;
            memset((void *)&tileMap[yIndex-1][xIndex],0,sizeof(meta_tile));
        }
    }
}
bool groundCheck(Player *mario,SDL_FPoint leftLegPoint,SDL_FPoint rightLegPoint){
    //marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    //marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    marioTileX = ((int)leftLegPoint.x)>>4;//divide 16
   // marioTileX+=mapOffSet;
    marioTileY = ((int)leftLegPoint.y)>>4;//divide 16
    realMarioX = (mario->x+cameraPos);
//SDL_Log("left leg, mtx:%d,mty %d",marioTileX,marioTileY);
    if(mario->y/16.0-(marioTileY*16) > 15){
        SDL_Log("mario died");
    }
    if(marioTileY<0||marioTileY>14 ||marioTileX<0){
        return false;
    }
    //setPoints(mario);
    mario->grounded=false;

        if(marioTileX<0){
            return false;
        }
        if(tileMap[marioTileY][marioTileX].isFloor){
            checkMarioFloorPos(mario,leftLegPoint);
        }
        marioTileX = ((int)rightLegPoint.x)>>4;//divide 16
    // marioTileX+=mapOffSet;
        marioTileY = ((int)rightLegPoint.y)>>4;//divide 16
        //SDL_Log("right leg, mtx:%d,mty %d",marioTileX,marioTileY);
        if(tileMap[marioTileY][marioTileX].isFloor){
            checkMarioFloorPos(mario,rightLegPoint);
        }
    return false;
}
bool platformGroundCheck(Player *mario,SDL_FPoint leftLegPoint,SDL_FPoint rightLegPoint,Enemy *platform,int i){

        //Enemy *platform = &gameState.enemyList[i];
    if((leftLegPoint.x > platform->x && leftLegPoint.x < platform->x+platform->w) || (rightLegPoint.x > platform->x && rightLegPoint.x < platform->x+platform->w)){
            if((mario->y+mario->h < 5+(platform->y))&&(mario->y+mario->h > (platform->y))){

            //SDL_Log("cooliding with da floor");
            int RealMarioHeight=mario->h;
        if(mario->crouched){
            RealMarioHeight = 32;
        }
            mario->y=(platform->y)-RealMarioHeight+1;
            //mario->ySpeed=0;
            mario->grounded=true;
            mario->groundPlatform=i;
            //if(mario->ySpeed>0){
                mario->ySpeed=0;
            //}
            gameState.scoreCombo=0;
            return true;
            }
        }
        if(mario->groundPlatform==i){
            mario->groundPlatform=-1;
            mario->grounded=false;
            return false;
        }
        return false;
}
bool headHitCheck(Player *mario,SDL_FPoint headPoint){
    //marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    marioTileX = ((int)headPoint.x)>>4;//divide 16
   // marioTileX+=mapOffSet;
    marioTileY = ((int)headPoint.y)>>4;//divide 16
    //SDL_Log("mtx %d,mty %d",marioTileX,marioTileY);
    /*if(!mario->isBig||mario->crouched){
        marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0)-1;
    }else{
        marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0)-2;
    }*/
    realMarioX = (mario->x+cameraPos);
    if(mario->y/16.0-(marioTileY*16) > 15){
        //SDL_Log("mario died");
    }
    if(marioTileY<0||marioTileY>14 ||marioTileX<0){
        return false;
    }
    //setPoints(mario);
        if(tileMap[marioTileY][marioTileX].isFloor||((tileMap[marioTileY][marioTileX].tile_type>=INVBLOCK&&tileMap[marioTileY][marioTileX].tile_type<=INVONEUPBLOCK)&&mario->ySpeed<0)){
            if(headPoint.x > (marioTileX)*16 && headPoint.x < (((marioTileX)*16)+16) /*|| realMarioX+16 >= (marioTileX+i)*16 && realMarioX+16 <= (((marioTileX+i)*16)+16)*/){
            if(headPoint.y > (marioTileY*16)&&headPoint.y < (marioTileY*16)+16){
            if(tileMap[marioTileY][marioTileX].interactable){
                hitBlock(mario,&tileMap[marioTileY][marioTileX],(marioTileY),(marioTileX)); 
            }
            //hitBlock(mario,&tileMap[marioTileY][marioTileX+i],(marioTileY)*16,(marioTileX+i)*16);
            SDL_Log("head hit");
            cancelJump();
            if(!mario->crouched){
                if(headPoint.y>(marioTileY*16)+4){
                    SDL_Log("moved mario");
                mario->y=(marioTileY*16)+16;
                }else{
                    SDL_Log("didnt move mario");
                }
                //mario->y=(marioTileY*16)+16;
            }else{
                //mario->y=(marioTileY*16)+1; all this does is mess stuf up idk why i wrote this
            }
            
            mario->ySpeed=0;
            //mario->grounded=true;
            return true;
            }
            }
        }

    return false;
}
bool platformHeadHitCheck(Player *mario,SDL_FPoint headPoint,Enemy *platform,int i){
    //Enemy *platform = &gameState.enemyList[i];
        if(headPoint.x > platform->x && headPoint.x < (platform->x+platform->w)){
        if(headPoint.y > platform->y &&headPoint.y < platform->y+platform->h){
        SDL_Log("head hit");
        cancelJump();
        if(!mario->crouched){
            if(headPoint.y>(platform->y)+4){
                SDL_Log("moved mario");
            mario->y=platform->y+platform->h;
            }else{
                SDL_Log("didnt move mario");
            }
        }
        
        mario->ySpeed=1;
        //mario->grounded=true;
        return true;
        }
        }
    return false;
}
void pushOut(Player *mario,int direction){
    SDL_Log("inside block");
    if(direction==0){
        mario->x+=1;//(subpixel*16);

    }else if(direction==1){
        mario->x-=1;//subpixel*16;
    }
    /*if(mario->xSpeed>0){
        mario->xSpeed=0;
        mario->x-=subpixel*6;
    }else if(mario->xSpeed!=0){
        mario->xSpeed=0;
        mario->x+=subpixel*6;
    }else{
        mario->x-=subpixel*6;
    }*/
}
bool bumpCheck(Player *mario,SDL_FPoint leftShoulderPoint,SDL_FPoint rightShoulderPoint){
    //headHitCheck(mario);
    //marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    //marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    marioTileX=((int)leftShoulderPoint.x)>>4;
    marioTileY=((int)leftShoulderPoint.y)>>4;
    realMarioX = (mario->x+cameraPos);
    //setPoints(mario);
    int numPush=0;
            //mario tile
            int mtx = marioTileX;
            int mty =marioTileY;
            if(mtx<0||mty<0||mty>=15){
                //continue;
                return false;
            }
            //mario tile pixels
            int mpx = mtx*16;
            int mpy = (mty*16);
            //int numPush=0;
            if(tileMap[mty][mtx].isFloor){
                //if(leftShoulderPoint.x > (float)mpx && leftShoulderPoint.x < (float)mpx + 16 /*|| rightShoulderPoint.x > mpx && rightShoulderPoint.x < mpx+16*/){
                    //if(leftShoulderPoint.y > mpy && leftShoulderPoint.y < mpy + 16/*||rightShoulderPoint.y > mpy && rightShoulderPoint.y < mpy + 16*/){
                        SDL_Log("collision x speed:%f",mario->xSpeed);
                        pushOut(mario,0);
                        //mario->x=SDL_flo(mario->x);
                        mario->xSpeed=0;
                        //mario->x=SDL_floor(mario->x);
                         SDL_Log("after x %f , mpx %d",leftShoulderPoint.x,mpx);
                        SDL_Log("collision x speed:%f",mario->xSpeed);
                       /* SDL_Log("inside block");
                        if(mario->xSpeed>0){
                            mario->xSpeed=0;
                            mario->x-=subpixel*6;
                        }else if(mario->xSpeed!=0){
                            mario->xSpeed=0;
                            mario->x+=subpixel*6;
                        }else{
                            mario->x-=subpixel*6;
                        }*/
                       //mario->x=SDL_floor(mario->x);
                       cameraLock=16;
                       numPush++;
                       return true;
                    //}
                //}
            }
                marioTileX=((int)rightShoulderPoint.x)>>4;
                marioTileY=((int)rightShoulderPoint.y)>>4;
                mtx = marioTileX;
                mty =marioTileY;
            if(mtx<0||mty<0||mty>=15){
                //continue;
                return false;
            }
                mpx = mtx*16;
                mpy = (mty*16);
            if(tileMap[mty][mtx].isFloor){
                //if(rightShoulderPoint.x > mpx && rightShoulderPoint.x < mpx+16){
                    //if(rightShoulderPoint.y > mpy && rightShoulderPoint.y < mpy + 16){
                        mario->xSpeed=0;
                        SDL_Log("before x %f",mario->x);
                        mario->x=SDL_floor(mario->x);
                        pushOut(mario,1);
                        SDL_Log("after x %f",mario->x);
                        cameraLock=16;
                        numPush++;
                        return true;
                  //  }
                //}
            }
            if(numPush==2){
                //mario->x=SDL_floor(mario->x);
                pushOut(mario,0);
            }else{
                //numPush=0;
            }
            if(numPush){
                return true;
            }
    return false;//this function does not need to be bool
}
bool platformBumpCheck(Player *mario,Enemy *platform,int i){
    makeMarioHitbox(mario);
    SDL_FRect mHitbox = mario->marioEnemyHitbox;
    mHitbox.x+=cameraPos;
    SDL_FRect eHitbox = platform->hitBox;
    //Enemy *platform =&gameState.enemyList[i];
    if(pointArray[0].y>=eHitbox.y+4){//keep xspeed after bonk
        //continue;
        return false;
    }
    if((int)mHitbox.x < (int)eHitbox.x + (int)eHitbox.w && (int)mHitbox.x + (int)mHitbox.w > (int)eHitbox.x){
        if((int)mHitbox.y < (int)eHitbox.y+4 + (int)eHitbox.h-4 && (int)mHitbox.y + (int)mHitbox.h-4 > (int)eHitbox.y+4){
                if(mario->groundPlatform==i/*&&platform->id!=RAILPLATFORM*/){
                    return false;
                    //continue;
                }
                mario->xSpeed=0;
                if((int)mHitbox.x<(int)eHitbox.x){
                pushOut(mario,1);
                }else{
                pushOut(mario,0);
                }
                cameraLock=16;//i think this is more correct
        }
    }
}
void checkCoin(Player *mario){
    //float realMarioX = (mario->x+cameraPos);
    marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    /*mario->marioEnemyHitbox.w = mario->w-6;
    mario->marioEnemyHitbox.h = mario->h-3;
    mario->marioEnemyHitbox.x = mario->x+3;
    mario->marioEnemyHitbox.y = mario->y+2;*/

    float marioWidth = mario->marioEnemyHitbox.w;
    float marioHeight =mario->marioEnemyHitbox.h;
    float marioY = mario->marioEnemyHitbox.y;
    float marioX=mario->marioEnemyHitbox.x + cameraPos;
        for (int i = -2; i < 2; i++){
        for(int j = -2; j<3; j++){
            int mtx = marioTileX+j;
            int mty =marioTileY+i;
            int mpx = mtx*16;
            int mpy = (mty*16);
            if(mtx<0||mty<0||mty>=15){
                continue;
            }
            if(tileMap[mty][mtx].tile_type==COIN){
                if(marioX < mpx + 16 && marioX + marioWidth > mpx){
                    if(marioY < mpy + 16 && marioY + marioHeight > mpy){
                        SDL_Log("inside block");
                        //mario->coins++;
                        incrementCoins(mario);
                        memset((void *)&tileMap[mty][mtx],0,sizeof(meta_tile));
                        //tileMap[mty][mtx];
                        return;
                    }
                }
            }
        }
    }
}
void enemyIntersect(Player *mario,int i){
    SDL_FRect mHitbox = mario->marioEnemyHitbox;
        mHitbox.x+=cameraPos;

        SDL_FRect eHitbox = gameState.enemyList[i].hitBox;
        //also usable SDL_HasRectIntersectionFloat();
        if((int)mHitbox.x < (int)eHitbox.x + (int)eHitbox.w && (int)mHitbox.x + (int)mHitbox.w > (int)eHitbox.x){
            if((int)mHitbox.y < (int)eHitbox.y + (int)eHitbox.h && (int)mHitbox.y + (int)mHitbox.h > (int)eHitbox.y){
                SDL_Log("Intersection");
                marioCollision(mario,i);
                /*if(mario->grounded){
                    SDL_Log("mario died");
                    marioDamage(mario,i);
                }else if(mario->ySpeed>0){
                    marioCollision(mario,i);
                }*/
            }
        }
}
void checkEnemyCollision(Player *mario){
    /*mario->marioEnemyHitbox.w = mario->w-6;
    mario->marioEnemyHitbox.h = mario->h-3;
    mario->marioEnemyHitbox.x = mario->x+3;
    mario->marioEnemyHitbox.y = mario->y+2;*/

    for(int i = 0;i<SPECIAL_SLOT;i++){
        if(!(gameState.frameCounter % 2)/*&& gameState.enemyList[i] != FIREBAR*/){//only check on even frames except fire bars
            continue;
        }
        if(gameState.enemyList[i].id==0){
            continue;
        }
        //if(gameState.enemyList[i].state==DEAD){
        //    continue;
        //}
        if((gameState.enemyList[i].id>PLATFORMSTART&&gameState.enemyList[i].id<PLATFORMEND)){
            continue;
        }
        enemyIntersect(mario,i);
    }
            enemyIntersect(mario,SPECIAL_SLOT);
}
bool checkPlat(Player *mario,Enemy *platform,int i){
    int pointArrSize = setPoints(mario);
    bool wasGrounded=false;
    if(pointArrSize==5){
        //if(mario->ySpeed>=0){ check breaks drop plat
        wasGrounded = platformGroundCheck(mario,pointArray[3],pointArray[4],platform,i);
        //}
        pointArrSize = setPoints(mario);
        platformHeadHitCheck(mario,pointArray[0],platform,i);

        pointArrSize = setPoints(mario);
        platformBumpCheck(mario,platform,i);
    }else{
            //big mario
            //if(mario->ySpeed>=0){breaks drop plat but not having might also break shit
                wasGrounded = platformGroundCheck(mario,pointArray[5],pointArray[6],platform,i);
            //}
        pointArrSize = setPoints(mario);
        platformHeadHitCheck(mario,pointArray[0],platform,i);
        pointArrSize = setPoints(mario);
        platformBumpCheck(mario,platform,i);
    }
    return wasGrounded;
}
void platformCheck(Player *mario){
    for(int i=0;i<SPECIAL_SLOT;i++){
        if(!(gameState.enemyList[i].id>PLATFORMSTART&&gameState.enemyList[i].id<PLATFORMEND)){
        continue;
        }
        Enemy *platform = &gameState.enemyList[i];
        bool dontCheckOther=false;
        if(platform->id==RAILPLATFORM){//ik this is pretty weird but 1 index for 2 platforms is weird the comments are for if i want to do other plat collision while standing on 1 also prolly uncomment platbumpcheck thing
                Enemy clonePlatform = gameState.enemyList[i];
                Uint8 clonePy= (Uint8)clonePlatform.y;
                clonePy+=128;
                clonePlatform.y=(float)clonePy;
                clonePlatform.hitBox.y=clonePlatform.y;

                int PlatYindex=((int)clonePlatform.y)/16;
                int PlatXindex=((int)clonePlatform.x+4)/16;
                if(PlatYindex>=0&&PlatYindex<15){
                    //SDL_Log("match %d %d",tileMap[PlatYindex][PlatXindex].tile_type,PULLEYROPE);
                    if(tileMap[PlatYindex][PlatXindex].tile_type==PULLEYROPE){
                    dontCheckOther = checkPlat(mario,&clonePlatform,i);
                    }  
                }

                if(dontCheckOther==true){
                //checkPlat(mario,platform,i);
                //mario->groundPlatform=i;
                //mario->grounded=true;
                }else if(dontCheckOther==false){
                    PlatYindex=((int)platform->y)/16;
                    PlatXindex=((int)platform->x+4)/16;
                    if(PlatYindex>=0&&PlatYindex<15){
                        //SDL_Log("match %d %d",tileMap[PlatYindex][PlatXindex].tile_type,PULLEYROPE);
                        if(tileMap[PlatYindex][PlatXindex].tile_type==PULLEYROPE){
                            dontCheckOther=checkPlat(mario,platform,i);
                        }
                    }
                }
                /*if(dontCheckOther==true){
                mario->groundPlatform=i;
                mario->grounded=true;  
                }*/
                continue;
        }

        checkPlat(mario,platform,i);
    }
}
void collisionCheck(Player *mario){
    //int pointArrSize = getMarioPoints(mario,&pointArray);
    if(mario->x+cameraPos<cameraPos){
        mario->xSpeed=0;
        mario->x=0;
    }
    int pointArrSize = setPoints(mario);

    if(pointArrSize==5){
        if(mario->ySpeed>=0){
        groundCheck(mario,pointArray[3],pointArray[4]);
        }
    pointArrSize = setPoints(mario);
    //platformGroundCheck(mario,pointArray[3],pointArray[4]);
    pointArrSize = setPoints(mario);
    headHitCheck(mario,pointArray[0]);
    pointArrSize = setPoints(mario);
    bumpCheck(mario,pointArray[1],pointArray[2]);
    }else{
        //big mario
    if(mario->ySpeed>=0){
    groundCheck(mario,pointArray[5],pointArray[6]);
    }
    pointArrSize = setPoints(mario);
    //platformGroundCheck(mario,pointArray[5],pointArray[6]);
    pointArrSize = setPoints(mario);
    headHitCheck(mario,pointArray[0]);
    pointArrSize = setPoints(mario);
    bumpCheck(mario,pointArray[1],pointArray[2]);
    pointArrSize = setPoints(mario);
    bumpCheck(mario,pointArray[3],pointArray[4]);
    }
    platformCheck(mario);
    makeMarioHitbox(mario);

    checkCoin(mario);

    checkEnemyCollision(mario);
    
}
