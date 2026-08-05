#ifndef LEVEL_H_
#define LEVEL_H_
#define rows 15
#define cols 211
enum tileTypes{
    GROUNDBLOCK,
    BRICKBLOCK,
    FULLBRICKBLOCK,
    CASTLEEMPTYTOP,
    CASTLEFULLTOP,
    CASTLEDOORWAYTOP,
    COIN,
    QUESTIONBLOCK,
    COINQUESTIONBLOCK,
    POWERQUESTIONBLOCK,
    EMPTYQUESTIONBLOCK,
    PIPELEFTTOP,
    PIPERIGHTTOP,
    PIPELEFTBOTTOM,
    PIPERIGHTBOTTOM,


    GOOMBA,
    GREENKOOPA,
    BUZZYBEATLE,
};
enum tilePalletes{
    TILE_PIPES,
    TILE_GROUND,
    TILE_WATER,
    TILE_COINS,
};
typedef struct
{
    int tile_type;
    int layer;
    int tile_Pallete;
    bool isFloor;
    bool interactable;
    SDL_FRect tile_frect;
}meta_tile;

void loadmap();
extern meta_tile** tileMap;


#endif