#ifndef LEVEL_H_
#define LEVEL_H_
#define rows 15
#define cols 211
enum tileTypes{
    GROUNDBLOCK,
    BRICKBLOCK,
    COIN,
    QUESTIONBLOCK,
    COINQUESTIONBLOCK,
    EMPTYQUESTIONBLOCK,
    GOOMBA,
    GREENKOOPA,
    BUZZYBEATLE,
    POWERQUESTIONBLOCK,
};
typedef struct
{
    int tile_type;
    int layer;
    bool isFloor;
    bool interactable;
    SDL_FRect tile_frect;
}meta_tile;

void loadmap();
extern meta_tile** tileMap;


#endif