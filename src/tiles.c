#include"../include/game.h"
#include"../include/level.h"
#include"../include/tiles.h"
#include <SDL3/SDL.h>
meta_tile LevelTiles[LEVELTILESIZE];
meta_tile *pLevelTiles=&LevelTiles[0];//10

//LevelTiles[GROUNDBLOCK].layer=1;
void initLevelTiles(){
//GROUNDBLOCK
LevelTiles[GROUNDBLOCK];
LevelTiles[GROUNDBLOCK].layer=1;
LevelTiles[GROUNDBLOCK].tile_type=GROUNDBLOCK;
LevelTiles[GROUNDBLOCK].isFloor=true;
LevelTiles[GROUNDBLOCK].interactable=false;
LevelTiles[GROUNDBLOCK].tile_Pallete=TILE_GROUND;

LevelTiles[GROUNDBLOCK].tile_frect.w=16;
LevelTiles[GROUNDBLOCK].tile_frect.h=16;
LevelTiles[GROUNDBLOCK].tile_frect.x=0;
LevelTiles[GROUNDBLOCK].tile_frect.y=16;

//BRICKBLOCK
LevelTiles[BRICKBLOCK].layer=1;
LevelTiles[BRICKBLOCK].tile_type=BRICKBLOCK;
LevelTiles[BRICKBLOCK].isFloor=true;
LevelTiles[BRICKBLOCK].interactable=true;
LevelTiles[BRICKBLOCK].tile_Pallete=TILE_GROUND;

LevelTiles[BRICKBLOCK].tile_frect.w=16;
LevelTiles[BRICKBLOCK].tile_frect.h=16;
LevelTiles[BRICKBLOCK].tile_frect.x=17;
LevelTiles[BRICKBLOCK].tile_frect.y=16;

//FULLBRICKBLOCK
LevelTiles[FULLBRICKBLOCK]=LevelTiles[BRICKBLOCK];
LevelTiles[FULLBRICKBLOCK].tile_type=FULLBRICKBLOCK;
LevelTiles[FULLBRICKBLOCK].tile_frect.x=34;

//COIN
LevelTiles[COIN].layer=1;
LevelTiles[COIN].tile_type=COIN;
LevelTiles[COIN].isFloor=false;
LevelTiles[COIN].interactable=false;
LevelTiles[COIN].tile_Pallete=TILE_COINS;

LevelTiles[COIN].tile_frect.w=16;
LevelTiles[COIN].tile_frect.h=16;
LevelTiles[COIN].tile_frect.x=298;
LevelTiles[COIN].tile_frect.y=95;

//QUESTIONBLOCK
LevelTiles[QUESTIONBLOCK];
LevelTiles[QUESTIONBLOCK].layer=1;
LevelTiles[QUESTIONBLOCK].tile_type=QUESTIONBLOCK;
LevelTiles[QUESTIONBLOCK].isFloor=true;
LevelTiles[QUESTIONBLOCK].interactable=true;
LevelTiles[QUESTIONBLOCK].tile_Pallete=TILE_COINS;

LevelTiles[QUESTIONBLOCK].tile_frect.w=16;
LevelTiles[QUESTIONBLOCK].tile_frect.h=16;
LevelTiles[QUESTIONBLOCK].tile_frect.x=298;
LevelTiles[QUESTIONBLOCK].tile_frect.y=78;

//COINQUESTIONBLOCK
LevelTiles[COINQUESTIONBLOCK] = LevelTiles[QUESTIONBLOCK];
LevelTiles[COINQUESTIONBLOCK].tile_type=COINQUESTIONBLOCK;

//POWERQUESTIONBLOCK
LevelTiles[POWERQUESTIONBLOCK] = LevelTiles[QUESTIONBLOCK];
LevelTiles[POWERQUESTIONBLOCK].tile_type=POWERQUESTIONBLOCK;

//EMPTYQUESTIONBLOCK
LevelTiles[EMPTYQUESTIONBLOCK] = LevelTiles[QUESTIONBLOCK];
LevelTiles[EMPTYQUESTIONBLOCK].tile_type=EMPTYQUESTIONBLOCK;
LevelTiles[EMPTYQUESTIONBLOCK].interactable=false;

LevelTiles[EMPTYQUESTIONBLOCK].tile_frect.x=349;
LevelTiles[EMPTYQUESTIONBLOCK].tile_frect.y=78;

//PIPELEFTTOP
//x:119 y:196
LevelTiles[PIPELEFTTOP].layer=1;
LevelTiles[PIPELEFTTOP].tile_type=PIPELEFTTOP;
LevelTiles[PIPELEFTTOP].isFloor=true;
LevelTiles[PIPELEFTTOP].interactable=false;
LevelTiles[PIPELEFTTOP].tile_Pallete=TILE_PIPES;

LevelTiles[PIPELEFTTOP].tile_frect.w=16;
LevelTiles[PIPELEFTTOP].tile_frect.h=16;
LevelTiles[PIPELEFTTOP].tile_frect.x=119;
LevelTiles[PIPELEFTTOP].tile_frect.y=196;

//PIPERIGHTTOP
LevelTiles[PIPERIGHTTOP] = LevelTiles[PIPELEFTTOP];
LevelTiles[PIPERIGHTTOP].tile_type=PIPERIGHTTOP;
LevelTiles[PIPERIGHTTOP].tile_frect.x=136;

//PIPELEFTBOTTOM
LevelTiles[PIPELEFTBOTTOM]=LevelTiles[PIPELEFTTOP];
LevelTiles[PIPELEFTBOTTOM].tile_type=PIPELEFTBOTTOM;
LevelTiles[PIPELEFTBOTTOM].tile_frect.y=213;

//PIPERIGHTBOTTOM
LevelTiles[PIPERIGHTBOTTOM]=LevelTiles[PIPERIGHTTOP];
LevelTiles[PIPERIGHTBOTTOM].tile_type=PIPERIGHTBOTTOM;
LevelTiles[PIPERIGHTBOTTOM].tile_frect.y=213;


//!BACKGROUND TILES


//CASTLEEMPTYTOP
LevelTiles[CASTLEEMPTYTOP].layer=1;
LevelTiles[CASTLEEMPTYTOP].tile_type=CASTLEEMPTYTOP;
LevelTiles[CASTLEEMPTYTOP].isFloor=false;
LevelTiles[CASTLEEMPTYTOP].interactable=false;
LevelTiles[CASTLEEMPTYTOP].tile_Pallete=TILE_GROUND;

LevelTiles[CASTLEEMPTYTOP].tile_frect.w=16;
LevelTiles[CASTLEEMPTYTOP].tile_frect.h=16;
LevelTiles[CASTLEEMPTYTOP].tile_frect.x=68;
LevelTiles[CASTLEEMPTYTOP].tile_frect.y=16;

//CASTLEFULLTOP
LevelTiles[CASTLEFULLTOP].layer=1;
LevelTiles[CASTLEFULLTOP].tile_type=CASTLEFULLTOP;
LevelTiles[CASTLEFULLTOP].isFloor=false;
LevelTiles[CASTLEFULLTOP].interactable=false;
LevelTiles[CASTLEFULLTOP].tile_Pallete=TILE_GROUND;

LevelTiles[CASTLEFULLTOP].tile_frect.w=16;
LevelTiles[CASTLEFULLTOP].tile_frect.h=16;
LevelTiles[CASTLEFULLTOP].tile_frect.x=85;
LevelTiles[CASTLEFULLTOP].tile_frect.y=16;

//CASTLEDOORWAYTOP
LevelTiles[CASTLEDOORWAYTOP].layer=1;
LevelTiles[CASTLEDOORWAYTOP].tile_type=CASTLEDOORWAYTOP;
LevelTiles[CASTLEDOORWAYTOP].isFloor=false;
LevelTiles[CASTLEDOORWAYTOP].interactable=false;
LevelTiles[CASTLEDOORWAYTOP].tile_Pallete=TILE_GROUND;

LevelTiles[CASTLEDOORWAYTOP].tile_frect.w=16;
LevelTiles[CASTLEDOORWAYTOP].tile_frect.h=16;
LevelTiles[CASTLEDOORWAYTOP].tile_frect.x=102;
LevelTiles[CASTLEDOORWAYTOP].tile_frect.y=16;



//!should probly use another system for this

//GOOMBA
LevelTiles[GOOMBA].layer=1;
LevelTiles[GOOMBA].tile_type=GOOMBA;
LevelTiles[GOOMBA].isFloor=false;
LevelTiles[GOOMBA].interactable=false;

LevelTiles[GOOMBA].tile_frect.w=16;
LevelTiles[GOOMBA].tile_frect.h=16;
LevelTiles[GOOMBA].tile_frect.x=0;
LevelTiles[GOOMBA].tile_frect.y=16;

//GREENKOOPA
LevelTiles[GREENKOOPA].layer=1;
LevelTiles[GREENKOOPA].tile_type=GREENKOOPA;
LevelTiles[GREENKOOPA].isFloor=false;
LevelTiles[GREENKOOPA].interactable=false;

LevelTiles[GREENKOOPA].tile_frect.w=16;
LevelTiles[GREENKOOPA].tile_frect.h=24;
LevelTiles[GREENKOOPA].tile_frect.x=96;
LevelTiles[GREENKOOPA].tile_frect.y=8;

//BUZZYBEATLE
LevelTiles[BUZZYBEATLE].layer=1;
LevelTiles[BUZZYBEATLE].tile_type=BUZZYBEATLE;
LevelTiles[BUZZYBEATLE].isFloor=false;
LevelTiles[BUZZYBEATLE].interactable=false;

LevelTiles[BUZZYBEATLE].tile_frect.w=16;
LevelTiles[BUZZYBEATLE].tile_frect.h=16;
LevelTiles[BUZZYBEATLE].tile_frect.x=512;
LevelTiles[BUZZYBEATLE].tile_frect.y=16;
}