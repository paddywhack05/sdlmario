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
void gravity(Player *mario,const bool*state);
void applyAcceleration(Player *mario,bool moveLeft);
void positionCheck(Player *mario);
int getGravityIndex(Player *mario);
   int framesJumpHeld=0;
   bool canincrease=false;
   bool jumping=false;
   bool jumpExpired=false;
   int lastinput = -3;
   int runstate=WALKING;
   float xSpeedCap=1.5;
   int acceleration=152;//walking speed 228 running
   int runTimer=0;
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
//----------------Actual ground movement code----------------------
//SDL_Log("mario x speed %f",mario->xSpeed);
    if(mario->grounded){
    if(state[SDL_SCANCODE_LSHIFT] == true){
        runstate=RUNNING;
        xSpeedCap=2.5;
        acceleration=228;
        runTimer=10;
    }else{
        if(!runTimer){
        runstate=WALKING;
        xSpeedCap=1.5;
        acceleration=152;
        }else{
            runTimer--;
        }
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
            //friction(mario);
        }else{
            if(!(mario->mirrored==false&&mario->xSpeed>0)){
            //speedAdded+=subsubpixel*24/*subpixel*/;
            //mario->xSpeed+=subsubpixel*24/*subpixel*/;
            SDL_Log("using doublespped d");
            int doubledAccel = acceleration*2;
            if(doubledAccel>256){
                mario->xSpeed+=subpixel;
                doubledAccel-=256;
            }
            mario->subXSpeed += doubledAccel;
            applyAcceleration(mario,false);

        }else{
            //speedAdded+=subsubpixel*12;
            //mario->xSpeed+=subsubpixel*12;
            mario->subXSpeed += acceleration;
            applyAcceleration(mario,false);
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
            //friction(mario);
        }else{
          //  speedAdded-=subsubpixel*12;
          //  mario->xSpeed-=subsubpixel*12;
        if(!(mario->mirrored==true && mario->xSpeed<0)){
            //speedAdded-=subsubpixel*24;
            //mario->xSpeed-=subsubpixel*24;
            SDL_Log("using doublespped a");
            int doubledAccel = acceleration*2;
            if(doubledAccel>256){
                mario->xSpeed-=subpixel;
                doubledAccel-=256;
            }
            mario->subXSpeed += doubledAccel;
            applyAcceleration(mario,true);
        }else{
            //speedAdded-=subsubpixel*12;
            //mario->xSpeed-=subsubpixel*12;
            mario->subXSpeed += acceleration;
            applyAcceleration(mario,true);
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
        speedCheck(mario);//needed to get the right speed for gravity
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
    speedCheck(mario);
    gravity(mario,state);
    ApplyXSpeed(mario);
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
    //friction(mario);
    updateMapOffSet();
    changeMarioAnimationState(mario,inputScancode,jumping,runstate);
}
void applyAcceleration(Player *mario,bool moveLeft){
    //mimic overflow
    if(mario->subXSpeed>=256){
        if(moveLeft){
        mario->xSpeed-=subpixel;
        }else{
        mario->xSpeed+=subpixel;
        }
        mario->subXSpeed-=256;
    }
}
void ApplyXSpeed(Player *mario){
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
        if(mario->xSpeed<0){
            if(mario->xSpeed<-(1+(8*subpixel))){
                mario->ySpeed=-5;
            }else{
                mario->ySpeed=-4;
            }
        }else{
            if(mario->xSpeed>1+8*subpixel){
                mario->ySpeed=-5;
            }else{
                mario->ySpeed=-4;
            }
        }
       // mario->ySpeed=-5;//-4 walking / 5for running jumps
        jumping=true;
        mario->grounded=false;
        mario->gravityIndex = getGravityIndex(mario);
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

int getGravityIndex(Player *mario){
    int gravity=0;
    //jump 0 = 112*subsubpixel
    //jump 1 = 112*subsubpixel
    //jump 2 = 96*subsubpixel
    //jump 3 = 144*subsubpixel
    //jump 4 = 144*subsubpixel
    if(mario->xSpeed<0){
        if(mario->xSpeed>=-(15*subpixel)){
            //gravity = 112*subsubpixel;
            gravity=0;//1
        }else if(mario->xSpeed>=-(1+(8*subpixel))){
            //gravity=96*subsubpixel;
            gravity=2;
        }else{
            //gravity = 144*subsubpixel;
            gravity=3;//4
        }
    }else{
    if(mario->xSpeed<=15*subpixel){
        //gravity = 112*subsubpixel;
        gravity=0;
    }else if(mario->xSpeed<=1+8*subpixel){
        //gravity=96*subsubpixel;
        gravity=2;
    }else{
        //gravity = 144*subsubpixel;
        gravity=3;
    }
    }

    return gravity;
}
void gravity(Player *mario,const bool *state){
    //SDL_Log("Gravity %f",mario->ySpeed);
    //headHitCheck(mario);
    if(mario->grounded==false){
        //float gravityAmount=0;
        if(mario->ySpeed<0&&state[SDL_SCANCODE_SPACE]&&mario->gravityIndex!=-1){
            //gameState.marioGravity = getJumpGravity(mario);
            //gameState.marioGravity = gameState.gravityArray[getGravityIndex(mario)].JumpGravity;
            gameState.marioGravity = gameState.gravityArray[mario->gravityIndex].JumpGravity;
        }else if(mario->gravityIndex!=-1){
            //gameState.marioGravity = getFallGravity(mario);
            //gameState.marioGravity = gameState.gravityArray[getGravityIndex(mario)].FallGravity;
            gameState.marioGravity = gameState.gravityArray[mario->gravityIndex].FallGravity;
        }else{
            gameState.marioGravity=40*subsubpixel;
        }
        mario->ySpeed+=gameState.marioGravity;
        //mario->ySpeed+=0.125;
    }else if(mario->ySpeed>0.0){
        mario->ySpeed=0;
    }
        applyYVelocity(mario);
    //SDL_Log("%f",mario->y);
    //speedCheck(mario);
}

void friction(Player *mario){
    mario->subXSpeed+=acceleration;
    if(mario->xSpeed<0){
        applyAcceleration(mario,false);
    }else if(mario->xSpeed>0){
        applyAcceleration(mario,true);
    }else{
        mario->xSpeed=0;
    }

    /*if(mario->xSpeed>0){
        mario->xSpeed-=subpixel;
        mario->xSpeed = (mario->xSpeed <= 0) ? 0 : mario->xSpeed;
    }else if(mario->xSpeed!=0){
        mario->xSpeed+=subpixel;
        mario->xSpeed = (mario->xSpeed >= 0) ? 0 : mario->xSpeed;
    }*/
}
void speedCheck(Player *mario){
    if(mario->xSpeed>MAXRUNSPEED){
        mario->xSpeed=MAXRUNSPEED;
    }
    if(mario->xSpeed<-MAXRUNSPEED){
        mario->xSpeed=-MAXRUNSPEED;
    }
    if(mario->xSpeed>xSpeedCap){
        mario->xSpeed = xSpeedCap;
    }
    if(mario->xSpeed<-xSpeedCap){
        mario->xSpeed = -xSpeedCap;        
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