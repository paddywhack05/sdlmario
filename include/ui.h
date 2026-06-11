#ifndef UI_H_
#define UI_H_
#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include"../include/game.h"
void InitUI(SDL_Renderer *renderer);
void renderUI(SDL_Renderer *renderer,Player *mario);

#endif