#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "../include/game.h"
#include"../include/constants.h"
#include "../include/animation.h"
#include"../include/level.h"
#include"../include/camera.h"
#include"../include/ui.h"
#include "../include/renderSprites.h"
#include "../include/textures.h"
#include "../include/enemy.h"
#include "../include/mario.h"
//const int width = 256;
//const int height = 240;

/*SDL_Surface *surface;
SDL_Texture *texture;
SDL_Surface *marioSurface;
SDL_Texture *marioTexture;
SDL_Surface *blockSurface;
SDL_Texture *blockTexture;*/
SDL_FRect FRectToFlooredFRect(SDL_FRect Frect){
    SDL_FRect returnFRect={
        .x=SDL_floor(Frect.x),
        .y=SDL_floor(Frect.y),
        .w=SDL_floor(Frect.w),
        .h=SDL_floor(Frect.h),
    };
    return returnFRect;
}
meta_tile**tile_map; //loadmap();
bool drawColor(SDL_Renderer *renderer,SDL_Color color){
    return SDL_SetRenderDrawColor(renderer,color.r,color.g,color.b,color.a);
}
void initRenderer(SDL_Renderer *renderer){
    //SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    //SDL_SetRenderVSync(renderer, 1); 
    //const char*path=SDL_GetBasePath();
    //path = SDL_GetBasePath();
    loadmap();
    tile_map = tileMap;
    SDL_Log("path is %s",SDL_GetBasePath());
    initTextures(renderer);
}
void endRenderer(SDL_Renderer *renderer){
    SDL_DestroyTexture(marioTexture);
    SDL_DestroyTexture(blockTexture);
}

SDL_FRect getMarioSprite(Player mario){
    int offsetX=0;
    SDL_FRect marioSprite;
    if(!mario.isBig){
        marioSprite=baseMarioSprite;
        switch (mario.animationState)
        {
        case IDLE:

        break;
        case JUMPING:
        offsetX=3;
        break;
        case RUN1:
        offsetX=-1;
        break;
        case RUN2:
            offsetX=2;
        break;
        case RUN3:
            offsetX=2;
        break;
        case SLOWING:
            offsetX=1;
        break;
        case DIENG:
        offsetX=7;
        break;
        }
        marioSprite.x = marioSprite.x+(marioSprite.w*mario.animationState)+offsetX;
        if(mario.animationState>3){
            marioSprite.y = marioSprite.y-1;        
        }
        return marioSprite;
    }else if(!mario.hasFire){
        marioSprite.x=6;
        marioSprite.y=61;
        marioSprite.w=16;
        marioSprite.h=32;
        switch (mario.animationState)
        {
        case IDLE:

        break;
        case JUMPING:
        offsetX=-2;
        break;
        case RUN1:
        offsetX=+2;
        break;
        case RUN2:
            offsetX=2;
        break;
        case RUN3:
            offsetX=2;
        break;
        case SLOWING:
            offsetX=-2;
        break;
        case DIENG:
        //offsetX=7;
        break;
        }
        marioSprite.x = marioSprite.x+(marioSprite.w*mario.animationState)+(6*mario.animationState)+offsetX;//offsetX
        //if(mario.animationState>3){
        //    marioSprite.y = marioSprite.y-1;        
        //}
        return marioSprite;
    }else{

    }
    /*if(mario.grounded==false){
        marioSprite->x = marioSprite->x+(baseMarioSprite.w*mario.animationState)+3;//+84;
        marioSprite->y = marioSprite->y-1;
    }*/
}
SDL_FRect blockSourceRect={
    .h=16,
    .w=16,
    .x=0,
    .y=16,
};
void renderMarioSprite(SDL_Renderer *renderer,Player mario){
    SDL_FRect mario_hitboxF;
    mario_hitboxF.w = mario.w; 
    mario_hitboxF.h = mario.h; 
    mario_hitboxF.x = mario.x;
    mario_hitboxF.y = mario.y;

    mario_hitboxF = FRectToFlooredFRect(mario_hitboxF);
    makeMarioHitbox(&mario);
    mario.marioEnemyHitbox = FRectToFlooredFRect(mario.marioEnemyHitbox);
        drawColor(renderer,marioColor);

    SDL_FRect marioSprite=getMarioSprite(mario);
    SDL_FPoint center={
        .x=0.0,
        .y=0.0,
    };
    SDL_RenderTextureRotated(renderer,marioTexture,&marioSprite,&mario_hitboxF,0.0,&center,(SDL_FlipMode)mario.mirrored);
    drawColor(renderer,greenColor);
    //SDL_RenderRect(renderer,&mario.marioEnemyHitbox);
        drawColor(renderer,marioColor);
    //SDL_RenderRect(renderer,&mario_hitboxF);
        drawColor(renderer,greenColor);
    SDL_FPoint headPoint={
        .x=mario_hitboxF.x+(mario_hitboxF.w/2),
        .y=mario_hitboxF.y +1,
    };
    SDL_FPoint leftShoulderPoint={
        .x=(mario_hitboxF.x+2),
        .y=(mario_hitboxF.y+(mario_hitboxF.h/2)-1),
    };
    SDL_FPoint rightShoulderPoint={
        .x=(mario_hitboxF.x+mario_hitboxF.w-3),
        .y=(mario_hitboxF.y+(mario_hitboxF.h/2)-1),
    };
    SDL_FPoint leftLegPoint={
        .x=(mario_hitboxF.x+3),
        .y=(mario_hitboxF.y+mario_hitboxF.h-1),
    };
    SDL_FPoint rightLegPoint={
        .x=(mario_hitboxF.x+mario_hitboxF.w-4),
        .y=(mario_hitboxF.y+mario_hitboxF.h-1),
    }; 
    SDL_RenderPoint(renderer,headPoint.x,headPoint.y);
    SDL_RenderPoint(renderer,leftShoulderPoint.x,leftShoulderPoint.y);
    SDL_RenderPoint(renderer,rightShoulderPoint.x,rightShoulderPoint.y);
    SDL_RenderPoint(renderer,leftLegPoint.x,leftLegPoint.y);
    SDL_RenderPoint(renderer,rightLegPoint.x,rightLegPoint.y);
}

