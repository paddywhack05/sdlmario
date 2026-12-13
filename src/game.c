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
    gameState.worldType=OVERWORLD;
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
    memset((void *)&gameState.PRNG[0],0,sizeof(Uint8)*7);
    gameState.PRNG[0]=0xa5;//seed rng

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
void UpdatePrng(){
    //basically a copy of this in dis asm
    //811b: a2 00        PauseSkip
    Uint8 x = 0;//x register
    Uint8 y = 7;//y register
    Uint8 a;//accumulator register
    Uint8 page0;
    bool carry = 0;//carryflag
    a = gameState.PRNG[0];
    page0 = a & 0b00000010;//bitwise and
    a=gameState.PRNG[1];
    a = a & 0b00000010;//bitwise and
    a=a^page0;
    carry=0;
    if(a!=0){//beq branches past set carry so if 0 skip this basically we invert this
        carry=true;
    }
    //>>//right shift ROR
    do{
        bool nextCarry = gameState.PRNG[x] & 0b00000001;//carry is rotated on 6502 right shift moves the value shifted out into the carry this mask does that
        // The old carry enters at the top and the new carry leaves through the bottom
        gameState.PRNG[x]=(gameState.PRNG[x]>>1) | (carry<<7);//the or is to get the old carry to the front
        carry=nextCarry;
        x++;
        y--;
    }while(y!=0);//bne     RotPRandomBit


}

