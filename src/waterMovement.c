#include "../include/game.h"
#include "../include/animation.h"
#include "../include/camera.h"
#include "../include/collision.h"
#include "../include/power.h"
#include "../include/waterMovement.h"
#include"../include/marioMovement.h"
#include "../include/constants.h"
   float swimSpeed = 1;
    void waterSpeedCheck(Player *mario);
    void waterFriction(Player *mario);
    void waterGravity(Player *mario);
    int waterAcceleration=152;//accel for
void waterInput(Player *mario,const bool *state){
    mario->gravityIndex=5;
    float speedAdded=0;
    int inputScancode=0;
   static bool backspaceHeld=false;
    if(gameState.inMenu){
        if(state[SDL_SCANCODE_BACKSPACE]){
            if(backspaceHeld==false){
            gameState.menuMode=(gameState.menuMode==LEVELEDITOR) ? ONEPLAYER : gameState.menuMode+1;
        }
            backspaceHeld=true;
        }else{
            backspaceHeld=false;
        }
        goto SkipInput;
    }
    if(mario->grounded){
    
        //runstate=WALKING;
        //runSpeed=1.5;
    }
        if(state[SDL_SCANCODE_S] == true){

            if(!mario->crouched&&!mario->grounded){
                        //mario->crouched=true;
            }else if(mario->isBig){
                mario->crouched=true;
            }else{
                mario->crouched=false;
            }
        }else{
        if(mario->grounded){
            mario->crouched=false;
        }
        //mario->crouched=false;
    }
    if(state[SDL_SCANCODE_D] == true){
        SDL_Log("mario x speed %f",mario->xSpeed);
        if(mario->crouched&&mario->grounded){
            mario->crouched=false;
            waterFriction(mario);
        }else{
        if(!(mario->mirrored==false&&mario->xSpeed>0)){
            //speedAdded-=subsubpixel*24;
            //mario->xSpeed-=subsubpixel*24;
            SDL_Log("using doublespped a");
            int doubledAccel = waterAcceleration*2;
            if(doubledAccel>256){
                mario->xSpeed+=subpixel;
                doubledAccel-=256;
            }
            mario->subXSpeed += doubledAccel;
            applyAcceleration(mario,false);
        }else{
            //speedAdded-=subsubpixel*12;
            //mario->xSpeed-=subsubpixel*12;
            mario->subXSpeed += waterAcceleration;
            applyAcceleration(mario,false);
        }
        }
           waterSpeedCheck(mario);
        //mario->x = mario->x-cameraPos;
        SDL_Log("mario x speed after %f",mario->xSpeed);
        inputScancode = SDL_SCANCODE_D;
        
    }
    if(state[SDL_SCANCODE_A] == true){
        if(mario->crouched&&mario->grounded){
        
            mario->crouched=false;
            waterFriction(mario);
        }else{
            if(!(mario->mirrored==true && mario->xSpeed<0)){
                //speedAdded-=subsubpixel*24;
                //mario->xSpeed-=subsubpixel*24;
                SDL_Log("using doublespped a");
                int doubledAccel = waterAcceleration*2;
                if(doubledAccel>256){
                    mario->xSpeed-=subpixel;
                    doubledAccel-=256;
                }
                mario->subXSpeed += doubledAccel;
                applyAcceleration(mario,true);
            }else{
                //speedAdded-=subsubpixel*12;
                //mario->xSpeed-=subsubpixel*12;
                mario->subXSpeed += waterAcceleration;
                applyAcceleration(mario,true);
            }
        }
           waterSpeedCheck(mario);
        //mario->xSpeed-=subpixel*3;
        if(inputScancode==SDL_SCANCODE_D){
            inputScancode=LplusR;
        }else{
            inputScancode=SDL_SCANCODE_A;
        }
    }
    if(state[SDL_SCANCODE_W] == true){
        if(mario->grounded){
            mario->crouched=false;
        }
        //mario->animationState=IDLE;
    }
    static bool swimPressed=false;
    if(state[SDL_SCANCODE_SPACE] == true){
        if(!swimPressed){
        //mario->ySpeed=-2.5;
        mario->ySpeed=-1.5;
        swimPressed=true;
        mario->grounded=false;
        }
    }else{
        swimPressed=false;
    }
    static bool firePressed=false;
    if(state[SDL_SCANCODE_E]==true&&mario->hasFire){
        if(!firePressed&&!mario->crouched){
            bool success = spawnFireBall(mario);
            if(success){
                throwingAnimation();
            }
            firePressed=true;
        }
    }else{
        firePressed=false;
    }
    /*    if(mario->x>=width/2&&mario->xSpeed>0){
        cameraPos+=mario->xSpeed;
        mario->x -= mario->xSpeed;
    }else if(mario->x>=width/3&&mario->xSpeed>0){
        //cameraPos+=mario->xSpeed/2;
    }*/
   static bool nineHeld=false;
   if(state[SDL_SCANCODE_9]==true){
    if(!nineHeld){
    static bool levelswitch=true;
    if(levelswitch){
        loadLevel(1,1);
        levelswitch = false;
    }
    else{
        loadmap();
        levelswitch = true;
    }
    nineHeld=true;
    }
   }else{
    nineHeld=false;
   }
    ApplyXSpeed(mario);
   SkipInput:
    updateMapOffSet();
   if(!cameraLock){
        if(mario->x>=width/2&&mario->xSpeed>0){
        cameraPos+=mario->xSpeed;
        RcameraPos=SDL_floor(cameraPos);
        mario->x -= mario->xSpeed;
    }else if(mario->x>=width/3&&mario->xSpeed>0){
        cameraPos+=mario->xSpeed/2;
        RcameraPos=SDL_floor(cameraPos);
        mario->x -= mario->xSpeed/2;
    }
   }else {
    cameraLock--;
   }
   if(!inputScancode){
    waterFriction(mario);
   }
   //waterSpeedCheck(mario);
       //waterGravity(mario);
    gravity(mario,state);
    updateMapOffSet();
    SDL_Log("mariois ground %d",mario->grounded);
    if(mario->grounded){
    changeMarioAnimationState(mario,inputScancode,false,WALKING);
    }else{
        marioSwimAnimation(mario,state);
    }

}

void waterFriction(Player *mario){
    SDL_Log("friction");
    if(!mario->grounded){
        return;
    }
    mario->subXSpeed+=waterAcceleration;
    if(mario->xSpeed<0){
        applyAcceleration(mario,false);
    }else if(mario->xSpeed>0){
        applyAcceleration(mario,true);
    }else{
        mario->xSpeed=0;
    }
}
void waterSpeedCheck(Player *mario){
    
    if(mario->grounded){
        if(mario->xSpeed>swimSpeed){
            mario->xSpeed = swimSpeed;
        }
        if(mario->xSpeed<-swimSpeed){
            mario->xSpeed = -swimSpeed;        
        }
    }else{
        if(mario->xSpeed>1.5){
            mario->xSpeed=1.5;
        }
        if(mario->xSpeed<-1.5){
            mario->xSpeed=-1.5;
        }
    }
}
void waterGravity(Player *mario){
    SDL_Log("mario ywatervel %f",mario->ySpeed);
    if(mario->grounded==false){
        mario->ySpeed+=10*subsubpixel;
        SDL_Log("2mario ywatervel %f",mario->ySpeed);
        if(mario->ySpeed>13*subpixel){
            mario->ySpeed=13*subpixel;
        }
        SDL_Log("3mario ywatervel %f",mario->ySpeed);
    }else if(mario->ySpeed>0.0){
        mario->ySpeed=0;
    }
    applyYVelocity(mario);
}