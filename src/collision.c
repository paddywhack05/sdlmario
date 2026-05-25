#include"../include/marioMovement.h"
#include "../include/game.h"
#include "../include/constants.h"
#include "../include/camera.h"
#include "../include/level.h"
#include "../include/collision.h"
#include <SDL3/SDL.h>
bool groundCheck(Player *mario){
    updateMapOffSet();
    //if(mario->y / 16.0){

    //}
    int marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet; //-//(int)SDL_round(SDL_fmod(cameraPos,16.0));
    int marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    float realMarioX = (mario->x+cameraPos);//+SDL_round(SDL_fmod(cameraPos,16.0))
    if(mario->y/16.0-(marioTileY*16) < 5){
        //SDL_Log("mario y %f",mario->y);
    }
    if(marioTileY<0||marioTileY>14 ||marioTileX<0){
        return false;
    }
    for(int i = -2;i<3;i++){
        if(tileMap[marioTileY][marioTileX+i].isFloor){
        if(realMarioX >= (marioTileX+i)*16 && realMarioX <= (((marioTileX+i)*16)+16) || realMarioX+16 >= (marioTileX+i)*16 && realMarioX+16 <= (((marioTileX+i)*16)+16)){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
        }
        }
    }
   float padding=0;//-SDL_round(SDL_fmod(cameraPos,16.0));
   /*    if(tileMap[marioTileY][marioTileX].isFloor){
        SDL_Log("checking 0");
        if(realMarioX >= ((marioTileX)*16)-16+padding && realMarioX >= (((marioTileX)*16)+16)+padding){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
        }
    }*/
    /*if(tileMap[marioTileY][marioTileX].isFloor){
        SDL_Log("checking 0");
        if(realMarioX >= ((marioTileX)*16) && realMarioX >= (((marioTileX)*16)+16) - padding){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
        }
    }
    if(tileMap[marioTileY][marioTileX+1].isFloor){
        SDL_Log("checking 1");
        if(realMarioX >= (marioTileX+1)*16 && realMarioX <= (((marioTileX+1)*16)+16) - padding){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
       mario->grounded=true;
        return true;
        }
    }
    if(tileMap[marioTileY][marioTileX+2].isFloor){
        SDL_Log("checking 2");
        if(realMarioX >= (marioTileX+2)*16 && realMarioX <= (((marioTileX+2)*16)+16) - padding){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
       mario->grounded=true;
        return true;
        }
    }
    if(tileMap[marioTileY][marioTileX-1].isFloor){
        SDL_Log("checking 3");
        if(realMarioX >= (marioTileX-1)*16+padding && realMarioX <= (((marioTileX-1)*16)+16) - padding){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
        }
    }
    if(tileMap[marioTileY][marioTileX-2].isFloor){
            SDL_Log("checking 4");
        if(realMarioX >= (marioTileX-2)*16 + padding && realMarioX <= (((marioTileX-2)*16)+16) - padding){
            SDL_Log("cooliding with da floor");
        
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
        }
    }*/
    return false;
}