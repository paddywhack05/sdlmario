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
    CROUCHED=6,
    THROWING,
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
void updateAnimations(Player *mario);
int getFlashOffset();
int getFlashState();
void updateFlashState();
void changeMarioAnimationState(Player *mario,int input,bool jumping,int runState);
void AddBlockBounce(meta_tile *bouncyBlock,int y, int x);
void AddBrickFragments(meta_tile *brickBlock,int y, int x);
void addCoinAnimation(int x,int y);
void marioDeathAnimation(Player *mario);
void powerUpSpawnAnimation(Enemy *powerUp);
void throwingAnimation();
void AddFireBallExplosion(int index);
int getThrowTime();
void AddFreezeAnimation();
void addFirePowerUpAnimation();
void addInstaDeathAnimation(int index,int direction,int score);
void addScoreBox(int y, int x,int score);

#endif