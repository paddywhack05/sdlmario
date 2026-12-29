#include<SDL3/SDL.h>
#include<SDL3_image/SDL_image.h>
#include <SDL3/SDL_thread.h>
#include"../include/textures.h"
#include "../include/constants.h"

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
void ChangeColor(SDL_Surface *surface,const SDL_PixelFormatDetails *surfaceFormat,SDL_Color *colorsToReplace,int numColors,SDL_Color chromaColor){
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

        //SDL_Log("r %d,g %d,b %d",pPixel[i],pPixel[i+1],pPixel[i+2]);
        for(int j=0;j<numColors;j++)
        if(pPixel[i]==colorsToReplace[j].r&&pPixel[i+1]==colorsToReplace[j].g&&pPixel[i+2]==colorsToReplace[j].b){
                pPixel[i]=chromaColor.r;
                pPixel[i+1]=chromaColor.g,
                pPixel[i+2]=chromaColor.b;
        }
    }
    surface->pixels;
    //SDL_Log("%d",surfaceFormat->bytes_per_pixel);
    SDL_UnlockSurface(surface);
}

static int SDLCALL initMisc(void *ptr){
    //snprintf SDL_GetBasePath()
    char *pSurfacePath = SDL_malloc(PATHLEN);
    SDL_snprintf(pSurfacePath,PATHLEN,"%simgs/misc-9.png",SDL_GetBasePath());
    miscSurface = IMG_Load(pSurfacePath);//"../imgs/misc-9.png" relative path
    if(miscSurface == NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *miscSurfaceFormat = SDL_GetPixelFormatDetails(miscSurface->format);
    if(SDL_MUSTLOCK(miscSurface)){
    SDL_LockSurface(miscSurface);
    }
    //SDL_Save
    //SDL_LockSurface();
    //this is very shit and probably broken something todo with pitch if the there is padding probably remember this if textures lower down are badly keyed
    size_t size = (miscSurface->w*miscSurface->h*miscSurfaceFormat->bytes_per_pixel);//multi thread kinda fixed //divided by 10 cause i dont use most of the texture and i dont want to write the hard code
    //this should be done multithreaded cause damn ts is slow
    Uint8* pPixel = miscSurface->pixels;
    for(size_t i = 0;i<size;i+=miscSurfaceFormat->bytes_per_pixel){

        //SDL_Log("r %d,g %d,b %d",pPixel[i],pPixel[i+1],pPixel[i+2]);
        //pPixel[i]==146&&pPixel[i+1]==144&&pPixel[i+2]==255
        //Pixel[i]==148&&pPixel[i+1]==148&&pPixel[i+2]==255
        if(pPixel[i]!=255&&pPixel[i+1]!=255&&pPixel[i+2]==255){
                pPixel[i]=0;
                pPixel[i+1]=41,
                pPixel[i+2]=140;
        }
    }

    SDL_Log("%d",miscSurfaceFormat->bytes_per_pixel);
    SDL_UnlockSurface(miscSurface);
    SDL_SetSurfaceColorKey(miscSurface,true,SDL_MapRGB(miscSurfaceFormat,NULL,0,41,140));

    SDL_snprintf(pSurfacePath,PATHLEN,"%simg_cache/misc-9.png",SDL_GetBasePath());

    SDL_SavePNG(miscSurface,pSurfacePath);//../img_cache/misc_9.png relative path

    SDL_free(pSurfacePath);

}
static int SDLCALL initSprite(void *ptr){
    char *pSurfacePath = SDL_malloc(PATHLEN);
    SDL_snprintf(pSurfacePath,PATHLEN,"%simgs/items-objects-2.png",SDL_GetBasePath());
     spriteSurface = IMG_Load(pSurfacePath);//../imgs/items-objects-2.png" relative path
    if(spriteSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *spriteSurfaceFormat = SDL_GetPixelFormatDetails(spriteSurface->format);
    SDL_Color SpriteReplaceColors={
        .r=146,
        .g=144,
        .b=255,
    };
    SDL_Color SpriteChromaColor={
        .r=0,
        .g=41,
        .b=140,
    };
    ChangeColor(spriteSurface,spriteSurfaceFormat,&SpriteReplaceColors,1,SpriteChromaColor);
    SDL_SetSurfaceColorKey(spriteSurface,true,SDL_MapRGB(spriteSurfaceFormat,NULL,0,41,140));
    SDL_snprintf(pSurfacePath,PATHLEN,"%simg_cache/items-objects-2.png",SDL_GetBasePath());
    SDL_SavePNG(spriteSurface,pSurfacePath);//../img_cache/items-objects-2.png relative path
    SDL_free(pSurfacePath);
}
static int SDLCALL initEnemy(void *ptr){
    char *pSurfacePath = SDL_malloc(PATHLEN);
    SDL_snprintf(pSurfacePath,PATHLEN,"%simgs/enemies-4.png",SDL_GetBasePath());
     enemySurface = IMG_Load(pSurfacePath);//../imgs/enemies-4.png relative path
    if(enemySurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *enemySurfaceFormat = SDL_GetPixelFormatDetails(enemySurface->format);
    SDL_free(pSurfacePath);
    //SDL_SetSurfaceColorKey(enemySurface,true,SDL_MapRGB(enemySurfaceFormat,NULL,0,41,140));
}
static int SDLCALL initMario(void *ptr){
    //marioSurface = IMG_Load("../imgs/MarioSpriteSheet.gif");
    char *pSurfacePath = SDL_malloc(PATHLEN);
    SDL_snprintf(pSurfacePath,PATHLEN,"%simgs/mario-luigi_improved.png",SDL_GetBasePath());
    marioSurface = IMG_Load(pSurfacePath);//../imgs/mario-luigi_improved.png relative path
    if(marioSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_free(pSurfacePath);
    //const SDL_PixelFormatDetails *marioSurfaceFormat = SDL_GetPixelFormatDetails(marioSurface->format);
    //SDL_SetSurfaceColorKey(marioSurface,true,SDL_MapRGB(marioSurfaceFormat,NULL,0,128,0));
}
static int SDLCALL initBlocks(void *ptr){
    char *pSurfacePath = SDL_malloc(PATHLEN);
    SDL_snprintf(pSurfacePath,PATHLEN,"%simgs/oldblocks.png",SDL_GetBasePath());// ../imgs/oldblocks.png relative path
    blockSurface = IMG_Load(pSurfacePath);
    if(blockSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *blockSurfaceFormat = SDL_GetPixelFormatDetails(blockSurface->format);
    SDL_Color SpriteReplaceColors={
        .r=148,
        .g=148,
        .b=255,
    };
    SDL_Color SpriteChromaColor={
        .r=0,
        .g=41,
        .b=140,
    };
    ChangeColor(blockSurface,blockSurfaceFormat,&SpriteReplaceColors,1,SpriteChromaColor);
    SDL_SetSurfaceColorKey(blockSurface,true,SDL_MapRGB(blockSurfaceFormat,NULL,0,41,140));
    SDL_free(pSurfacePath);
}

void makeTextures(SDL_Renderer *renderer){
    //mario texture
    marioTexture = SDL_CreateTextureFromSurface(renderer, marioSurface);
    SDL_SetTextureScaleMode(marioTexture,SDL_SCALEMODE_PIXELART);
    if(marioTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(marioSurface);
   //block texture
    blockTexture = SDL_CreateTextureFromSurface(renderer, blockSurface);
    SDL_SetTextureScaleMode(blockTexture,SDL_SCALEMODE_PIXELART);
    if(blockTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(blockSurface);

    //enemy stuff
    enemyTexture = SDL_CreateTextureFromSurface(renderer, enemySurface);
    SDL_SetTextureScaleMode(enemyTexture,SDL_SCALEMODE_PIXELART);
        if(enemyTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(enemySurface);

    //sprite stuff
    spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
    SDL_SetTextureScaleMode(spriteTexture,SDL_SCALEMODE_PIXELART);
        if(spriteTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    SDL_DestroySurface(spriteSurface);

    //misc stuff
    miscTexture = SDL_CreateTextureFromSurface(renderer, miscSurface);
    SDL_SetTextureScaleMode(miscTexture,SDL_SCALEMODE_PIXELART);
    SDL_DestroySurface(miscSurface);
    if(miscTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
}

void initTextures(SDL_Renderer *renderer){
    
    SDL_Thread *miscThread=SDL_CreateThread(initMisc,"miscThread",NULL);
    SDL_Log("misc thread loaded");
    //UI stuff
    //initMisc(renderer);
    //Sprite stuff
    SDL_Thread *spriteThread=SDL_CreateThread(initSprite,"spriteThread",NULL);
    SDL_Log("sprite thread loaded");
    //initSprite(renderer);
 
    //enemy stuff
    SDL_Thread *enemyThread=SDL_CreateThread(initEnemy,"enemyThread",NULL);
    SDL_Log("enemy thread loaded");
    //initEnemy(renderer);
 
    //Rendering stuff mario and tilemap
    SDL_Thread *marioThread=SDL_CreateThread(initMario,"marioThread",NULL);
    SDL_Log("mario thread loaded");
   // initMario(renderer);
    SDL_Thread *blockThread=SDL_CreateThread(initBlocks,"blockThread",NULL);
    SDL_Log("block thread loaded");
    //initBlocks(renderer);
    SDL_WaitThread(miscThread,NULL);
    SDL_WaitThread(spriteThread,NULL);
    SDL_WaitThread(enemyThread,NULL);
    SDL_WaitThread(marioThread,NULL);
    SDL_WaitThread(blockThread,NULL);
    makeTextures(renderer);
}