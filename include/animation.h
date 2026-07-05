#ifndef ANIMATION_H_
#define ANIMATION_H_
#include "game.h"
enum marioAnimation{
    IDLE,
    RUN1,
    RUN2,
    RUN3,
    SLOWING,
    JUMPING,
    DIENG,
};
enum coinAnimation{
    FLASHDEFAULT,
    FLASH1,
    FLASH2,
};
enum spriteAnimation{
    SPRITEDEFAULT,
    SPRITE1,
    SPRITE2,
    SPRITE3,
};
void updateAnimations();
int getFlashOffset();
int getFlashState();
void updateFlashState();
void changeMarioAnimationState(Player *mario,int input,bool jumping,int runState);
void AddBlockBounce(meta_tile *bouncyBlock,int y, int x);
void addCoinAnimation(int x,int y);
void marioDeathAnimation(Player *mario);

#endif