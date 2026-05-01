#ifndef MARIOMOVEMENT_H_
#define MARIOMOVEMENT_H_
#include"game.h"
void manageInput(Player *mario,const bool *state);
void acclerate(Player *mario);
void friction(Player *mario);
void speedCheck(Player *mario);



#endif