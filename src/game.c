#include"../include/game.h"
#include"../include/animation.h"
#include<SDL3/SDL.h>
SDL_FRect baseMarioSprite = {
    .x=4,
    .y=7,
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

int frameRule=0;
void frameRuleTick(){
    frameRule = (frameRule==20) ? 0 : frameRule+1;
    if(!frameRule){
        updateAnimations();
        frameRule++;
    }else if(frameRule-1==20){
        frameRule=0;
    }else{
        frameRule++;
    }
}
int levelTime=400;
int timerFrame=0;
void timerTick(){
    if(levelTime){
        timerFrame++;
    if(timerFrame==24){
        timerFrame=0;
        levelTime--;
    }
    }
}