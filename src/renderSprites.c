#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include"../include/game.h"
#include"../include/animation.h"
#include"../include/level.h"
#include"../include/camera.h"
#include"../include/rendering.h"
#include "../include/renderSprites.h"
SDL_Surface *spriteSurface;
SDL_Texture *spriteTexture;
void InitSprites(SDL_Renderer *renderer){
 spriteSurface = IMG_Load("../imgs/items-objects-2.png");
    if(spriteSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }    //SDL_Log("ssssss");
    const SDL_PixelFormatDetails *spriteSurfaceFormat = SDL_GetPixelFormatDetails(spriteSurface->format);
    SDL_SetSurfaceColorKey(spriteSurface,true,SDL_MapRGB(spriteSurfaceFormat,NULL,0,41,140));
    spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
    SDL_SetTextureScaleMode(spriteTexture,SDL_SCALEMODE_PIXELART);
    SDL_DestroySurface(spriteSurface);
        SDL_Log("ssssss");
}
void RenderSprites(SDL_Renderer *renderer){
        if(gameState.bouncingBlock.tile_pointer!=NULL){
            SDL_Log("rendering a block");
        SDL_FRect dstFrect;
        dstFrect.h=16;
        dstFrect.w=16;
        dstFrect.x=(float)gameState.bouncingBlock.x-cameraPos;
        dstFrect.y=(float)(gameState.bouncingBlock.y+gameState.bouncingBlock.yOffset);
        SDL_RenderTexture(renderer,blockTexture,&gameState.bouncingBlock.selectFRectBox,&dstFrect);
    }
}