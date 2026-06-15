#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "../include/game.h"
#include"../include/constants.h"
#include "../include/animation.h"
#include"../include/level.h"
#include"../include/camera.h"
#include"../include/ui.h"
#include "../include/renderSprites.h"
//const int width = 256;
//const int height = 240;

SDL_Surface *surface;
SDL_Texture *texture;
SDL_Surface *marioSurface;
SDL_Texture *marioTexture;
SDL_Surface *blockSurface;
SDL_Texture *blockTexture;
meta_tile**tile_map; //loadmap();
bool drawColor(SDL_Renderer *renderer,SDL_Color color){
    return SDL_SetRenderDrawColor(renderer,color.r,color.g,color.b,color.a);
}
void initRenderer(SDL_Renderer *renderer){
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(renderer, 1); 
    //const char*path=SDL_GetBasePath();
    //path = SDL_GetBasePath();
    loadmap();
    tile_map = tileMap;
    SDL_Log("path is %s",SDL_GetBasePath());
    marioSurface = IMG_Load("../imgs/MarioSpriteSheet.gif");
    if(marioSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    blockSurface = IMG_Load("../imgs/oldblocks.png");
    if(marioSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *marioSurfaceFormat = SDL_GetPixelFormatDetails(marioSurface->format);
    SDL_SetSurfaceColorKey(marioSurface,true,SDL_MapRGB(marioSurfaceFormat,NULL,0,128,0));
    marioTexture = SDL_CreateTextureFromSurface(renderer, marioSurface);
    SDL_SetTextureScaleMode(marioTexture,SDL_SCALEMODE_PIXELART);
    if(marioTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(marioSurface);
    const SDL_PixelFormatDetails *blockSurfaceFormat = SDL_GetPixelFormatDetails(blockSurface->format);
    //SDL_SetSurfaceColorKey(blockSurface,true,SDL_MapRGB(blockSurfaceFormat,NULL,0,41,140));
    blockTexture = SDL_CreateTextureFromSurface(renderer, blockSurface);
    SDL_SetTextureScaleMode(blockTexture,SDL_SCALEMODE_PIXELART);
    if(blockTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(blockSurface);
    InitUI(renderer);
    InitSprites(renderer);
}
void endRenderer(SDL_Renderer *renderer){
    SDL_DestroyTexture(marioTexture);
    SDL_DestroyTexture(blockTexture);
}

void getMarioSprite(Player mario,SDL_FRect *marioSprite){
    int offset=0;
    switch (mario.animationState)
    {
    case IDLE:

    break;
    case JUMPING:
    offset=3;
    break;
    case RUN1:
    offset=-1;
    break;
    case RUN2:
        offset=2;
    break;
    case RUN3:
        offset=2;
    break;
    case SLOWING:
        offset=1;
    break;
    }
    marioSprite->x = marioSprite->x+(baseMarioSprite.w*mario.animationState)+offset;
    if(mario.animationState>3){
        marioSprite->y = baseMarioSprite.y-1;        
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
void renderGame(SDL_Renderer *renderer,Player mario){
    SDL_FRect mario_hitboxF;
    mario_hitboxF.w = mario.w; 
    mario_hitboxF.h = mario.h; 
    mario_hitboxF.x = mario.x;
    mario_hitboxF.y = mario.y; 
    //for enemy collision
    mario.marioEnemyHitbox.w = mario.w-6;
    mario.marioEnemyHitbox.h = mario.h-3;
    mario.marioEnemyHitbox.x = mario.x+3;
    mario.marioEnemyHitbox.y = mario.y+2;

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
        double tilediff=(SDL_fmod(cameraPos,16.0));
    for(int i = 0;i<15;i++){
        for(int j = 0;j<18;j++){
            //SDL_FRect tile_f;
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
            SDL_RenderRect(renderer,&tile_f);
            SDL_RenderTexture(renderer,blockTexture,&selectFrect,&tile_f);
            //SDL_RenderRect(renderer,&tile_f);
        }
    }


    RenderSprites(renderer);
    /*if(gameState.bouncingBlock.tile_pointer!=NULL){
            SDL_Log("rendering a block");
        SDL_FRect dstFrect;
        dstFrect.h=16;
        dstFrect.w=16;
        dstFrect.x=(float)gameState.bouncingBlock.x-cameraPos;
        dstFrect.y=(float)(gameState.bouncingBlock.y+gameState.bouncingBlock.yOffset);
        SDL_RenderTexture(renderer,blockTexture,&gameState.bouncingBlock.selectFRectBox,&dstFrect);
    }*/
    //SDL_SetRenderDrawColor(renderer,bgColor.r,bgColor.g,bgColor.b,bgColor.a);
    drawColor(renderer,marioColor);
    //SDL_RenderRect(renderer,&mario_hitboxF);
    SDL_FRect marioSprite=baseMarioSprite;
    getMarioSprite(mario,&marioSprite);
    //if(mario.grounded==false){
    //    marioSprite.x = baseMarioSprite.x+(baseMarioSprite.w*5)+3;//+84;
   //     marioSprite.y = baseMarioSprite.y-1;
   // }
    SDL_FPoint center={
        .x=0.0,
        .y=0.0,
    };
    SDL_RenderTextureRotated(renderer,marioTexture,&marioSprite,&mario_hitboxF,0.0,&center,(SDL_FlipMode)mario.mirrored);
    drawColor(renderer,greenColor);
    SDL_RenderRect(renderer,&mario.marioEnemyHitbox);
        drawColor(renderer,marioColor);
    SDL_RenderRect(renderer,&mario_hitboxF);
        drawColor(renderer,greenColor);
    SDL_FPoint headPoint={
        .x=(mario.x+(mario.w/2)),
        .y=(mario.y +1),
    };
    SDL_FPoint leftShoulderPoint={
        .x=(mario.x+2),
        .y=(mario.y+(mario.h/2)-1),
    };
    SDL_FPoint rightShoulderPoint={
        .x=(mario.x+mario.w-3),
        .y=(mario.y+(mario.h/2)-1),
    };
    SDL_FPoint leftLegPoint={
        .x=(mario.x+3),
        .y=(mario.y+mario.h-1),
    };
    SDL_FPoint rightLegPoint={
        .x=(mario.x+mario.w-4),
        .y=(mario.y+mario.h-1),
    }; 
    SDL_RenderPoint(renderer,headPoint.x,headPoint.y);
    SDL_RenderPoint(renderer,leftShoulderPoint.x,leftShoulderPoint.y);
    SDL_RenderPoint(renderer,rightShoulderPoint.x,rightShoulderPoint.y);
    SDL_RenderPoint(renderer,leftLegPoint.x,leftLegPoint.y);
    SDL_RenderPoint(renderer,rightLegPoint.x,rightLegPoint.y);
    renderUI(renderer,&mario);
}