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
    COINDEFAULT,
    COINFLASH1,
    COINFLASH2,
};
void updateAnimations();
int getCoinOffset();
int getCoinState();
void updateCoinState();
void changeMarioAnimationState(Player *mario,int input,bool jumping,int runState);

#endif