#ifndef MARIO_H_
#define MARIO_H_
#include"game.h"

extern int *PlayerScore;
extern const float *pMarioX_RO;
void marioLoseLife(Player *mario);
void marioDamage(Player *mario,int enemyIndex);
void incrementCoins(Player *mario);
void makeMarioHitbox(Player *mario);
void marioPowerUp(Player *mario);
int getMarioPoints(Player *mario,SDL_FPoint *pointArray);
void marioInvincibleTick(Player *mario);
void marioSetStarPower(Player *mario);
void initPlayerScorePointer(Player *mario);
#endif
