#include<SDL3/SDL.h>
//#include "../include/game.h"
#include"../include/constants.h"
#include"../include/level.h"
void loadcols(meta_tile **tileMap){
    for (int i = 0; i < rows; i++)
    {
        tileMap[i]=SDL_calloc(cols,sizeof(meta_tile));
        if(tileMap[i]==NULL){
            SDL_Log("ERR");
            SDL_Quit();
        }
    }
}
meta_tile** loadmap(){
    meta_tile **tileMap = SDL_malloc(sizeof(meta_tile*)*rows);
    if(tileMap==NULL){
        SDL_Log("ERR");
        SDL_Quit();
    }
    loadcols(tileMap);
for(int i = 0;i<rows;i++){
    for (int j = 0; j < cols; j++)
    {
        if(j%2==0){
        tileMap[i][j].layer=1;
        tileMap[i][j].tile_type=1;

        tileMap[i][j].tile_frect.w=16;
        tileMap[i][j].tile_frect.h=16;
        tileMap[i][j].tile_frect.x=32+2;
        tileMap[i][j].tile_frect.y=16;
        }else{
        tileMap[i][j].layer=1;
        tileMap[i][j].tile_type=0;

        tileMap[i][j].tile_frect.w=16;
        tileMap[i][j].tile_frect.h=16;
        tileMap[i][j].tile_frect.x=0;
        tileMap[i][j].tile_frect.y=16;
        }
        if(i==13&&j==7){
        tileMap[i][j].layer=1;
        tileMap[i][j].tile_type=COIN;
        tileMap[i][j].tile_frect.w=16;
        tileMap[i][j].tile_frect.h=16;
        tileMap[i][j].tile_frect.x=298;
        tileMap[i][j].tile_frect.y=95;
        }
    }
}
return tileMap;
}
