#include "../include/game.h"
#include "../include/animation.h"
void changeMarioAnimationState(Player *mario,int input){
    int frame=0;
    if(mario->xSpeed!=0){
        if(mario->grounded==true&&mario->xSpeed>0){
        mario->mirrored=false;
        }
        else if(mario->grounded==true&&mario->xSpeed<0){ 
        mario->mirrored=true;
        }
    }
    if(mario->grounded==false){
        mario->animationState=JUMPING;
        return;
    }
        if(input ==SDL_SCANCODE_D&&mario->xSpeed<0){
        mario->animationState=SLOWING;
        return;
    }
    if(input ==SDL_SCANCODE_A&&mario->xSpeed>0){
        mario->animationState=SLOWING;
        return;
    }
    if(mario->xSpeed==0){
        if(mario->animationState==SLOWING){
            mario->mirrored = mario->mirrored ? false : true;
        }
        mario->animationState=IDLE;
        return;
    }
    if(mario->xSpeed>0||mario->xSpeed<0){
        mario->animationState=RUN2;
        return;
    }
}