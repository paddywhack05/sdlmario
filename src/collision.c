#include"../include/marioMovement.h"
#include "../include/game.h"
#include "../include/constants.h"
#include "../include/camera.h"
#include "../include/level.h"
#include "../include/collision.h"
#include <SDL3/SDL.h>
    int marioTileX = 0;
    int marioTileY = 0;
    float realMarioX = 0;
void checkMarioFloorPos(Player *mario,int i){
        if(realMarioX >= (marioTileX+i)*16 && realMarioX <= (((marioTileX+i)*16)+16) || realMarioX+16 >= (marioTileX+i)*16 && realMarioX+16 <= (((marioTileX+i)*16)+16)){
            if(mario->y+mario->h < 5+(marioTileY*16)){

            SDL_Log("cooliding with da floor");
        
            mario->y=(marioTileY*16)-mario->h;
            mario->ySpeed=0;
            mario->grounded=true;
            return;
            }
        }
}
bool groundCheck(Player *mario){
    updateMapOffSet();
    //if(mario->y / 16.0){

    //}
    marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    realMarioX = (mario->x+cameraPos);
    if(mario->y/16.0-(marioTileY*16) < 5){
        SDL_Log("mario died");
    }
    if(marioTileY<0||marioTileY>14 ||marioTileX<0){
        return false;
    }
    for(int i = -2;i<3;i++){
        if(tileMap[marioTileY][marioTileX+i].isFloor){
            checkMarioFloorPos(mario,i);
        }
    }
    return false;
}