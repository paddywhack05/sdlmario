#ifndef LEVEL_H_
#define LEVEL_H_
#include "game.h"
#define rows 14
#define cols 211
typedef struct
{
    int tile_type;
    int layer;
    //SDL_FRect tile_frect;
}meta_tile;

meta_tile** loadmap();


#endif