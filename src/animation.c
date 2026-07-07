#include "../include/game.h"
#include "../include/animation.h"
#include "../include/marioMovement.h"
#include "../include/enemy.h"
#include "../include/camera.h"
#include "../include/constants.h"
int runFrame=0;
int flashFrame=0;
int flashState=FLASHDEFAULT;
void changeMarioAnimationState(Player *mario,int input,bool jumping,int runState,const bool *keyboardState){
    if(mario->crouched/*&&(!keyboardState[SDL_SCANCODE_D] &&!keyboardState[SDL_SCANCODE_A]&&!keyboardState[SDL_SCANCODE_W])*/){
        mario->animationState=CROUCHED;
        return;
    }
    
    if(mario->grounded==false&&jumping==false){
        //SDL_Log("falling");
        runFrame=0;
        return;
    }
    if(mario->xSpeed!=0){
        if(mario->grounded==true&&mario->xSpeed>0){
        mario->mirrored=false;
        }
        else if(mario->grounded==true&&mario->xSpeed<0){ 
        mario->mirrored=true;
        }
    }
    if(jumping){
        runFrame=0;
        mario->animationState=JUMPING;
        return;
    }
    if((input ==SDL_SCANCODE_D&&mario->xSpeed<0)||(input ==SDL_SCANCODE_A&&mario->xSpeed>0)){
        mario->animationState=SLOWING;
        runFrame=0;
        return;
    }
    if(mario->xSpeed>0||mario->xSpeed<0){
        //(mario->animationState < 3) ? (mario->animationState++) : (mario->animationState=1);
        runFrame++;
        int cycleSpeed = (runState==WALKING) ? 6 : 4;
        //SDL_Log("run frame %d",runFrame);
        if(mario->animationState<4&&mario->animationState){
            if(runFrame>=cycleSpeed){
            (mario->animationState < 3) ? (mario->animationState++) : (mario->animationState=1);
            runFrame=0;
            }
        }else{
            runFrame=0;
            mario->animationState=RUN1;
        }
        //if(runFrame>4){
        //    runFrame=0;
        //}
        //mario->animationState=RUN2;
        return;
    }
    if(mario->xSpeed==0){
       // if(mario->animationState==SLOWING){
       //     mario->mirrored = mario->mirrored ? false : true;
        //}
        mario->animationState=IDLE;
        return;
    }
}

void marioDeathAnimation(Player *mario){
    mario->animationState=DIENG;
    //mario->ySpeed=4;
    //mario->y+=mario->ySpeed;
}

//12321
bool reversed=false;
void updateFlashState(){
    flashFrame++;
    switch (flashState)
    {
    case FLASHDEFAULT:
        if(flashFrame == 24){
            flashState=FLASH1;
            flashFrame=0;
        }
        break;
    case FLASH1:
        if(flashFrame == 8){
            /*if(reversed){
               flashState=flashDEFAULT;
               reversed = false;
            }else{
                flashState=flashFLASH2;
            }*/
            flashState = (reversed) ? FLASHDEFAULT : FLASH2;
            reversed=false;
            flashFrame=0;
        }
        break;
    case FLASH2:
        if(flashFrame == 8){
            flashState=FLASH1;
            reversed = (reversed) ? false : true;
            flashFrame=0;
        }
        break;            
    default:
        break;
    }
}
int getFlashOffset(){
return (flashState*16)+flashState;
}
int getFlashState(){
    return flashState;
}
int spriteState=SPRITEDEFAULT;
int spriteFrame=0;
void updateSpriteState(){
    if(spriteFrame>1){
    /*    if(spriteState==SPRITE3){
            spriteState=SPRITEDEFAULT;
        }else{
            spriteState++;
        }*/
        spriteFrame=0;  
        spriteState = (spriteState+1>SPRITE3) ? SPRITEDEFAULT : spriteState+1;
    }else{
        spriteFrame++;
    }
    //SDL_Log("spriteState %d sprite index %d",spriteState,gameState.currentSpriteIndex);
}
int goombaUpdate=0;
bool mirrored=false;
void updateGoomba(){
    if(goombaUpdate==8){
        mirrored = (mirrored) ? false : true;
    }
    for(int i=0;i<gameState.currentEnemyIndex;i++){
        if(goombaUpdate==8){
            gameState.enemyList[i].mirrored = mirrored;
        }
        if(gameState.enemyList[i].state==DEAD){
            gameState.enemyList[i].frames++;
            if(gameState.enemyList[i].frames>=42){
                DestroyEnemy(i);
            }
        }
    }
    if(goombaUpdate==8){
        goombaUpdate=0;
    }
    goombaUpdate++;
}

