#ifndef MARIOMOVEMENT_H_
#define MARIOMOVEMENT_H_
#include"game.h"
#define MAXRUNSPEED 3.5
#define MAXFALLSPEED 4.3125
void manageInput(Player *mario,const bool *state);
void ApplyXSpeed(Player *mario);
void friction(Player *mario);
void speedCheck(Player *mario);
void cancelJump();
void applyYVelocity(Player *mario);
void gravity(Player *mario,const bool *state);
void applyAcceleration(Player *mario,bool moveLeft);
enum runState{
    WALKING,
    RUNNING,
    SPRINTING,
};

#endif