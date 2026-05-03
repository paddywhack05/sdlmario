#include<SDL3/SDL.h>
#include "../include/game.h"
#include"../include/constants.h"
#include"../include/level.h"
#include<stdlib.h>
void loadcols(meta_tile **tileMap){

    for (int i = 0; i < cols; i++)
    {
        tileMap[i]=calloc(cols,sizeof(meta_tile));
    }

}
meta_tile** loadmap(){
    meta_tile **tileMap = malloc(sizeof(meta_tile*)*rows);
    loadcols(tileMap);
for(int i = 0;i<rows;i++){
    for (int j = 0; j < cols; j++)
    {
        tileMap[i][j].layer=1;
        tileMap[i][j].tile_type=1;
    }
}
return tileMap;
}
