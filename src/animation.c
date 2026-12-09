#include "../include/game.h"
#include "../include/animation.h"
#include "../include/marioMovement.h"
#include "../include/enemy.h"
#include "../include/camera.h"
#include "../include/constants.h"
#include "../include/power.h"
#include "../include/enemyAnimation.h"
#include "../include/mario.h"

int runFrame=0;
int flashFrame=0;
int flashState=FLASHDEFAULT;
int throwing=0;
void throwingAnimation(){
    throwing=8;
}
int getThrowTime(){
    return throwing;
}
void fillTempSpriteGaps(int removedIndex);
void changeMarioAnimationState(Player *mario,int input,bool jumping,int runState){
    if(mario->crouched/*&&(!keyboardState[SDL_SCANCODE_D] &&!keyboardState[SDL_SCANCODE_A]&&!keyboardState[SDL_SCANCODE_W])*/){
        mario->animationState=CROUCHED;
        return;
    }
    if(throwing){
    //    mario->animationState=THROWING;
        throwing--;
    //    return;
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
        if(input ==SDL_SCANCODE_D){
            mario->mirrored=false;
        }else{
            mario->mirrored=true;
        }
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
Uint8 swimFrame=0;
bool footState=false;
Uint8 swimStroke=40;
void marioSwimAnimation(Player *mario,const bool *state){

    //if((state[SDL_SCANCODE_D]&&mario->xSpeed<0)||(state[SDL_SCANCODE_A]&&mario->xSpeed>0)){
        if(state[SDL_SCANCODE_D]){
            mario->mirrored=false;
        }else if(state[SDL_SCANCODE_A]){
            mario->mirrored=true;
        }
        //mario->animationState=SWIM1;
        if(swimStroke==0&&state[SDL_SCANCODE_SPACE]){
            mario->animationState=SWIM1;
            swimStroke=37;
        }
        if(swimStroke){
            if(swimStroke==37){
                mario->animationState=SWIM1;
                goto skip;
            }
            if(mario->animationState<=SWIM2){
                if(!(swimStroke%6)){
                mario->animationState=SWIM3;
                }
            }
            else if(mario->animationState>=SWIM2&&mario->animationState<SWIM5){
                if(!(swimStroke%6)){
                    mario->animationState=SWIM5;
                }
            }else{
            if(!(swimStroke%6)){
                mario->animationState=SWIM1;
            }
            }
            skip:
            swimStroke--;
            //swimFrame++;
            //return;
        }else{
            //int tempState=mario->animationState-SWIM1;
            

        }
        if(mario->animationState>=SWIM1&&mario->animationState<=SWIM6){
            if(swimFrame%4==0){
                footState=!footState;
                int animIndex=mario->animationState-SWIM1;
                if(animIndex%2){
                    mario->animationState--;
                }else{
                    if(!(!mario->isBig&&mario->animationState==SWIM5)){
                    mario->animationState++;
                    }
                }
            }
            
        }else{
            mario->animationState=SWIM1;
        }
        swimFrame++;
        //runFrame=0;
        //return;
    //}
}
int powerUpTimer=0;
void AddFreezeAnimation(){
    powerUpTimer=48;
    gameState.gamePause=true;
}
void marioFreezeAnimation(){
    powerUpTimer--;
    if(!powerUpTimer){
        gameState.gamePause=false;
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

void powerUpSpawnAnimation(Enemy *powerUp){
    if(powerUp->data1==1){//data1 only used on star not realy tho this is wrong
            powerUp->x+=1;
            powerUp->hitBox.x+=1;
            powerUp->frames++;
            if(((int)powerUp->x + ((int)powerUp->w / 2)) % 16==0){//this is wrong not how stars work but idk how stars work so
                powerUp->data1=0;
                goto starDone;
            }
            return;
    }
    //4 frames -1 pixel
    if(powerUp->frames==0){
        powerUp->y-=4;
        powerUp->frames++;
        powerUp->hitBox.y=powerUp->y;
        return;
    }
    if(powerUp->frames%4==0){
        powerUp->y--;
        powerUp->hitBox.y=powerUp->y;
    }
    powerUp->frames++;
    if(/*SDL_floor(SDL_fmod(powerUp->y,16))*/(int)powerUp->y % 16==0){
        if(powerUp->id==STAR){
            //powerUp->x+=1;
            //powerUp->hitBox.x+=1;
            powerUp->data1=1;
            return;
        }
        starDone:
        SDL_Log("powerup animation over");
        powerUp->state=ALIVE;
        powerUp->layer=FOREGROUND;
        //if(powerUp->id==STAR){
        //    powerUp->ySpeed-=4;
        //}
    }
}

void getSpriteState(){
    
}
void addScoreBox(int y, int x,int scoreIndex){
float selectX=234;
float selectY=26;
   if(scoreIndex<5){
    selectY+=(float)(scoreIndex*10);
   }else{
    selectX=252;
    selectY+=(float)((scoreIndex-5)*10);
   }
   //SDL_Log("Score select y %f select x %f score index %d",selectY,selectX,scoreIndex);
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
    gameState.tempSprites[index].isCoin=false;
    gameState.tempSprites[index].selectFrect.w=16;
    gameState.tempSprites[index].selectFrect.h=8;
    gameState.tempSprites[index].selectFrect.x=selectX;
    gameState.tempSprites[index].selectFrect.y=selectY;
    gameState.tempSprites[index].w=16;
    gameState.tempSprites[index].h=8;
    gameState.tempSprites[index].x = x;
    gameState.tempSprites[index].y = y;
    gameState.tempSprites[index].frames = 0;
    if(gameState.currentSpriteIndex<3){
        gameState.currentSpriteIndex++;
    }
}
void scoreBoxAnim(int i){
    static float lastCamPos=0;
    if(gameState.tempSprites[i].frames==0){
        lastCamPos=cameraPos;
    }
    gameState.tempSprites[i].x+=cameraPos-lastCamPos;
    lastCamPos=cameraPos;
    gameState.tempSprites[i].y-=0.5;
    if(gameState.tempSprites[i].frames>=44){
        memset((void *)&gameState.tempSprites[i],0,sizeof(tempSprite));
        fillTempSpriteGaps(i);
        gameState.currentSpriteIndex--;
        //continue;
        return;
    }
    gameState.tempSprites[i].frames++;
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
    gameState.tempSprites[index].isCoin=true;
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
void bounceCoin(int i){
    //for(int i = 0;i<gameState.currentSpriteIndex;i++){
        if(gameState.tempSprites[i].frames<33){//idk this was 0 but making it i doesn't seem to change anything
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
                //continue;
                return;
            }
            gameState.tempSprites[i].frames++;
        }
    //}
}

void AddBlockBounce(meta_tile *bouncyBlock,int y, int x){
    SDL_Log("adding a block");
    if(gameState.bouncingBlock.tile_pointer!=NULL){
        return;
    }    SDL_Log("adding a got past null check");
    if(bouncyBlock->tile_type==COINQUESTIONBLOCK){

    }
    gameState.bouncingBlock.bouncyPallete=bouncyBlock->tile_Pallete;
    gameState.bouncingBlock.x = x;
    gameState.bouncingBlock.y = y;
    gameState.bouncingBlock.tile_pointer=bouncyBlock;
    gameState.bouncingBlock.selectFRectBox = bouncyBlock->tile_frect;
    gameState.bouncingBlock.frames=0;
    gameState.bouncingBlock.copyTile = *bouncyBlock;
    memcpy(&gameState.bouncingBlock.copyTile,bouncyBlock,sizeof(meta_tile));
    memset((void *)bouncyBlock,0,sizeof(meta_tile));

}
void addBricksWhenFull(int y, int x){//this is bad and i dont know if it will 100% not segfault but it hasent after some changes
    int freeSpaceIndexes[4];
        int numFree = 8-gameState.currentFragmentIndex;
        int currentIndex = 4-numFree;
        for (int i = gameState.currentFragmentIndex;i<8;i++){ //this was secretly the problem the whole time used wrong index
            if(!gameState.fragmentList[i].w){
            freeSpaceIndexes[currentIndex]=i;
            currentIndex++;
            }
        }
        int extraNeeded = 4-numFree;
        for(int j =0;j<extraNeeded;j++){
            int oldestFrag=0;
            int oldestFragIndex=8;
            for(int i = 0; i<gameState.currentFragmentIndex;i++){
                if(gameState.fragmentList[i].frames>oldestFrag){
                    oldestFrag = gameState.fragmentList[i].frames;
                    gameState.fragmentList[i].frames=0;//this bad all of it but shouldnt pick the same index twice;
                    oldestFragIndex=i;
                }
            }
            freeSpaceIndexes[j]=oldestFragIndex;
        }
        //-------------------------------------
        for(int i = 0; i<4;i++){
        int index = freeSpaceIndexes[i];
        gameState.fragmentList[index].frames=0;
        gameState.fragmentList[index].w=8;
        gameState.fragmentList[index].h=8;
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
            gameState.fragmentList[index].ySpeed=-2;
        }else{
            gameState.fragmentList[index].ySpeed=-1;
        }

        if(gameState.fragmentList[index].x==x){
            gameState.fragmentList[index].xSpeed=-1;
        }else{
            gameState.fragmentList[index].xSpeed=1;
        }
    }
    gameState.currentFragmentIndex=8;//should alway be 8 if it works right
}

void AddBrickFragments(meta_tile *brickBlock,int y, int x){
        memset(brickBlock,0,sizeof(meta_tile));
    if(gameState.currentFragmentIndex>5){
        addBricksWhenFull(y,x);
        return;

    }
    SDL_Log("adding fragment");
    //memset(&gameState.currentFragmentIndex,0,sizeof(brickFragments)*4);
    for(int i = 0; i<4;i++){
        int index = gameState.currentFragmentIndex+i;
        gameState.fragmentList[index].frames=0;
        gameState.fragmentList[index].w=8;
        gameState.fragmentList[index].h=8;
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
            gameState.fragmentList[index].ySpeed=-2;
        }else{
            gameState.fragmentList[index].ySpeed=-1;
        }

        if(gameState.fragmentList[index].x==x){
            gameState.fragmentList[index].xSpeed=-1;
        }else{
            gameState.fragmentList[index].xSpeed=1;
        }
    }
    gameState.currentFragmentIndex+=4;
}
void animateTheBlock(){

        //SDL_Log("animatingg a block");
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
        //!THIS will have to change depending on whether the block was a brick and make me regret not using indexed sprites
        //brick or invis block = EMPTYBLOCK
        //question block = EMPTYCOINBLOCK
        //may need to rework how bouncy block saves the block
        memcpy(gameState.bouncingBlock.tile_pointer,&gameState.bouncingBlock.copyTile,sizeof(meta_tile));
        memset((void *)&gameState.bouncingBlock,0,sizeof(BouncyBlock));
    }
}
void fillFragmentGaps(){
    int size = gameState.currentFragmentIndex;
    for(int i = 0; i<size;i++){
        if(!gameState.fragmentList[i].w){
            //for(int j=i;j<size;j++){
            if(i+1>7){
                continue;
            }
            memcpy(&gameState.fragmentList[i],&gameState.fragmentList[i+1],sizeof(brickFragments));
            memset(&gameState.fragmentList[i+1],0,sizeof(brickFragments));
            //}
        }
    }

}
void AddFireBallExplosion(int index){
    gameState.fireBalls[index].x=gameState.fireBalls[index].x-4;
    gameState.fireBalls[index].y=gameState.fireBalls[index].y-4;
    gameState.fireBalls[index].w=16;
    gameState.fireBalls[index].h=16;

    gameState.fireBalls[index].frames=0;
    gameState.fireBalls[index].rotation=0;

    gameState.fireBalls[index].selectFrect.x=180;
    gameState.fireBalls[index].selectFrect.y=172;
    gameState.fireBalls[index].selectFrect.w=16;
    gameState.fireBalls[index].selectFrect.h=16;
    //x 180 y 172
}
void fireFlowerAnimation(){
    //moved here for consistency and so it doesent freeze during damage.
    if(powerUpIndex==-1){
        return;
    }
    if(gameState.enemyList[powerUpIndex].id==FIREFLOWER){
        if(gameState.enemyList[powerUpIndex].frames%2==0){
        gameState.enemyList[powerUpIndex].selectFrect.x = (gameState.enemyList[powerUpIndex].selectFrect.x==86) ? 32 : gameState.enemyList[powerUpIndex].selectFrect.x + 18;
        }
        if(gameState.enemyList[powerUpIndex].state==ALIVE){
            gameState.enemyList[powerUpIndex].frames++;
        }
        //gameState.enemyList[powerUpIndex].selectFrect = (gameState.enemyList[powerUpIndex].)
        //86 max selectFrect X
        //gameState.enemyList[powerUpIndex].state
    }
}
void starAnimation(){
    //moved here for consistency and so it doesent freeze during damage.
    if(powerUpIndex==-1){
        return;
    }
    if(gameState.enemyList[powerUpIndex].id==STAR){
        if(gameState.enemyList[powerUpIndex].frames%2==0){
        gameState.enemyList[powerUpIndex].selectFrect.x = (gameState.enemyList[powerUpIndex].selectFrect.x==160) ? 106 : gameState.enemyList[powerUpIndex].selectFrect.x + 18;
        }
        if(gameState.enemyList[powerUpIndex].state==ALIVE){
            gameState.enemyList[powerUpIndex].frames++;
        }
        //gameState.enemyList[powerUpIndex].selectFrect = (gameState.enemyList[powerUpIndex].)
        //86 max selectFrect X
        //gameState.enemyList[powerUpIndex].state
    }
}
void animateFireBallExplosion(){
        for(int j = 0;j<gameState.currentFireBallIndex;j++){
            if(gameState.fireBalls[j].w!=16){
            continue;
            }
            if(gameState.fireBalls[j].frames>6){
            destroyFireball(j);
            }
        }
    for(int i = 0;i<gameState.currentFireBallIndex;i++){
        if(gameState.fireBalls[i].w!=16){
            continue;
        }
        if(gameState.fireBalls[i].frames<2){

        }
        if(gameState.fireBalls[i].frames>2&&gameState.fireBalls[i].frames<4){
            gameState.fireBalls[i].selectFrect.x=198;
        }
        if(gameState.fireBalls[i].frames>4&&gameState.fireBalls[i].frames<6){
            gameState.fireBalls[i].selectFrect.x=216;
        }
        //if(gameState.fireBalls[i].frames>6){
        //    destroyFireball(i);
        //}
        gameState.fireBalls[i].frames++;
    }
}
void animateFragments(){
    int amountReduce=0;
    for(int i = 0;i<gameState.currentFragmentIndex;i++){
        if(gameState.fragmentList[i].y > height){
            memset(&gameState.fragmentList[i],0,sizeof(brickFragments));
            amountReduce++;
        }
        gameState.fragmentList[i].x+=gameState.fragmentList[i].xSpeed;
        gameState.fragmentList[i].y+=gameState.fragmentList[i].ySpeed;
        //80 or 0x50 might be it for bricks and fire balls and 3 is max yvel
        gameState.fragmentList[i].ySpeed+=80*subsubpixel;
        //gameState.fragmentList[i].ySpeed+=0.1875;
        gameState.fragmentList[i].frames++;
        //0.1875
    }
    fillFragmentGaps();
    gameState.currentFragmentIndex-=amountReduce;
    amountReduce=0;
}
int FireAnimationTimer=0;
void addFirePowerUpAnimation(){
    FireAnimationTimer=48;
}
void FirePowerUpAnimation(Player *mario){

    if(FireAnimationTimer<48&&FireAnimationTimer>44){
        mario->pallete=PALLETE_INV1;
    }
    if(FireAnimationTimer<44&&FireAnimationTimer>=40){
        mario->pallete=PALLETE_INV2OW;
    }
    if(FireAnimationTimer<40&&FireAnimationTimer>=36){
        mario->pallete=PALLETE_FIRE;
    }
    if(FireAnimationTimer<36&&FireAnimationTimer>=32){
        mario->pallete=PALLETE_INV3OW;
    }
    //repeat
    if(FireAnimationTimer<32&&FireAnimationTimer>=28){
        mario->pallete=PALLETE_INV1;
    }
    if(FireAnimationTimer<28&&FireAnimationTimer>=24){
        mario->pallete=PALLETE_INV2OW;
    }
    if(FireAnimationTimer<24&&FireAnimationTimer>=20){
        mario->pallete=PALLETE_FIRE;
    }
    if(FireAnimationTimer<20&&FireAnimationTimer>=16){
        mario->pallete=PALLETE_INV3OW;
    }
    //repeat diff for end
    if(FireAnimationTimer<16&&FireAnimationTimer>=12){
        mario->pallete=PALLETE_INV1;
    }
    if(FireAnimationTimer<12&&FireAnimationTimer>=8){
        mario->pallete=PALLETE_INV2OW;
    }
    if(FireAnimationTimer<8&&FireAnimationTimer>=4){
        mario->pallete=PALLETE_FIRE;
    }
    if(FireAnimationTimer<4&&FireAnimationTimer>=0){
        mario->pallete=PALLETE_FIRE;
    }
    FireAnimationTimer--;
}

void addInstaDeathAnimation(int index,int direction,int score){//enemyanimation.c
    //int score=gameState.scoreCombo;
    if(index<0||index>5){
        SDL_Log("something deep in the code is feeding garbage data ");
        return;
    }
    if(gameState.enemyList[index].id==PIRANHAPLANT){

        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
        (*PlayerScore)+=scoreArray[score];
        DestroyEnemy(index);
        return;
    }
    gameState.enemyList[index].state=DEAD;
    gameState.enemyList[index].rotState=ROT_FLIPPED;
    gameState.enemyList[index].frames=0;
    gameState.enemyList[index].xSpeed=direction;
    gameState.enemyList[index].ySpeed=-2;
    addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
    (*PlayerScore)+=scoreArray[score];
}
void updateMarioStarEffect(Player *mario){
    static int starEffectUpdate=0;
    if(starEffectUpdate){
        int baseMarioPallete = mario->hasFire ? PALLETE_FIRE : PALLETE_MARIO;
        //if(mario->pallete)
        switch (mario->pallete)
        {
        case PALLETE_INV1:
            mario->pallete=PALLETE_INV2OW;
            break;
        case PALLETE_INV2OW:
            mario->pallete=baseMarioPallete;
            break;
        case PALLETE_INV3OW:
            mario->pallete=PALLETE_INV1;
            break;
        default:
            mario->pallete=PALLETE_INV3OW;
            break;
        }
    }
    starEffectUpdate = !starEffectUpdate;
}
void updateAnimations(Player *mario){
    if(!gameState.gamePause){
    if(gameState.bouncingBlock.tile_pointer!=NULL){
       animateTheBlock();
    }
    updateEnemy();
    animateFragments();
    animateFireBallExplosion();
    if(mario->starTimer){
    updateMarioStarEffect(mario);
    }
}
    updateSpriteState();
    if(gameState.currentSpriteIndex>0){
        //SDL_Log("bouncing coin");
    for(int i = 0;i<gameState.currentSpriteIndex;i++){
        if(gameState.tempSprites[i].isCoin){
        bounceCoin(i);
        }else{
        scoreBoxAnim(i);
        }
    }
    }
fireFlowerAnimation();
starAnimation();
    if(gameState.gamePause){
        marioFreezeAnimation();
        if(FireAnimationTimer){
            FirePowerUpAnimation(mario);
        }
    }
}