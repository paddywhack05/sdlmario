#include"../include/game.h"
#include"../include/animation.h"
#include "../include/constants.h"
#include<SDL3/SDL.h>
SDL_FRect baseMarioSprite = {
    .x=80,
    .y=32,
    .w=16,
    .h=16,
};
SDL_Color bgColor={
    .r=148,
    .g=148,
    .b=255,
    .a=255,
};
SDL_Color marioColor={
    .r=170,
    .g=10,
    .b=10,
    .a=255,
};
SDL_Color greenColor={
    .r=0,
    .g=255,
    .b=0,
    .a=255,
};
SDL_Color tileColor={
    .r=0,
    .g=0,
    .b=0,
    .a=255,
};

Uint8 frameRule=0;
void frameRuleTick(){
    frameRule = (frameRule==0) ? 20 : frameRule-1;
    /*if(!frameRule){
        //updateAnimations();
        frameRule++;
    }else if(frameRule-1==20){
        frameRule=0;
    }else{
        frameRule++;
    }*/
}
int timerFrame=0;
void timerTick(){
    if(gameState.timer){
        timerFrame++;
    if(timerFrame==24){
        timerFrame=0;
        gameState.timer--;
    }
    }
}
game_t gameState;
int scoreArray[11];
void initGravityArray(GravityValues *gravArr){
        //jump 0 = 32*subsubpixel
    //jump 1 = 32*subsubpixel
    //jump 2 = 30*subsubpixel
    //jump 3 = 40*subsubpixel
    //jump 4 = 40*subsubpixel

        //jump 0 = 112*subsubpixel
    //jump 1 = 112*subsubpixel
    //jump 2 = 96*subsubpixel
    //jump 3 = 144*subsubpixel
    //jump 4 = 144*subsubpixel
    gravArr[0].FallGravity=112*subsubpixel;
    gravArr[0].JumpGravity=32*subsubpixel;

    gravArr[1].FallGravity=112*subsubpixel;
    gravArr[1].JumpGravity=32*subsubpixel;

    gravArr[2].FallGravity=96*subsubpixel;
    gravArr[2].JumpGravity=30*subsubpixel;

    gravArr[3].FallGravity=144*subsubpixel;
    gravArr[3].JumpGravity=40*subsubpixel;

    gravArr[4].FallGravity=144*subsubpixel;
    gravArr[4].JumpGravity=40*subsubpixel;

    //swim gravs
    gravArr[5].FallGravity=10*subsubpixel;
    gravArr[5].JumpGravity=13*subsubpixel;//its higher ik its weird you hold space you go lower but its like that in the original
    //gravArr[6]
    //gravArr[6]
}
void InitGameState(){
    gameState.frameCounter=0;
    gameState.timer=400;
    gameState.pFrameRuleCounter=&frameRule;
    gameState.world=1;
    gameState.level=1;
    //gameState.currentEnemyIndex=SPECIAL_SLOT;
    gameState.currentSpriteIndex=0;
    gameState.currentFragmentIndex=0;
    gameState.currentFireBallIndex=0;
    gameState.loading=0;
    gameState.levelPallete=CASTLE;
    gameState.worldType=CASTLE;
    gameState.specialPallete=NONE_SPECIAL;
    gameState.backgroundColor=tileColor;
    gameState.scoreCombo=0;
    gameState.shellScoreCombo=0;
    gameState.menuMode=ONEPLAYER;
    gameState.inMenu=true;
    gameState.marioGravity=40*subsubpixel;//default
    initGravityArray(&gameState.gravityArray[0]);
    memset((void *)&gameState.bouncingBlock,0,sizeof(BouncyBlock));
    memset((void *)&gameState.enemyList[0],0,sizeof(Enemy)*6);
    memset((void *)&gameState.tempSprites[0],0,sizeof(tempSprite)*3);
    memset((void *)&gameState.fragmentList[0],0,sizeof(brickFragments)*8);
    memset((void *)&gameState.fireBalls[0],0,sizeof(fireBall)*2);


    memset((void *)&scoreArray[0],0,sizeof(int)*11);
    scoreArray[0]=100;
    scoreArray[1]=200;
    scoreArray[2]=400;
    scoreArray[3]=500;
    scoreArray[4]=800;

    scoreArray[5]=1000;
    scoreArray[6]=2000;
    scoreArray[7]=4000;
    scoreArray[8]=5000;
    scoreArray[9]=8000;    
    scoreArray[10]=0;    
}