#include "../include/game.h"
#include "../include/enemyData.h"
#include "../include/enemy.h"
#include <SDL3/SDL.h>
Enemy enemyArray[ENEMYEND];
Enemy *pEnemyStructArray=&enemyArray[0];

Enemy GoombaInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=0;
tile_frect.y=8;
    Enemy enemy ={
        .id=GOOMBA,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=-8,
        .selectFrect=tile_frect,
        .w=16,
        .h=24,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=12,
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
        .y=-8,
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
        .y=-8,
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
Enemy GreenParatroopaJumpInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=128;
tile_frect.y=8;
    Enemy enemy ={
        .id=GREENPARATROOPAJUMP,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=-3,//0xFD smb1 does diff with seperate ymf var for decimal
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=-8,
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
tile_frect.h=24;
tile_frect.x=512;
tile_frect.y=8;
    Enemy enemy ={
        .id=BUZZYBEATLE,
        .layer = FOREGROUND,
        .xSpeed=-0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=-8,
        .selectFrect=tile_frect,
        .w=16,
        .h=24,
        .direction=Enemy_Left,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=12,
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
Enemy LakituInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=416;
tile_frect.y=8;
    Enemy enemy ={
        .id=LAKITU,
        .layer = BACKGROUND,
        .xSpeed=0,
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
        .hitBox.y=8,
    };
    return enemy;
}
Enemy SpinyInit(){
    SDL_FRect tile_frect;
tile_frect.w=16;
tile_frect.h=24;
tile_frect.x=480;
tile_frect.y=72;
    Enemy enemy ={
        .id=SPINY,
        .layer = FOREGROUND,
        .state=SHELL,
        .xSpeed=0.5,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=16,
        .h=24,
        .direction=Enemy_Right,

        .hitBox.h=10,
        .hitBox.w=12,
        .hitBox.x=2,
        .hitBox.y=12,
    };
    return enemy;
}   
Enemy YPlatformDInit(){
    SDL_FRect tile_frect;
tile_frect.w=48;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=YPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=1,//8 subpixels in smb1
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=48,
        .h=8,
        .direction=Enemy_Right,

        .hitBox.h=8,
        .hitBox.w=48,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy YPlatformUInit(){
    SDL_FRect tile_frect;
tile_frect.w=48;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=YPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=-1,//8 subpixels in smb1
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=48,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=48,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy SmallYPlatformDInit(){
    SDL_FRect tile_frect;
tile_frect.w=32;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=YPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=1,//16 subpixels in smb1
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=32,
        .h=8,
        .direction=Enemy_Right,

        .hitBox.h=8,
        .hitBox.w=32,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy SmallYPlatformUInit(){
    SDL_FRect tile_frect;
tile_frect.w=32;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=YPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=-1,//16 subpixels in smb1
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=32,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=32,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy SmallRailYPlatUInit(){
        SDL_FRect tile_frect;
tile_frect.w=24;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=RAILPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=-1,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=-4,
        .y=0,
        .selectFrect=tile_frect,
        .w=24,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=24,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy SmallRailYPlatDInit(){
        SDL_FRect tile_frect;
tile_frect.w=24;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=RAILPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=1,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=-4,
        .y=0,
        .selectFrect=tile_frect,
        .w=24,
        .h=8,
        .direction=Enemy_Right,

        .hitBox.h=8,
        .hitBox.w=24,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy ScalePlatformInit(){
        SDL_FRect tile_frect;
tile_frect.w=48;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=SCALEPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=0,
        .data1=-1,//this is for linked Plat which might always be its index +1 idk
        .data2=0,
        .data3=0,
        .x=-16,
        .y=0,
        .selectFrect=tile_frect,
        .w=48,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=48,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy SmallScalePlatformInit(){
        SDL_FRect tile_frect;
tile_frect.w=32;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=SCALEPLATFORM,//AI can be exactly the same all that change is size and offset pretty sick
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=0,
        .data1=-1,//this is for linked Plat which might always be its index +1 idk
        .data2=0,
        .data3=0,
        .x=-8,
        .y=0,
        .selectFrect=tile_frect,
        .w=32,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=32,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy DropPlatformInit(){
        SDL_FRect tile_frect;
tile_frect.w=48;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=DROPPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=48,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=48,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
Enemy SmallDropPlatformInit(){
        SDL_FRect tile_frect;
tile_frect.w=32;//this cant use the enemy texture it needs like powerup one but no offset unlike powerups
tile_frect.h=8;
tile_frect.x=116;
tile_frect.y=64;
    Enemy enemy ={
        .id=DROPPLATFORM,
        .layer = FOREGROUND,
        .xSpeed=0,
        .ySpeed=0,
        .data1=0,
        .data2=0,
        .data3=0,
        .x=0,
        .y=0,
        .selectFrect=tile_frect,
        .w=32,
        .h=8,
        .direction=Enemy_Left,

        .hitBox.h=8,
        .hitBox.w=32,
        .hitBox.x=0,
        .hitBox.y=0,
    };
    return enemy;
}
void initEnemyArray(){
enemyArray[GOOMBA]=GoombaInit();
enemyArray[GREENKOOPA]=GreenKoopaInit();
enemyArray[GREENPARATROOPAJUMP]=GreenParatroopaJumpInit();
enemyArray[REDKOOPA]=RedKoopaInit();
enemyArray[BUZZYBEATLE]=BuzzyBeatleInit();
enemyArray[PIRANHAPLANT]=PirranahPlantInit();
enemyArray[LAKITU]=LakituInit();
enemyArray[SPINY]=SpinyInit();
//plat
enemyArray[YPLATFORMD]=YPlatformDInit();
enemyArray[YPLATFORMU]=YPlatformUInit();
enemyArray[SMALLYPLATFORMD]=SmallYPlatformDInit();
enemyArray[SMALLYPLATFORMU]=SmallYPlatformUInit();

enemyArray[SMALLRAILPLATFORMD]=SmallRailYPlatDInit();//2plats per
enemyArray[SMALLRAILPLATFORMU]=SmallRailYPlatUInit();//2plats per

enemyArray[SCALEPLATFORM]=ScalePlatformInit();
enemyArray[SMALLSCALEPLATFORM]=SmallScalePlatformInit();

enemyArray[DROPPLATFORM]=DropPlatformInit();
enemyArray[SMALLDROPPLATFORM]=SmallDropPlatformInit();
//platend

}
