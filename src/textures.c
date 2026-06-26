#include<SDL3/SDL.h>
#include<SDL3_image/SDL_image.h>
#include"../include/textures.h"

SDL_Surface *miscSurface;
SDL_Texture *miscTexture;
SDL_Surface *spriteSurface;
SDL_Texture *spriteTexture;
SDL_Surface *marioSurface;
SDL_Texture *marioTexture;
SDL_Surface *blockSurface;
SDL_Texture *blockTexture;
SDL_Surface *enemySurface;
SDL_Texture *enemyTexture;
void initTextures(SDL_Renderer *renderer){
    //UI stuff

    miscSurface = IMG_Load("../imgs/misc-9.png");
    if(miscSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *miscSurfaceFormat = SDL_GetPixelFormatDetails(miscSurface->format);
    SDL_SetSurfaceColorKey(miscSurface,true,SDL_MapRGB(miscSurfaceFormat,NULL,58,58,100));
    miscTexture = SDL_CreateTextureFromSurface(renderer, miscSurface);
    SDL_SetTextureScaleMode(miscTexture,SDL_SCALEMODE_PIXELART);
    SDL_DestroySurface(miscSurface);

    //Sprite stuff

     spriteSurface = IMG_Load("../imgs/items-objects-2.png");
    if(spriteSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *spriteSurfaceFormat = SDL_GetPixelFormatDetails(spriteSurface->format);
    
    //SDL_SetSurfaceColorKey(spriteSurface,true,SDL_MapRGB(spriteSurfaceFormat,NULL,0,41,140));
    spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
    SDL_SetTextureScaleMode(spriteTexture,SDL_SCALEMODE_PIXELART);
        if(spriteTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(spriteSurface);


     enemySurface = IMG_Load("../imgs/enemies-4.png");
    if(enemySurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *enemySurfaceFormat = SDL_GetPixelFormatDetails(enemySurface->format);
    
    //SDL_SetSurfaceColorKey(enemySurface,true,SDL_MapRGB(enemySurfaceFormat,NULL,0,41,140));
    enemyTexture = SDL_CreateTextureFromSurface(renderer, enemySurface);
    SDL_SetTextureScaleMode(enemyTexture,SDL_SCALEMODE_PIXELART);
        if(enemyTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(enemySurface);
    
    //Rendering stuff mario and tilemap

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

}