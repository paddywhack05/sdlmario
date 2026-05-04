#include<SDL3/SDL.h>
#include "../include/game.h"
#include"../include/constants.h"
#include"../include/level.h"
#include<stdlib.h>
void loadcols(meta_tile **tileMap){

    for (int i = 0; i < rows; i++)
    {
        tileMap[i]=calloc(cols,sizeof(meta_tile));
        if(tileMap[i]==NULL){
            SDL_Log("ERR");
            abort();
        }
    }

}
meta_tile** loadmap(){
    meta_tile **tileMap = malloc(sizeof(meta_tile*)*rows);
    if(tileMap==NULL){
        SDL_Log("ERR");
        abort();
    }
    loadcols(tileMap);
for(int i = 0;i<rows;i++){
    for (int j = 0; j < cols; j++)
    {
        if(j%2==0){
        tileMap[i][j].layer=1;
        tileMap[i][j].tile_type=2;
        }else{
        tileMap[i][j].layer=1;
        tileMap[i][j].tile_type=0;
        }
    }
}
return tileMap;
}
