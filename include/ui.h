#ifndef UI_H_
#define UI_H_
#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include"../include/game.h"
void renderUI(SDL_Renderer *renderer,Player *mario);
void renderSelectUi(SDL_Renderer *renderer);
void renderWipText(SDL_Renderer *renderer);
#endif