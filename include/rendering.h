#include<SDL3/SDL.h>
#include"game.h"

#ifndef RENDERING_H_
#define RENDERING_H_
void initRenderer(SDL_Renderer *renderer);
void renderGame(SDL_Renderer *renderer,Player mario);
void endRenderer(SDL_Renderer *renderer);
#endif