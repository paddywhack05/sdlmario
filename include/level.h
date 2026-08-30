#ifndef LEVEL_H_
#define LEVEL_H_
//#define rows 15
//#define cols 211
enum tileTypes{
    NONE,
    GROUNDBLOCK,
    BRICKBLOCK,
    FULLBRICKBLOCK,
    MULTICOINBLOCK,
    MULTICOINFULLBLOCK,
    POWERUPBLOCK,
    POWERUPFULLBLOCK,
    STARBLOCK,
    STARFULLBLOCK,

    COIN,
    QUESTIONBLOCK,
    COINQUESTIONBLOCK,
    POWERQUESTIONBLOCK,
    STARQUESTIONBLOCK,
    EMPTYQUESTIONBLOCK,
    EMPTYBLOCK,
    SOLIDBLOCK,
    UNDERWATERBLOCK,
    BULLETCANNON,
    BULLETMIDDLE,
    BULLETBASE,
    PIPELEFTTOP,
    PIPERIGHTTOP,
    PIPELEFTBOTTOM,
    PIPERIGHTBOTTOM,
    BRIDGE,
    //bg no collision
    CASTLEEMPTYTOP,
    CASTLEFULLTOP,
    CASTLEDOORWAYTOP,
    CASTLEDOORWAYBOTTOM,
    CASTLEHALFBLOCKRB,
    CASTLEHALFBLOCKLB,
    CASTLEBRICK,
    TREEBASE,
    PULLEYLEFT,
    PULLEYRIGHT,
    PULLEYMIDDLE,
    PULLEYROPE,

    GOOMBA,
    GREENKOOPA,
    REDKOOPA,
    PIRANHAPLANT,
    HAMMERBRO,
    BUZZYBEATLE,

    LEVELTILE_MAX,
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
void loadLevel(int level,int world);
extern meta_tile** tileMap;


#endif