void getSpriteState(){
    
}

void addCoinAnimation(int y,int x){
    int index=gameState.currentSpriteIndex;
    if(gameState.currentSpriteIndex==3){
        index=0;
        //return;
        int highestFrame=0;
        for(int i=0;i<3;i++){
            if(gameState.tempSprites[i].frames>highestFrame){
                highestFrame=gameState.tempSprites[i].frames;
                index=i;
            }
    }
        memset(&gameState.tempSprites[index],0,sizeof(tempSprite));
    }
    gameState.tempSprites[index].selectFrect.w=8;
    gameState.tempSprites[index].selectFrect.h=16;
    gameState.tempSprites[index].selectFrect.x=180+(spriteState*8)+spriteState*2;
    gameState.tempSprites[index].selectFrect.y=36;
    gameState.tempSprites[index].w=8;
    gameState.tempSprites[index].h=16;
    gameState.tempSprites[index].x = x;
    gameState.tempSprites[index].y = y;
    if(gameState.currentSpriteIndex<3){
        gameState.currentSpriteIndex++;
    }
}
void fillTempSpriteGaps(int removedIndex){
    if(removedIndex==gameState.currentSpriteIndex-1||gameState.currentSpriteIndex-1==0){
        return;
    }
    for(int i = removedIndex+1;i<gameState.currentSpriteIndex;i++){
        //gameState.tempSprites[i-1]=gameState.tempSprites[i];
        memcpy(&gameState.tempSprites[i-1],&gameState.tempSprites[i],sizeof(tempSprite));
        memset(&gameState.tempSprites[i],0,sizeof(tempSprite));
    }
}
float oldCam=0;
void bounceCoin(){
    for(int i = 0;i<gameState.currentSpriteIndex;i++){
        if(gameState.tempSprites[0].frames<33){
            gameState.tempSprites[i].selectFrect.x=180+(spriteState*8)+spriteState*2;
        }
        //gameState.tempSprites[i].selectFrect.x=180+(spriteState*8)+spriteState*2;
        if(gameState.tempSprites[i].frames<=16){
            gameState.tempSprites[i].y-=3.5;//56 apex 3.5
        }
        else if(gameState.tempSprites[i].frames<=18){
            
        }else if(gameState.tempSprites[i].frames<=32){
            gameState.tempSprites[i].y+=3.5;
        }
        gameState.tempSprites[i].frames++;
        if(gameState.tempSprites[i].frames>32){
            //46
            //76
            if(gameState.tempSprites[i].frames==33){
            oldCam=cameraPos;
            gameState.tempSprites[i].selectFrect.w=16;
            gameState.tempSprites[i].selectFrect.h=8;
            gameState.tempSprites[i].selectFrect.x=234;
            }else{
                gameState.tempSprites[i].x+=cameraPos-oldCam;
                oldCam=cameraPos;
                gameState.tempSprites[i].y-=0.5;
            }


            if(gameState.tempSprites[i].frames>=76){
                memset((void *)&gameState.tempSprites[i],0,sizeof(tempSprite));
                fillTempSpriteGaps(i);
                gameState.currentSpriteIndex--;
                continue;
            }
            gameState.tempSprites[i].frames++;
        }
    }
}

