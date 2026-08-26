#include"../include/game.h"
#include"../include/animation.h"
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
void InitGameState(){
    gameState.frameCounter=0;
    gameState.timer=400;
    gameState.pFrameRuleCounter=&frameRule;
    gameState.world=1;
    gameState.level=1;
    gameState.currentEnemyIndex=0;
    gameState.currentSpriteIndex=0;
    gameState.currentFragmentIndex=0;
    gameState.currentFireBallIndex=0;
    gameState.loading=0;
    gameState.levelPallete=SNOW_SPECIAL;
    gameState.worldType=OVERWORLD;
    gameState.specialPallete=NONE_SPECIAL;
    gameState.backgroundColor=tileColor;
    memset((void *)&gameState.bouncingBlock,0,sizeof(BouncyBlock));
    memset((void *)&gameState.enemyList[0],0,sizeof(Enemy)*5);
    memset((void *)&gameState.tempSprites[0],0,sizeof(tempSprite)*3);
    memset((void *)&gameState.fragmentList[0],0,sizeof(brickFragments)*8);
    memset((void *)&gameState.fireBalls[0],0,sizeof(fireBall)*2);
}