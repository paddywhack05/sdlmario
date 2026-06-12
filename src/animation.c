#include "../include/game.h"
#include "../include/animation.h"
#include "../include/marioMovement.h"
int runFrame=0;
int coinFrame=0;
int coinState=COINDEFAULT;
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
void updateCoinState(){
    coinFrame++;
    switch (coinState)
    {
    case COINDEFAULT:
        if(coinFrame == 24){
            coinState=COINFLASH1;
            coinFrame=0;
        }
        break;
    case COINFLASH1:
        if(coinFrame == 8){
            /*if(reversed){
               coinState=COINDEFAULT;
               reversed = false;
            }else{
                coinState=COINFLASH2;
            }*/
            coinState = (reversed) ? COINDEFAULT : COINFLASH2;
            reversed=false;
            coinFrame=0;
        }
        break;
    case COINFLASH2:
        if(coinFrame == 8){
            coinState=COINFLASH1;
            reversed = (reversed) ? false : true;
            coinFrame=0;
        }
        break;            
    default:
        break;
    }
}
int getCoinOffset(){
return (coinState*16)+coinState;
}
int getCoinState(){
    return coinState;
}
void updateAnimations(){

}