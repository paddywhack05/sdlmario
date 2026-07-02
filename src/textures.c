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

//work in prog
void ChangeColor(SDL_Surface *surface,SDL_PixelFormatDetails *surfaceFormat,SDL_Color *colorsToReplace,int numColors,SDL_Color chromaColor){
        if(SDL_MUSTLOCK(surface)){
    SDL_LockSurface(surface);
    }
    //SDL_ConvertSurface();
    //SDL_LockSurface();
    //this is very shit 
    size_t size = (surface->w*surface->h*surfaceFormat->bytes_per_pixel);
    //this should be done multithreaded cause damn ts is slow
    Uint8* pPixel = surface->pixels;
    for(size_t i = 0;i<size;i+=surfaceFormat->bytes_per_pixel){

        SDL_Log("r %d,g %d,b %d",pPixel[i],pPixel[i+1],pPixel[i+2]);
        for(int j=0;j<numColors;j++)
        if(pPixel[i]==colorsToReplace[j].r&&pPixel[i+1]==colorsToReplace[j].g&&pPixel[i+2]==colorsToReplace[j].b){
                pPixel[i]=0;
                pPixel[i+1]=41,
                pPixel[i+2]=140;
        }
    }
    surface->pixels;
    SDL_Log("%d",surfaceFormat->bytes_per_pixel);
    SDL_UnlockSurface(surface);
}
void initTextures(SDL_Renderer *renderer){
    //UI stuff

    miscSurface = IMG_Load("../imgs/misc-9.png");
    if(miscSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *miscSurfaceFormat = SDL_GetPixelFormatDetails(miscSurface->format);
    if(SDL_MUSTLOCK(miscSurface)){
    SDL_LockSurface(miscSurface);
    }
    //SDL_Save
    //SDL_LockSurface();
    //this is very shit and probably broken something todo with pitch if the there is padding probably remember this if textures lower down are badly keyed
    size_t size = (miscSurface->w*miscSurface->h*miscSurfaceFormat->bytes_per_pixel)/10;//divided by 10 cause i dont use most of the texture and i dont want to write the hard code
    //this should be done multithreaded cause damn ts is slow
    Uint8* pPixel = miscSurface->pixels;
    for(size_t i = 0;i<size;i+=miscSurfaceFormat->bytes_per_pixel){

        SDL_Log("r %d,g %d,b %d",pPixel[i],pPixel[i+1],pPixel[i+2]);
        //pPixel[i]==146&&pPixel[i+1]==144&&pPixel[i+2]==255
        //Pixel[i]==148&&pPixel[i+1]==148&&pPixel[i+2]==255
        if(pPixel[i]!=255&&pPixel[i+1]!=255&&pPixel[i+2]==255){
                pPixel[i]=0;
                pPixel[i+1]=41,
                pPixel[i+2]=140;
        }
    }
    miscSurface->pixels;
    SDL_Log("%d",miscSurfaceFormat->bytes_per_pixel);
    SDL_UnlockSurface(miscSurface);
    SDL_SetSurfaceColorKey(miscSurface,true,SDL_MapRGB(miscSurfaceFormat,NULL,0,41,140));
    miscTexture = SDL_CreateTextureFromSurface(renderer, miscSurface);
    SDL_SetTextureScaleMode(miscTexture,SDL_SCALEMODE_PIXELART);
    SDL_SavePNG(miscSurface,"../img_cache/misc_9.png");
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
    SDL_SetSurfaceColorKey(blockSurface,true,SDL_MapRGB(blockSurfaceFormat,NULL,0,41,140));
    blockTexture = SDL_CreateTextureFromSurface(renderer, blockSurface);
    SDL_SetTextureScaleMode(blockTexture,SDL_SCALEMODE_PIXELART);
    if(blockTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(blockSurface);

}