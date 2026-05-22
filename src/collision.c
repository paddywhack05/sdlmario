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
    int marioTileX = (int)SDL_floor(mario->x/*-SDL_round(SDL_fmod(cameraPos,16.0))*/ / 16.0) + mapOffSet;
    int marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);

    if(mario->y/16.0-(marioTileY*16) < 5){
        //SDL_Log("mario y %f",mario->y);
    }
    if(tileMap[marioTileY][marioTileX].isFloor){
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
    }
    else if(tileMap[marioTileY][marioTileX+1].isFloor){
        mario->y=(marioTileY*16)-mario->h;
        mario->ySpeed=0;
        mario->grounded=true;
        return true;
    }
    return false;
}