#ifndef LEVEL_H_
#define LEVEL_H_
#define rows 15
#define cols 211
enum tileTypes{
    GROUNDBLOCK,
    BRICKBLOCK,
    COIN,
    QUESTIONBLOCK,
    EMPTYQUESTIONBLOCK,
};
typedef struct
{
    int tile_type;
    int layer;
    bool isFloor;
    SDL_FRect tile_frect;
}meta_tile;

void loadmap();
extern meta_tile** tileMap;


#endif