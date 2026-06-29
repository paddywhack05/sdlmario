#ifndef MARIOMOVEMENT_H_
#define MARIOMOVEMENT_H_
#include"game.h"
#define MAXRUNSPEED 3.5
#define MAXFALLSPEED 4.3125
void manageInput(Player *mario,const bool *state);
void acclerate(Player *mario,float speedAdded);
void friction(Player *mario);
void speedCheck(Player *mario,float speedAdded);
void cancelJump();
enum runState{
    WALKING,
    RUNNING,
    SPRINTING,
};

#endif