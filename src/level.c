#include<SDL3/SDL.h>
//#include "../include/game.h"
#include"../include/constants.h"
#include"../include/level.h"
meta_tile** tileMap;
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
void loadmap(){
    meta_tile **newMap = SDL_malloc(sizeof(meta_tile*)*rows);
    if(newMap==NULL){
        SDL_Log("ERR");
        SDL_Quit();
    }
    loadcols(newMap);
for(int i = 0;i<rows;i++){
    for (int j = 0; j < cols; j++)
    {
        if(i == height / 16 - 2||i == height / 16 - 1){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GROUNDBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        if(i == height / 16 - 4 &&j>20 && j<25){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GROUNDBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        if(i == height / 16 - 4 &&j==35 || i == height / 16 - 4 &&j==37 || i == height / 16 - 4 &&j==40 || i == height / 16 - 4 &&j==41){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GROUNDBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        if(i == height / 16 - 3 &&j==12){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GROUNDBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        /*if(j%2==0){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=1;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=32+2;
        newMap[i][j].tile_frect.y=16;
        }else{
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=0;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }*/
       if(i==6&&j>30&&j<40){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=COIN;
        newMap[i][j].isFloor=false;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_COINS;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=298;
        newMap[i][j].tile_frect.y=95;
       }
       if(i == 7&&j>30&&j<40){
        
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=BRICKBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=true;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=34;
        newMap[i][j].tile_frect.y=16;
       }
       if(i==6&&j==35){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GOOMBA;
        newMap[i][j].isFloor=false;
        newMap[i][j].interactable=false;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
       }
        if(i==8&&j==25||i==8&&j==27){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=COINQUESTIONBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=true;
        newMap[i][j].tile_Pallete=TILE_COINS;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=298;
        newMap[i][j].tile_frect.y=78;
        }
        if(i==8&&j==26||i==8&&j==28||i==8&&j==29){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=COINQUESTIONBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=true;
        newMap[i][j].tile_Pallete=TILE_COINS;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=298;
        newMap[i][j].tile_frect.y=78;
        }
        if(i==12&&j==7||i==12&&j==8){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=COIN;
        newMap[i][j].isFloor=false;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_COINS;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=298;
        newMap[i][j].tile_frect.y=95;
        }
        if(i==11&&j==14||i==11&&j==15){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=COIN;
        newMap[i][j].isFloor=false;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_COINS;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=298;
        newMap[i][j].tile_frect.y=95;
        }
        if(i==(height/16)-3&&j==58||i==(height/16)-3&&j==60){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GOOMBA;
        newMap[i][j].isFloor=false;
        newMap[i][j].interactable=false;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        if(i==(height/16)-3&&j==78){
            newMap[i][j].layer=1;
            newMap[i][j].tile_type=GREENKOOPA;
            newMap[i][j].isFloor=false;
            newMap[i][j].interactable=false;

            newMap[i][j].tile_frect.w=16;
            newMap[i][j].tile_frect.h=24;
            newMap[i][j].tile_frect.x=96;
            newMap[i][j].tile_frect.y=8;
        }
        if(i==(height/16)-3&&j==98){
            newMap[i][j].layer=1;
            newMap[i][j].tile_type=BUZZYBEATLE;
            newMap[i][j].isFloor=false;
            newMap[i][j].interactable=false;

            newMap[i][j].tile_frect.w=16;
            newMap[i][j].tile_frect.h=16;
            newMap[i][j].tile_frect.x=512;
            newMap[i][j].tile_frect.y=16;
        }
        if(i == height / 16 - 3 &&j==52){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GROUNDBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        if(i == height / 16 - 3 &&j==62){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=GROUNDBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=false;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=0;
        newMap[i][j].tile_frect.y=16;
        }
        if(i==height / 16 -5 && j>70 &&j<85){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=BRICKBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=true;
        newMap[i][j].tile_Pallete=TILE_GROUND;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=34;
        newMap[i][j].tile_frect.y=16;
        }
        if(i==8&&j==50){
        newMap[i][j].layer=1;
        newMap[i][j].tile_type=POWERQUESTIONBLOCK;
        newMap[i][j].isFloor=true;
        newMap[i][j].interactable=true;
        newMap[i][j].tile_Pallete=TILE_COINS;

        newMap[i][j].tile_frect.w=16;
        newMap[i][j].tile_frect.h=16;
        newMap[i][j].tile_frect.x=298;
        newMap[i][j].tile_frect.y=78;
        }
    }
}
tileMap = newMap;
//return tileMap;
}
