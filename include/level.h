#ifndef LEVEL_H_
#define LEVEL_H_
//#define rows 15
//#define cols 211
enum tileTypes{
//pallete tiles 1
    NONE,
    GROUNDBLOCK,
    BRICKBLOCK,
    FULLBRICKBLOCK,
    MULTICOINBLOCK,
    MULTICOINFULLBLOCK,
    POWERUPBLOCK,
    POWERUPFULLBLOCK,
    ONEUPBLOCK,
    ONEUPFULLBLOCK,
    STARBLOCK,
    STARFULLBLOCK,

    COIN,

    QUESTIONBLOCK,
    COINQUESTIONBLOCK,
    POWERQUESTIONBLOCK,
    STARQUESTIONBLOCK,
    EMPTYQUESTIONBLOCK,

    INVBLOCK,
    INVCOINBLOCK,
    INVPOWERBLOCK,
    INVSTARBLOCK,
    INVONEUPBLOCK,

    EMPTYBLOCK,

    SOLIDBLOCK,
    UNDERWATERBLOCK,
    CASTLEBRICK,

    BRIDGE,

    BULLETCANNON,
    BULLETMIDDLE,
    BULLETBASE,

    WATEREXITPIPETOP,
    WATEREXITPIPEBOTTOM,
//pipes and scenery 0
    PIPELEFTTOP,
    PIPERIGHTTOP,
    PIPELEFTBOTTOM,
    PIPERIGHTBOTTOM,

    SIDEPIPETOP,
    SIDEPIPEBOTTOM,
    SIDEPIPEMIDDLETOP,
    SIDEPIPEMIDDLEBOTTOM,
    SIDEPIPECONNECTORTOP,
    SIDEPIPECONNECTORBOTTOM,

    TREELEFT,
    TREEMIDDLE,
    TREERIGHT,

    MUSHLEFT,
    MUSHMIDDLE,
    MUSHRIGHT,

    CORAL,
//pallete water/clouds 2
    CLOUDBLOCK,
    BOWSERBRIDGE,
    //bg no collision
    //pallete tiles 1
    CASTLEEMPTYTOP,
    CASTLEFULLTOP,
    CASTLEDOORWAYTOP,
    CASTLEDOORWAYBOTTOM,
    CASTLEHALFBLOCKRB,
    CASTLEHALFBLOCKLB,
    CASTLEBLOCK,

    MUSHROOMSTEMTOP,
    MUSHROOMSTEM,

    BIGTREEBASE,

    SMALLTREEBASE,
    FENCE,

    PULLEYLEFT,
    PULLEYRIGHT,
    PULLEYMIDDLE,
    PULLEYROPE,
    //pallete water/cloud 2
    CLOUDTL,
    CLOUDTM,
    CLOUDTR,
    CLOUDBL,
    CLOUDBM,
    CLOUDBR,

    WATERTOP,
    WATERFULL,

    //pallete Pipes/Scenery
    BUSHLEFT,
    BUSHMIDDLE,
    BUSHRIGHT,

    TREELEAVESMALL,
    TREELEAVEBIGTOP,
    TREELEAVEBIGBOTTOM,

    BRIDGERAILING,
    BOWSERBRIDGECHAIN,
    
    HILLSLOPELEFT,
    HILLHOLELEFT,//THE ACTUAL HOLES ARE RIGHT SIDE
    HILLMIDDLE,
    HILLHOLERIGHT,//THE ACTUAL HOLES ARE LEFT SIDE
    HILLSLOPERIGHT,
    HILLPEAK,

    FLAGPOLETOP,
    FLAGPOLE,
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
void loadLevelFile(const char *path);
void mapToLevelData(const char *path);//im scared
void SDLCALL loadLevelFromDialogCallBack(void *userdata, const char * const *filelist, int filter);
extern meta_tile** tileMap;
extern Uint8 **enemyMap;


#endif