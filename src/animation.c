#include "../include/game.h"
#include "../include/animation.h"
#include "../include/marioMovement.h"
int runFrame=0;
int flashFrame=0;
int flashState=FLASHDEFAULT;
void changeMarioAnimationState(Player *mario,int input,bool jumping,int runState){
    if(mario->grounded==false&&jumping==false){
        //SDL_Log("falling");
        runFrame=0;
        return;
    }
    if(mario->xSpeed!=0){
        if(mario->grounded==true&&mario->xSpeed>0){
        mario->mirrored=false;
        }
        else if(mario->grounded==true&&mario->xSpeed<0){ 
        mario->mirrored=true;
        }
    }
    if(jumping){
        runFrame=0;
        mario->animationState=JUMPING;
        return;
    }
    if((input ==SDL_SCANCODE_D&&mario->xSpeed<0)||(input ==SDL_SCANCODE_A&&mario->xSpeed>0)){
        mario->animationState=SLOWING;
        runFrame=0;
        return;
    }
    if(mario->xSpeed>0||mario->xSpeed<0){
        //(mario->animationState < 3) ? (mario->animationState++) : (mario->animationState=1);
        runFrame++;
        int cycleSpeed = (runState==WALKING) ? 6 : 4;
        //SDL_Log("run frame %d",runFrame);
        if(mario->animationState<4&&mario->animationState){
            if(runFrame>=cycleSpeed){
            (mario->animationState < 3) ? (mario->animationState++) : (mario->animationState=1);
            runFrame=0;
            }
        }else{
            runFrame=0;
            mario->animationState=RUN1;
        }
        //if(runFrame>4){
        //    runFrame=0;
        //}
        //mario->animationState=RUN2;
        return;
    }
    if(mario->xSpeed==0){
       // if(mario->animationState==SLOWING){
       //     mario->mirrored = mario->mirrored ? false : true;
        //}
        mario->animationState=IDLE;
        return;
    }
}
//12321
bool reversed=false;
void updateFlashState(){
    flashFrame++;
    switch (flashState)
    {
    case FLASHDEFAULT:
        if(flashFrame == 24){
            flashState=FLASH1;
            flashFrame=0;
        }
        break;
    case FLASH1:
        if(flashFrame == 8){
            /*if(reversed){
               flashState=flashDEFAULT;
               reversed = false;
            }else{
                flashState=flashFLASH2;
            }*/
            flashState = (reversed) ? FLASHDEFAULT : FLASH2;
            reversed=false;
            flashFrame=0;
        }
        break;
    case FLASH2:
        if(flashFrame == 8){
            flashState=FLASH1;
            reversed = (reversed) ? false : true;
            flashFrame=0;
        }
        break;            
    default:
        break;
    }
}
int getFlashOffset(){
return (flashState*16)+flashState;
}
int getFlashState(){
    return flashState;
}
void updateAnimations(){

}