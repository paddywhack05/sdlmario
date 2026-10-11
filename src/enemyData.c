#include "../include/game.h"
#include "../include/enemyData.h"
#include "../include/enemy.h"
#include <SDL3/SDL.h>
Enemy enemyArray[ENEMYEND];
Enemy *pEnemyStructArray=&enemyArray[0];

Enemy GoombaInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=16;
tile_frect.x=0;
tile_frect.y=16;
    Enemy enemy ={
        .id=GOOMBA,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=16,
        .h=16,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=4,
    };
    return enemy;
}

Enemy GreenKoopaInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=96;
tile_frect.y=8;
    Enemy enemy ={
        .id=GREENKOOPA,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=16,
        .h=24,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=9,
    };
    return enemy;
}
Enemy RedKoopaInit(){
        SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=96;
tile_frect.y=8;
    Enemy enemy ={
        .id=REDKOOPA,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=16,
        .h=24,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=9,
    };
    return enemy;
}
Enemy BuzzyBeatleInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=16;
tile_frect.x=512;
tile_frect.y=16;
    Enemy enemy ={
        .id=BUZZYBEATLE,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=16,
        .h=16,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=4,
    };
    return enemy;
}
Enemy PirranahPlantInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=192;
tile_frect.y=8;
    Enemy enemy ={
        .id=PIRANHAPLANT,
        .layer = BACKGROUND,
        .xSpeed=0,
        .ySpeed=-0.5,//8 subpixels in smb1
        .data1=0,//this is max y in pirranah type
        .data2=0,//timer
        .data3=0,
        .x=8,
        .y=17,//so if you put a piranah object on top of the left top of the pipe it spawns in the right spot
        .selectFrect=tile_frect,
        .w=16,
        .h=24,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=8,
    };
    return enemy;
}
void initEnemyArray(){
enemyArray[GOOMBA]=GoombaInit();
enemyArray[GREENKOOPA]=GreenKoopaInit();
enemyArray[REDKOOPA]=RedKoopaInit();
enemyArray[BUZZYBEATLE]=BuzzyBeatleInit();
enemyArray[PIRANHAPLANT]=PirranahPlantInit();
}
