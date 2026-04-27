#include"../include/marioMovement.h"
#include "../include/game.h"

void acclerate(Player *mario){
    float nextpos = mario->x+mario->xSpeed;
    if(nextpos+mario->w<256&&nextpos>0){
    mario->x+=mario->xSpeed;
    }else{
        mario->x = (mario->x > 200) ?256-mario->w : 0;
        mario->xSpeed = 0;
    }
}
void friction(Player *mario){
    if(mario->xSpeed>0){
        mario->xSpeed-=subpixel*2;
        mario->xSpeed = (mario->xSpeed <= 0) ? 0 : mario->xSpeed;
    }else if(mario->xSpeed!=0){
        mario->xSpeed+=subpixel*2;
        mario->xSpeed = (mario->xSpeed >= 0) ? 0 : mario->xSpeed;
    }
}
void speedCheck(Player *mario){
    if(mario->xSpeed>3){

    }
    if(mario->ySpeed<-4){
        mario->ySpeed = -4;
    }
}