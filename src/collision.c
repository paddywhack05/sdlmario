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

            //SDL_Log("cooliding with da floor");
        
            mario->y=(marioTileY*16)-mario->h+1;
            //mario->ySpeed=0;
            mario->grounded=true;
            return;
            }
        }
}
bool groundCheck(Player *mario){
    marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    realMarioX = (mario->x+cameraPos);
    if(mario->y/16.0-(marioTileY*16) > 15){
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
bool headHitCheck(Player *mario){
    marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0)-1;
    realMarioX = (mario->x+cameraPos);
    if(mario->y/16.0-(marioTileY*16) > 15){
        SDL_Log("mario died");
    }
    if(marioTileY<0||marioTileY>14 ||marioTileX<0){
        return false;
    }
    for(int i = -2;i<3;i++){
        if(tileMap[marioTileY][marioTileX+i].isFloor){
            if(realMarioX >= (marioTileX+i)*16 && realMarioX <= (((marioTileX+i)*16)+16) || realMarioX+16 >= (marioTileX+i)*16 && realMarioX+16 <= (((marioTileX+i)*16)+16)){
            if(mario->y > (marioTileY*16)+12){
                
            SDL_Log("head hit");
        
            mario->y=(marioTileY*16)+16;
            mario->ySpeed=0;
            //mario->grounded=true;
            return true;
            }
            }
        }
    }
    return false;
}
bool bumpCheck(Player *mario){
    headHitCheck(mario);
    marioTileX = (int)SDL_floor((mario->x/ 16.0)) + mapOffSet;
    marioTileY = (int)SDL_floor((mario->y+mario->h) / 16.0);
    realMarioX = (mario->x+cameraPos);
    for (int i = -1; i < 2; i++){
        for(int j = -2; j<3; j++){
            //mario tile
            int mtx = marioTileX+j;
            int mty =marioTileY+i;
            if(mtx<0||mty<0||mty>=15){
                continue;
            }
            //mario tile pixels
            int mpx = mtx*16;
            int mpy = (mty*16)+1;
            if(tileMap[mty][mtx].isFloor){
                if(realMarioX > mpx && realMarioX < mpx + 16 || realMarioX+16 > mpx && realMarioX + 16 < mpx+16){
                    if(mario->y >= mpy && mario->y < mpy + 16||mario->y + mario->h > mpy && mario->y + mario->h < mpy + 16){
                        SDL_Log("inside block");
                        if(mario->xSpeed>0){
                            mario->xSpeed=0;
                            mario->x-=subpixel*6;
                        }else if(mario->xSpeed!=0){
                            mario->xSpeed=0;
                            mario->x+=subpixel*6;
                        }else{
                            mario->x-=subpixel*6;
                        }
                    }
                }
            }
        }
    }
    
}
void collisionCheck(Player *mario){
    groundCheck(mario);
    bumpCheck(mario);
}