void renderGame(SDL_Renderer *renderer,Player mario){

    SDL_FRect bg_frect={
        .w=width,
        .h=height,
        .x=0,
        .y=0,
    };
    //SDL_RenderPoint();
    drawColor(renderer,bgColor);
    SDL_RenderFillRect(renderer,&bg_frect);
    drawColor(renderer,tileColor);
    //updateMapOffSet();
    //render meta tiles
    
        //double tilediff=SDL_floor(SDL_fmod(cameraPos,16.0));
        int tilediff=(int)RcameraPos%16;
    for(int i = 0;i<15;i++){
        for(int j = 0;j<18;j++){
            //SDL_FRect tile_f;
            //!this is bad
            if(tileMap[i][j+mapOffSet].tile_type==GOOMBASPAWNER){
                addEnemy(i,j+mapOffSet);
                continue;
            }
            SDL_FRect selectFrect = tile_map[i][j+mapOffSet].tile_frect;
            if(tile_map[i][j+mapOffSet].tile_type==COIN||tile_map[i][j+mapOffSet].tile_type==QUESTIONBLOCK||tile_map[i][j+mapOffSet].tile_type==COINQUESTIONBLOCK){
                selectFrect.x+=getFlashOffset();
            }
            SDL_FRect tile_f={
                .w=16,
                .h=16,
                .x=(j*16)-tilediff,//SDL_fmod(cameraPos,16.0),
                .y=i*16,
            };
            //SDL_RectToFRect(&tile,&tile_f);
            //SDL_RenderRect(renderer,&tile_f);
            SDL_RenderTexture(renderer,blockTexture,&selectFrect,&tile_f);
            //SDL_RenderRect(renderer,&tile_f);
        }
    }


    RenderSprites(renderer);

    renderMarioSprite(renderer,mario);
    
    //no green border
    drawColor(renderer,tileColor);
    renderUI(renderer,&mario);
}