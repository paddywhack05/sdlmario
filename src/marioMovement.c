#include"../include/marioMovement.h"
#include "../include/game.h"
#include "../include/constants.h"
#include "../include/animation.h"
#include "../include/camera.h"
void jump(Player *mario,int framesHeld);
void gravity(Player *mario);
void positionCheck(Player *mario);
   int framesJumpHeld=0;
   bool canincrease=false;
   bool jumping=false;
   int lastinput = -3;
void manageInput(Player *mario,const bool *state){
    //const bool *state = SDL_GetKeyboardState(NULL);
   // bool isInput=false;
    int inputScancode=0;
    if(state[SDL_SCANCODE_D] == true){
        mario->xSpeed+=subpixel*4;
        //updateMapOffSet();
        //mario->x = mario->x-cameraPos;
        inputScancode = SDL_SCANCODE_D;
    }
    if(state[SDL_SCANCODE_A] == true){
        mario->xSpeed-=subpixel*4;
        if(inputScancode==SDL_SCANCODE_D){
            inputScancode=LplusR;
        }else{
            inputScancode=SDL_SCANCODE_A;
        }
    }
    if(state[SDL_SCANCODE_S] == true){
        if(mario->y+2+mario->h <= height){
        mario->y+=2;
        }
    }
    if(state[SDL_SCANCODE_W] == true){
        if(mario->y-2 >= 0){
        mario->y-=2;
        }
    }
    if(state[SDL_SCANCODE_SPACE] == true){
        if(mario->grounded==true&&framesJumpHeld==0){
        framesJumpHeld++;
        jump(mario,framesJumpHeld);
        canincrease=true;
        }else if(canincrease){
        framesJumpHeld++;
        jump(mario,framesJumpHeld);
        }
        
    }else{
        framesJumpHeld=0;
        canincrease=false;
    }
    gravity(mario);
    acclerate(mario);
    friction(mario);
   if(mario->grounded==true&&framesJumpHeld!=1){
    jumping=false;
    //SDL_Log("jump end");
    //jumping = (mario->grounded) ? false : true;
   }
    if(mario->x==width/2){
        cameraPos+=mario->xSpeed;
    }
    changeMarioAnimationState(mario,inputScancode,jumping);
}
void acclerate(Player *mario){
    float nextpos = mario->x+mario->xSpeed;
    if(nextpos+mario->w<256&&nextpos>0){
    mario->x+=mario->xSpeed;
    }else{
        mario->x = (mario->x > 200) ?256-mario->w : 0;
        mario->xSpeed = 0;
    }
    speedCheck(mario);
}
void applyYVelocity(Player *mario){
    float nextpos = mario->y+mario->ySpeed;
        if(nextpos <=height){
        mario->y+=mario->ySpeed;
        }else{
            mario->y=nextpos;
        }
    if(mario->y>=height-mario->h){
        mario->y=height-mario->h;
        mario->grounded=true;
    }
    if(mario->ySpeed<0){
    SDL_Log("mario jump speed %f,is grounded %d",mario->ySpeed,mario->grounded);
    }
}
void jump(Player *mario,int framesHeld){
    if(mario->grounded==true&&framesHeld==1){
        mario->ySpeed-=4;
        jumping=true;
        //mario->grounded=false;
        //applyYVelocity(mario);
    }else if(mario->grounded==false&&framesHeld>1&&framesHeld<10){
        mario->ySpeed-=0.125;
        jumping=true;
        //applyYVelocity(mario);
    }
   // speedCheck(mario);
}

void gravity(Player *mario){
    if(!(mario->y>=height-mario->h)){
        //mario->y=height-mario->h;
        mario->grounded=false;
    }
    if(mario->grounded==false){
        mario->ySpeed+=0.125;
    }else if(mario->ySpeed>0.25){
        mario->ySpeed=0.25;
    }
    
    applyYVelocity(mario);
    speedCheck(mario);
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
    if(mario->xSpeed>3.5){
        mario->xSpeed=3.5;
    }
    if(mario->xSpeed<-3.5){
        mario->xSpeed=-3.5;
    }
    positionCheck(mario);
   // if(mario->ySpeed<-4){
   //     mario->ySpeed = -4;
   // }
}
void positionCheck(Player *mario){
    if(mario->x>width/2){
        mario->x=width/2;
    }
}