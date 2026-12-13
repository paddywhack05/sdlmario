#ifndef RENDERING_H_
#define RENDERING_H_
#include<SDL3/SDL.h>
#include"game.h"
extern SDL_Texture *blockTexture;
bool drawColor(SDL_Renderer *renderer,SDL_Color color);
SDL_FRect FRectToFlooredFRect(SDL_FRect Frect);
void initRenderer(SDL_Renderer *renderer);
void renderGame(SDL_Renderer *renderer,Player mario,SDL_Texture *windowTexture);
void renderTileMap(SDL_Renderer *renderer);
void renderLevelEditor(SDL_Renderer *renderer);
void endRenderer(SDL_Renderer *renderer);
SDL_FRect getBlockFrect(SDL_FRect tile_frect,int tile_Pallete);
#endif