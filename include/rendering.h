#ifndef RENDERING_H_
#define RENDERING_H_
#include<SDL3/SDL.h>
#include"game.h"
extern SDL_Texture *blockTexture;
void initRenderer(SDL_Renderer *renderer);
void renderGame(SDL_Renderer *renderer,Player mario);
void endRenderer(SDL_Renderer *renderer);
#endif