void AddBlockBounce(meta_tile *bouncyBlock,int y, int x){
    SDL_Log("adding a block");
    if(gameState.bouncingBlock.tile_pointer!=NULL){
        return;
    }    SDL_Log("adding a got past null check");
    if(bouncyBlock->tile_type==COINQUESTIONBLOCK){

    }
    gameState.bouncingBlock.x = x;
    gameState.bouncingBlock.y = y;
    gameState.bouncingBlock.tile_pointer=bouncyBlock;
    gameState.bouncingBlock.selectFRectBox = bouncyBlock->tile_frect;
    gameState.bouncingBlock.frames=0;
    gameState.bouncingBlock.copyTile = *bouncyBlock;
    memcpy(&gameState.bouncingBlock.copyTile,bouncyBlock,sizeof(meta_tile));
    memset((void *)bouncyBlock,0,sizeof(meta_tile));

}
void AddBrickFragments(meta_tile *brickBlock,int y, int x){
    if(gameState.currentFragmentIndex>5){
        return;
    }
    SDL_Log("adding fragment");
    for(int i = 0; i<4;i++){
        int index = gameState.currentFragmentIndex+i;
        gameState.fragmentList[index].frames=0;
        gameState.fragmentList[index].w=8;
        gameState.fragmentList[index].h=8;
        gameState.fragmentList[index].x = x + 8 * (i);
        if(i==0||i==2){
            gameState.fragmentList[index].x = x;
        }else{
            gameState.fragmentList[index].x = x+8;
        }

        if(i < 2){
            gameState.fragmentList[index].y=y;
        }else{
            gameState.fragmentList[index].y=y+8;
        }

        //gameState.fragmentList[i].y = y + 8 * (gameState.currentFragmentIndex)%4;
        if(gameState.fragmentList[index].y==y){
            gameState.fragmentList[i].ySpeed=2;
        }else{
            gameState.fragmentList[i].ySpeed=1;
        }

        if(gameState.fragmentList[index].x==x){
            gameState.fragmentList[i].xSpeed=-1;
        }else{
            gameState.fragmentList[i].xSpeed=1;
        }
    }
    gameState.currentFragmentIndex+=4;
}
void animateTheBlock(){

        SDL_Log("animatingg a block");
    gameState.bouncingBlock.frames++;
    if(gameState.bouncingBlock.frames==1||gameState.bouncingBlock.frames==4||gameState.bouncingBlock.frames==6){
        gameState.bouncingBlock.yOffset-=1;
    }
    if(gameState.bouncingBlock.frames==2||gameState.bouncingBlock.frames==3){
        gameState.bouncingBlock.yOffset-=2;
    }
    if(gameState.bouncingBlock.frames>=9&&gameState.bouncingBlock.frames<=12){
        gameState.bouncingBlock.yOffset+=1;
    }
    if(gameState.bouncingBlock.frames==13||gameState.bouncingBlock.frames==14){
        gameState.bouncingBlock.yOffset+=2;
    }
    //gameState.bouncingBlock.yOffset=-10;
    //gameState.bouncingBlock.y = gameState.bouncingBlock.y + gameState.bouncingBlock.yOffset;
    if(gameState.bouncingBlock.frames==15){
        memcpy(gameState.bouncingBlock.tile_pointer,&gameState.bouncingBlock.copyTile,sizeof(meta_tile));
        memset((void *)&gameState.bouncingBlock,0,sizeof(BouncyBlock));
    }
}
void animateFragments(){

}
void updateAnimations(){
    if(gameState.bouncingBlock.tile_pointer!=NULL){
       animateTheBlock();
    }
    updateSpriteState();
    updateGoomba();
    if(gameState.currentSpriteIndex>0){
        //SDL_Log("bouncing coin");
        bounceCoin();
    }
}