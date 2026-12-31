#ifndef UI_H_
#define UI_H_
#include<SDL3/SDL.h>
#include"../include/game.h"
void renderUI(SDL_Renderer *renderer,Player *mario);
void renderSelectUi(SDL_Renderer *renderer);
void renderWipText(SDL_Renderer *renderer);
void stringToSelectFrectIndexes(int *selectIndexArray,char *string,int size);
void renderText(SDL_Renderer *renderer,int *IndexArray,int size,SDL_FRect *DestFrect);
void initTextFrects();
void freeTextFrects();
#endif