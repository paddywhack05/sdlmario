#include"../include/marioMovement.h"
#include "../include/game.h"
#include "../include/constants.h"
#include "../include/animation.h"
#include "../include/camera.h"
#include "../include/collision.h"
#include "../include/power.h"
#include "../include/level.h"
#include "../include/waterMovement.h"
void jump(Player *mario,int framesHeld);
void gravity(Player *mario);
void positionCheck(Player *mario);
   int framesJumpHeld=0;
   bool canincrease=false;
   bool jumping=false;
   bool jumpExpired=false;
   int lastinput = -3;
   int runstate=WALKING;
   float runSpeed=1.5;
void manageInput(Player *mario,const bool *state){
    //const bool *state = SDL_GetKeyboardState(NULL);
   // bool isInput=false;
   if(gameState.levelPallete==UNDERWATER){
        waterInput(mario,state);
        return;
   }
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
    if(state[SDL_SCANCODE_LSHIFT] == true){
        runstate=RUNNING;
        runSpeed=2.5;
    }else{
        runstate=WALKING;
        runSpeed=1.5;
    }
    }
        if(state[SDL_SCANCODE_S] == true){

            if(!mario->crouched&&!mario->grounded){
                        //mario->crouched=true;
            }else if(mario->isBig){
                mario->crouched=true;
            }else{
                mario->crouched=false;
            }
        //mario->crouched=true;
        }else{
        if(mario->grounded){
            mario->crouched=false;
        }
        //mario->crouched=false;
    }
    if(state[SDL_SCANCODE_D] == true){
        if(mario->crouched&&mario->grounded){
            mario->crouched=false;
            friction(mario);
        }else{
            if(mario->xSpeed<0){
            speedAdded+=subsubpixel*24/*subpixel*/;
            mario->xSpeed+=subsubpixel*24/*subpixel*/;
            //friction(mario);
        }else{
            speedAdded+=subsubpixel*12;
            mario->xSpeed+=subsubpixel*12;
        }
        }
        //mario->x = mario->x-cameraPos;
        inputScancode = SDL_SCANCODE_D;
        
    }else{
        //cameraLock=0; idk why i put this
    }
    if(state[SDL_SCANCODE_A] == true){
        if(mario->crouched&&mario->grounded){
        
            mario->crouched=false;
            friction(mario);
        }else{
          //  speedAdded-=subsubpixel*12;
          //  mario->xSpeed-=subsubpixel*12;
        if(mario->xSpeed>0){
            speedAdded-=subsubpixel*24;
            mario->xSpeed-=subsubpixel*24;
            //friction(mario);
        }else{
            speedAdded-=subsubpixel*12;
            mario->xSpeed-=subsubpixel*12;
        }
        }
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
    if(state[SDL_SCANCODE_SPACE] == true){
        if(!jumpExpired){
            if(mario->grounded==true&&framesJumpHeld==0){
            framesJumpHeld++;
            jump(mario,framesJumpHeld);
            canincrease=true;
            }else if(canincrease){
            framesJumpHeld++;
            jump(mario,framesJumpHeld);
            }
        }
        
    }else{
        framesJumpHeld=0;
        canincrease=false;
        jumpExpired=false;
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
   SkipInput:
    updateMapOffSet();
    gravity(mario);
    acclerate(mario);
   if(mario->grounded==true&&framesJumpHeld!=1){
    jumping=false;
    //SDL_Log("jump end");
    //jumping = (mario->grounded) ? false : true;
   }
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
        friction(mario);
    }
    speedCheck(mario);
    //friction(mario);
    updateMapOffSet();
    changeMarioAnimationState(mario,inputScancode,jumping,runstate);
}
void acclerate(Player *mario){
    //float nextpos = mario->x+mario->xSpeed;
    mario->x+=mario->xSpeed;
    //collisionCheck(mario);
    //groundCheck(mario);
    //bumpCheck(mario);
    //speedCheck(mario,speedAdded);
}
void applyYVelocity(Player *mario){
    if(mario->ySpeed > MAXFALLSPEED){
        mario->ySpeed = MAXFALLSPEED;
    }
        mario->y+=mario->ySpeed;
    if(mario->y>=height+mario->h){
        //mario->y=height-mario->h;
        //mario->grounded=true;
        SDL_Log("mario dead from falling");
    }
    if(mario->ySpeed<0){
    //SDL_Log("mario jump speed %f,is grounded %d,x pos %f",mario->ySpeed,mario->grounded,mario->x);
    }
}
void jump(Player *mario,int framesHeld){
    if(mario->grounded==true&&framesHeld==1){
        mario->ySpeed-=3;
        jumping=true;
        mario->grounded=false;
        //applyYVelocity(mario);
    }else if(mario->grounded==false&&framesHeld>1&&framesHeld<20){
        mario->ySpeed-=0.125;
        jumping=true;
        //applyYVelocity(mario);
    }
   // speedCheck(mario);
}
void cancelJump(){
    canincrease=false;
    jumping=false;
    framesJumpHeld=0;
    canincrease=false;
    jumpExpired=true;
}
void gravity(Player *mario){
    //SDL_Log("Gravity %f",mario->ySpeed);
    //headHitCheck(mario);
    if(mario->grounded==false){
        mario->ySpeed+=0.125;
    }else if(mario->ySpeed>0.0){
        mario->ySpeed=0;
    }
        applyYVelocity(mario);
    //SDL_Log("%f",mario->y);
    //speedCheck(mario);
}

void friction(Player *mario){
    if(mario->xSpeed>0){
        mario->xSpeed-=subpixel;
        mario->xSpeed = (mario->xSpeed <= 0) ? 0 : mario->xSpeed;
    }else if(mario->xSpeed!=0){
        mario->xSpeed+=subpixel;
        mario->xSpeed = (mario->xSpeed >= 0) ? 0 : mario->xSpeed;
    }
}
void speedCheck(Player *mario){
    if(mario->xSpeed>MAXRUNSPEED){
        mario->xSpeed=MAXRUNSPEED;
    }
    if(mario->xSpeed<-MAXRUNSPEED){
        mario->xSpeed=-MAXRUNSPEED;
    }
    if(mario->xSpeed>runSpeed){
        mario->xSpeed = runSpeed;
    }
    if(mario->xSpeed<-runSpeed){
        mario->xSpeed = -runSpeed;        
    }
    //positionCheck(mario);
   // if(mario->ySpeed<-4){
   //     mario->ySpeed = -4;
   // }
}
void positionCheck(Player *mario){
    if(mario->x>width/2){
        mario->x=width/2;
    }
}