#include "../include/game.h"
#include "../include/animation.h"
void changeMarioAnimationState(Player *mario){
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
    if(mario->xSpeed==0){
        mario->animationState=IDLE;
        return;
    }
    if(mario->xSpeed>0||mario->xSpeed<0){
        mario->animationState=RUN2;
        return;
    }
}