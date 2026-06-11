#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include"../include/game.h"
#include "../include/ui.h"

SDL_Surface *miscSurface;
SDL_Texture *miscTexture;
void InitUI(SDL_Renderer *renderer){
    
    miscSurface = IMG_Load("../imgs/misc-9.png");
    if(miscSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *miscSurfaceFormat = SDL_GetPixelFormatDetails(miscSurface->format);
    SDL_SetSurfaceColorKey(miscSurface,true,SDL_MapRGB(miscSurfaceFormat,NULL,58,58,100));
    miscTexture = SDL_CreateTextureFromSurface(renderer, miscSurface);
}
void renderUI(SDL_Renderer *renderer,Player *mario){

}