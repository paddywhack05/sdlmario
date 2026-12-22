#include"../include/game.h"
#include"../include/level.h"
#include"../include/tiles.h"
#include <SDL3/SDL.h>
meta_tile LevelTiles[LEVELTILE_MAX];
meta_tile *pLevelTiles=&LevelTiles[0];//BUZZYBEATLE

//LevelTiles[GROUNDBLOCK].layer=1;
void initLevelTiles(){
memset(pLevelTiles,0,sizeof(meta_tile)*LEVELTILE_MAX);//does not seem to need this but cant hurt
//GROUNDBLOCK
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

//MULTICOINFULLBLOCK
LevelTiles[MULTICOINFULLBLOCK]=LevelTiles[FULLBRICKBLOCK];
LevelTiles[MULTICOINFULLBLOCK].tile_type=MULTICOINFULLBLOCK;

//MULTICOINBLOCK
LevelTiles[MULTICOINBLOCK]=LevelTiles[BRICKBLOCK];
LevelTiles[MULTICOINBLOCK].tile_type=MULTICOINBLOCK;

//POWERUPBLOCK
LevelTiles[POWERUPBLOCK]=LevelTiles[BRICKBLOCK];
LevelTiles[POWERUPBLOCK].tile_type=POWERUPBLOCK;

//POWERUPFULLBLOCK
LevelTiles[POWERUPFULLBLOCK]=LevelTiles[FULLBRICKBLOCK];
LevelTiles[POWERUPFULLBLOCK].tile_type=POWERUPFULLBLOCK;

//ONEUPBLOCK
LevelTiles[ONEUPBLOCK]=LevelTiles[BRICKBLOCK];
LevelTiles[ONEUPBLOCK].tile_type=ONEUPBLOCK;

//ONEUPFULLBLOCK
LevelTiles[ONEUPFULLBLOCK]=LevelTiles[FULLBRICKBLOCK];
LevelTiles[ONEUPFULLBLOCK].tile_type=ONEUPFULLBLOCK;

//STARBLOCK
LevelTiles[STARBLOCK]=LevelTiles[BRICKBLOCK];
LevelTiles[STARBLOCK].tile_type=STARBLOCK;

//STARFULLBLOCK
LevelTiles[STARFULLBLOCK]=LevelTiles[FULLBRICKBLOCK];
LevelTiles[STARFULLBLOCK].tile_type=STARFULLBLOCK;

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


//STARQUESTIONBLOCK
LevelTiles[STARQUESTIONBLOCK] = LevelTiles[QUESTIONBLOCK];
LevelTiles[STARQUESTIONBLOCK].tile_type=STARQUESTIONBLOCK;

//EMPTYQUESTIONBLOCK
LevelTiles[EMPTYQUESTIONBLOCK] = LevelTiles[QUESTIONBLOCK];
LevelTiles[EMPTYQUESTIONBLOCK].tile_type=EMPTYQUESTIONBLOCK;
LevelTiles[EMPTYQUESTIONBLOCK].interactable=false;

LevelTiles[EMPTYQUESTIONBLOCK].tile_frect.x=349;
LevelTiles[EMPTYQUESTIONBLOCK].tile_frect.y=78;

//INVBLOCK
LevelTiles[INVBLOCK].layer=1;
LevelTiles[INVBLOCK].isFloor=false;
LevelTiles[INVBLOCK].tile_Pallete=TILE_COINS;
LevelTiles[INVBLOCK].tile_type=INVBLOCK;
LevelTiles[INVBLOCK].interactable=true;

LevelTiles[INVBLOCK].tile_frect.x=365;
LevelTiles[INVBLOCK].tile_frect.y=78;
LevelTiles[INVBLOCK].tile_frect.w=16;
LevelTiles[INVBLOCK].tile_frect.h=16;

//INVCOINBLOCK
LevelTiles[INVCOINBLOCK] = LevelTiles[INVBLOCK];
LevelTiles[INVCOINBLOCK].tile_type=INVCOINBLOCK;

//INVPOWERBLOCK
LevelTiles[INVPOWERBLOCK] = LevelTiles[INVBLOCK];
LevelTiles[INVPOWERBLOCK].tile_type=INVPOWERBLOCK;

//INVSTARBLOCK
LevelTiles[INVSTARBLOCK] = LevelTiles[INVBLOCK];
LevelTiles[INVSTARBLOCK].tile_type=INVSTARBLOCK;

//INVONEUPBLOCK
LevelTiles[INVONEUPBLOCK] = LevelTiles[INVBLOCK];
LevelTiles[INVONEUPBLOCK].tile_type=INVONEUPBLOCK;

//EMPTYBLOCK
LevelTiles[EMPTYBLOCK].layer=1;
LevelTiles[EMPTYBLOCK].isFloor=true;
LevelTiles[EMPTYBLOCK].tile_Pallete=TILE_GROUND;
LevelTiles[EMPTYBLOCK].tile_type=EMPTYBLOCK;
LevelTiles[EMPTYBLOCK].interactable=false;

LevelTiles[EMPTYBLOCK].tile_frect.x=51;
LevelTiles[EMPTYBLOCK].tile_frect.y=16;
LevelTiles[EMPTYBLOCK].tile_frect.w=16;
LevelTiles[EMPTYBLOCK].tile_frect.h=16;
//SOLIDBLOCK
LevelTiles[SOLIDBLOCK].layer=1;
LevelTiles[SOLIDBLOCK].tile_type=SOLIDBLOCK;
LevelTiles[SOLIDBLOCK].isFloor=true;
LevelTiles[SOLIDBLOCK].interactable=false;
LevelTiles[SOLIDBLOCK].tile_Pallete=TILE_GROUND;

LevelTiles[SOLIDBLOCK].tile_frect.w=16;
LevelTiles[SOLIDBLOCK].tile_frect.h=16;
LevelTiles[SOLIDBLOCK].tile_frect.x=0;
LevelTiles[SOLIDBLOCK].tile_frect.y=33;

//UNDERWATERBLOCK
LevelTiles[UNDERWATERBLOCK].layer=1;
LevelTiles[UNDERWATERBLOCK].tile_type=UNDERWATERBLOCK;
LevelTiles[UNDERWATERBLOCK].isFloor=true;
LevelTiles[UNDERWATERBLOCK].interactable=false;
LevelTiles[UNDERWATERBLOCK].tile_Pallete=TILE_GROUND;

LevelTiles[UNDERWATERBLOCK].tile_frect.w=16;
LevelTiles[UNDERWATERBLOCK].tile_frect.h=16;
LevelTiles[UNDERWATERBLOCK].tile_frect.x=0;
LevelTiles[UNDERWATERBLOCK].tile_frect.y=50;

//CASTLEBRICK
LevelTiles[CASTLEBRICK] = LevelTiles[UNDERWATERBLOCK];
LevelTiles[CASTLEBRICK].tile_type=CASTLEBRICK;
LevelTiles[CASTLEBRICK].tile_frect.y+=17;

//119 16
//BULLETCANNON
LevelTiles[BULLETCANNON].layer=1;
LevelTiles[BULLETCANNON].tile_type=BULLETCANNON;
LevelTiles[BULLETCANNON].isFloor=true;
LevelTiles[BULLETCANNON].interactable=true;
LevelTiles[BULLETCANNON].tile_Pallete=TILE_GROUND;

LevelTiles[BULLETCANNON].tile_frect.w=16;
LevelTiles[BULLETCANNON].tile_frect.h=16;
LevelTiles[BULLETCANNON].tile_frect.x=119;
LevelTiles[BULLETCANNON].tile_frect.y=16;

//119 33
//BULLETMIDDLE
LevelTiles[BULLETMIDDLE].layer=1;
LevelTiles[BULLETMIDDLE].tile_type=BULLETMIDDLE;
LevelTiles[BULLETMIDDLE].isFloor=true;
LevelTiles[BULLETMIDDLE].interactable=true;
LevelTiles[BULLETMIDDLE].tile_Pallete=TILE_GROUND;

LevelTiles[BULLETMIDDLE].tile_frect.w=16;
LevelTiles[BULLETMIDDLE].tile_frect.h=16;
LevelTiles[BULLETMIDDLE].tile_frect.x=119;
LevelTiles[BULLETMIDDLE].tile_frect.y=33;

//BULLETBASE
LevelTiles[BULLETBASE].layer=1;
LevelTiles[BULLETBASE].tile_type=BULLETBASE;
LevelTiles[BULLETBASE].isFloor=true;
LevelTiles[BULLETBASE].interactable=true;
LevelTiles[BULLETBASE].tile_Pallete=TILE_GROUND;

LevelTiles[BULLETBASE].tile_frect.w=16;
LevelTiles[BULLETBASE].tile_frect.h=16;
LevelTiles[BULLETBASE].tile_frect.x=119;
LevelTiles[BULLETBASE].tile_frect.y=50;

//WATEREXITPIPETOP
LevelTiles[WATEREXITPIPETOP].tile_type=WATEREXITPIPETOP;
LevelTiles[WATEREXITPIPETOP].isFloor=true;
LevelTiles[WATEREXITPIPETOP].interactable=true;
LevelTiles[WATEREXITPIPETOP].tile_Pallete=TILE_GROUND;

LevelTiles[WATEREXITPIPETOP].tile_frect.w=16;
LevelTiles[WATEREXITPIPETOP].tile_frect.h=16;
LevelTiles[WATEREXITPIPETOP].tile_frect.x=85;
LevelTiles[WATEREXITPIPETOP].tile_frect.y=50;

//WATEREXITPIPEBOTTOM
LevelTiles[WATEREXITPIPEBOTTOM] = LevelTiles[WATEREXITPIPETOP];
LevelTiles[WATEREXITPIPEBOTTOM].tile_type=WATEREXITPIPEBOTTOM;
LevelTiles[WATEREXITPIPEBOTTOM].tile_frect.y+=17;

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

//SIDEPIPETOP
LevelTiles[SIDEPIPETOP].layer=1;
LevelTiles[SIDEPIPETOP].tile_type=SIDEPIPETOP;
LevelTiles[SIDEPIPETOP].isFloor=true;
LevelTiles[SIDEPIPETOP].interactable=false;
LevelTiles[SIDEPIPETOP].tile_Pallete=TILE_PIPES;

LevelTiles[SIDEPIPETOP].tile_frect.w=16;
LevelTiles[SIDEPIPETOP].tile_frect.h=16;
LevelTiles[SIDEPIPETOP].tile_frect.x=85;
LevelTiles[SIDEPIPETOP].tile_frect.y=230;

//SIDEPIPEMIDDLETOP,
LevelTiles[SIDEPIPEMIDDLETOP]=LevelTiles[SIDEPIPETOP];
LevelTiles[SIDEPIPEMIDDLETOP].tile_type=SIDEPIPEMIDDLETOP;
LevelTiles[SIDEPIPEMIDDLETOP].tile_frect.x+=17;

//SIDEPIPECONNECTORTOP
LevelTiles[SIDEPIPECONNECTORTOP]=LevelTiles[SIDEPIPEMIDDLETOP];
LevelTiles[SIDEPIPECONNECTORTOP].tile_type=SIDEPIPECONNECTORTOP;
LevelTiles[SIDEPIPECONNECTORTOP].tile_frect.x+=17;


//SIDEPIPEBOTTOM,
LevelTiles[SIDEPIPEBOTTOM]=LevelTiles[SIDEPIPETOP];
LevelTiles[SIDEPIPEBOTTOM].tile_type=SIDEPIPEBOTTOM;
LevelTiles[SIDEPIPEBOTTOM].tile_frect.y+=17;

//SIDEPIPEMIDDLEBOTTOM,
LevelTiles[SIDEPIPEMIDDLEBOTTOM]=LevelTiles[SIDEPIPEBOTTOM];
LevelTiles[SIDEPIPEMIDDLEBOTTOM].tile_type=SIDEPIPEMIDDLEBOTTOM;
LevelTiles[SIDEPIPEMIDDLEBOTTOM].tile_frect.x+=17;

//SIDEPIPECONNECTORBOTTOM
LevelTiles[SIDEPIPECONNECTORBOTTOM]=LevelTiles[SIDEPIPEMIDDLEBOTTOM];
LevelTiles[SIDEPIPECONNECTORBOTTOM].tile_type=SIDEPIPECONNECTORBOTTOM;
LevelTiles[SIDEPIPECONNECTORBOTTOM].tile_frect.x+=17;

//TREELEFT
LevelTiles[TREELEFT].layer=1;
LevelTiles[TREELEFT].tile_type=TREELEFT;
LevelTiles[TREELEFT].isFloor=true;
LevelTiles[TREELEFT].interactable=false;
LevelTiles[TREELEFT].tile_Pallete=TILE_PIPES;

LevelTiles[TREELEFT].tile_frect.w=16;
LevelTiles[TREELEFT].tile_frect.h=16;
LevelTiles[TREELEFT].tile_frect.x=0;
LevelTiles[TREELEFT].tile_frect.y=196;

//TREEMIDDLE
LevelTiles[TREEMIDDLE] = LevelTiles[TREELEFT];
LevelTiles[TREEMIDDLE].tile_type=TREEMIDDLE;
LevelTiles[TREEMIDDLE].tile_frect.x = 17;

//TREERIGHT
LevelTiles[TREERIGHT] = LevelTiles[TREELEFT];
LevelTiles[TREERIGHT].tile_type=TREERIGHT;
LevelTiles[TREERIGHT].tile_frect.x = 34;

//MUSHLEFT
LevelTiles[MUSHLEFT].layer=1;
LevelTiles[MUSHLEFT].tile_type=MUSHLEFT;
LevelTiles[MUSHLEFT].isFloor=true;
LevelTiles[MUSHLEFT].interactable=false;
LevelTiles[MUSHLEFT].tile_Pallete=TILE_PIPES;

LevelTiles[MUSHLEFT].tile_frect.w=16;
LevelTiles[MUSHLEFT].tile_frect.h=16;
LevelTiles[MUSHLEFT].tile_frect.x=51;
LevelTiles[MUSHLEFT].tile_frect.y=196;

//MUSHMIDDLE
LevelTiles[MUSHMIDDLE] = LevelTiles[MUSHLEFT];
LevelTiles[MUSHMIDDLE].tile_type=MUSHMIDDLE;
LevelTiles[MUSHMIDDLE].tile_frect.x = 68;

//MUSHRIGHT
LevelTiles[MUSHRIGHT] = LevelTiles[MUSHLEFT];
LevelTiles[MUSHRIGHT].tile_type=MUSHRIGHT;
LevelTiles[MUSHRIGHT].tile_frect.x = 85;

//CLOUDBLOCK
LevelTiles[CLOUDBLOCK].layer=1;
LevelTiles[CLOUDBLOCK].tile_type=CLOUDBLOCK;
LevelTiles[CLOUDBLOCK].isFloor=true;
LevelTiles[CLOUDBLOCK].interactable=false;
LevelTiles[CLOUDBLOCK].tile_Pallete=TILE_WATER;

LevelTiles[CLOUDBLOCK].tile_frect.w=16;
LevelTiles[CLOUDBLOCK].tile_frect.h=16;
LevelTiles[CLOUDBLOCK].tile_frect.x=366;
LevelTiles[CLOUDBLOCK].tile_frect.y=16;

//BOWSERBRIDGE
LevelTiles[BOWSERBRIDGE]=LevelTiles[CLOUDBLOCK];
LevelTiles[BOWSERBRIDGE].tile_type=BOWSERBRIDGE;
LevelTiles[BOWSERBRIDGE].tile_frect.y+=17;

//BRIDGE 34 33
LevelTiles[BRIDGE].layer=1;
LevelTiles[BRIDGE].tile_type=BRIDGE;
LevelTiles[BRIDGE].isFloor=true;
LevelTiles[BRIDGE].interactable=false;
LevelTiles[BRIDGE].tile_Pallete=TILE_GROUND;

LevelTiles[BRIDGE].tile_frect.w=16;
LevelTiles[BRIDGE].tile_frect.h=16;
LevelTiles[BRIDGE].tile_frect.x=34;
LevelTiles[BRIDGE].tile_frect.y=33;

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

//CASTLEDOORWAYBOTTOM
LevelTiles[CASTLEDOORWAYBOTTOM]=LevelTiles[CASTLEDOORWAYTOP];
LevelTiles[CASTLEDOORWAYBOTTOM].tile_type=CASTLEDOORWAYBOTTOM;
LevelTiles[CASTLEDOORWAYBOTTOM].tile_frect.y=33;

//CASTLEHALFBLOCKRB
LevelTiles[CASTLEHALFBLOCKRB].layer=1;
LevelTiles[CASTLEHALFBLOCKRB].tile_type=CASTLEHALFBLOCKRB;
LevelTiles[CASTLEHALFBLOCKRB].isFloor=false;
LevelTiles[CASTLEHALFBLOCKRB].interactable=false;
LevelTiles[CASTLEHALFBLOCKRB].tile_Pallete=TILE_GROUND;

LevelTiles[CASTLEHALFBLOCKRB].tile_frect.w=16;
LevelTiles[CASTLEHALFBLOCKRB].tile_frect.h=16;
LevelTiles[CASTLEHALFBLOCKRB].tile_frect.x=51;
LevelTiles[CASTLEHALFBLOCKRB].tile_frect.y=33;

//CASTLEHALFBLOCKLB
LevelTiles[CASTLEHALFBLOCKLB].layer=1;
LevelTiles[CASTLEHALFBLOCKLB].tile_type=CASTLEHALFBLOCKLB;
LevelTiles[CASTLEHALFBLOCKLB].isFloor=false;
LevelTiles[CASTLEHALFBLOCKLB].interactable=false;
LevelTiles[CASTLEHALFBLOCKLB].tile_Pallete=TILE_GROUND;

LevelTiles[CASTLEHALFBLOCKLB].tile_frect.w=16;
LevelTiles[CASTLEHALFBLOCKLB].tile_frect.h=16;
LevelTiles[CASTLEHALFBLOCKLB].tile_frect.x=85;
LevelTiles[CASTLEHALFBLOCKLB].tile_frect.y=33;

//CASTLEBLOCK
LevelTiles[CASTLEBLOCK].layer=1;
LevelTiles[CASTLEBLOCK].tile_type=CASTLEBLOCK;
LevelTiles[CASTLEBLOCK].isFloor=false;
LevelTiles[CASTLEBLOCK].interactable=false;
LevelTiles[CASTLEBLOCK].tile_Pallete=TILE_GROUND;

LevelTiles[CASTLEBLOCK].tile_frect.w=16;
LevelTiles[CASTLEBLOCK].tile_frect.h=16;
LevelTiles[CASTLEBLOCK].tile_frect.x=68;
LevelTiles[CASTLEBLOCK].tile_frect.y=33;

//MUSHROOMSTEMTOP
LevelTiles[MUSHROOMSTEMTOP].layer=1;
LevelTiles[MUSHROOMSTEMTOP].tile_type=MUSHROOMSTEMTOP;
LevelTiles[MUSHROOMSTEMTOP].isFloor=false;
LevelTiles[MUSHROOMSTEMTOP].interactable=false;
LevelTiles[MUSHROOMSTEMTOP].tile_Pallete=TILE_GROUND;

LevelTiles[MUSHROOMSTEMTOP].tile_frect.w=16;
LevelTiles[MUSHROOMSTEMTOP].tile_frect.h=16;
LevelTiles[MUSHROOMSTEMTOP].tile_frect.x=68;
LevelTiles[MUSHROOMSTEMTOP].tile_frect.y=50;

//MUSHROOMSTEM
LevelTiles[MUSHROOMSTEM] = LevelTiles[MUSHROOMSTEMTOP];
LevelTiles[MUSHROOMSTEM].tile_type=MUSHROOMSTEM;
LevelTiles[MUSHROOMSTEM].tile_frect.y+=17;

//BIGTREEBASE
LevelTiles[BIGTREEBASE].layer=1;
LevelTiles[BIGTREEBASE].tile_type=BIGTREEBASE;
LevelTiles[BIGTREEBASE].isFloor=false;
LevelTiles[BIGTREEBASE].interactable=false;
LevelTiles[BIGTREEBASE].tile_Pallete=TILE_GROUND;

LevelTiles[BIGTREEBASE].tile_frect.w=16;
LevelTiles[BIGTREEBASE].tile_frect.h=16;
LevelTiles[BIGTREEBASE].tile_frect.x=17;
LevelTiles[BIGTREEBASE].tile_frect.y=33;

//SMALLTREEBASE
LevelTiles[SMALLTREEBASE].layer=1;
LevelTiles[SMALLTREEBASE].tile_type=SMALLTREEBASE;
LevelTiles[SMALLTREEBASE].isFloor=false;
LevelTiles[SMALLTREEBASE].interactable=false;
LevelTiles[SMALLTREEBASE].tile_Pallete=TILE_GROUND;

LevelTiles[SMALLTREEBASE].tile_frect.w=16;
LevelTiles[SMALLTREEBASE].tile_frect.h=16;
LevelTiles[SMALLTREEBASE].tile_frect.x=17;
LevelTiles[SMALLTREEBASE].tile_frect.y=67;

//FENCE
LevelTiles[FENCE].layer=1;
LevelTiles[FENCE].tile_type=FENCE;
LevelTiles[FENCE].isFloor=false;
LevelTiles[FENCE].interactable=false;
LevelTiles[FENCE].tile_Pallete=TILE_GROUND;

LevelTiles[FENCE].tile_frect.w=16;
LevelTiles[FENCE].tile_frect.h=16;
LevelTiles[FENCE].tile_frect.x=34;
LevelTiles[FENCE].tile_frect.y=67;
//PULLEYLEFT
LevelTiles[PULLEYLEFT].layer=1;
LevelTiles[PULLEYLEFT].tile_type=PULLEYLEFT;
LevelTiles[PULLEYLEFT].isFloor=false;
LevelTiles[PULLEYLEFT].interactable=false;
LevelTiles[PULLEYLEFT].tile_Pallete=TILE_GROUND;

LevelTiles[PULLEYLEFT].tile_frect.w=16;
LevelTiles[PULLEYLEFT].tile_frect.h=16;
LevelTiles[PULLEYLEFT].tile_frect.x=17;
LevelTiles[PULLEYLEFT].tile_frect.y=50;


//PULLEYMIDDLE
LevelTiles[PULLEYMIDDLE]=LevelTiles[PULLEYLEFT];
LevelTiles[PULLEYMIDDLE].tile_type=PULLEYMIDDLE;
LevelTiles[PULLEYMIDDLE].tile_frect.x=34;


//PULLEYRIGHT
LevelTiles[PULLEYRIGHT]=LevelTiles[PULLEYMIDDLE];
LevelTiles[PULLEYRIGHT].tile_type=PULLEYRIGHT;
LevelTiles[PULLEYRIGHT].tile_frect.x=51;


//PULLEYROPE
LevelTiles[PULLEYROPE].layer=1;
LevelTiles[PULLEYROPE].tile_type=PULLEYROPE;
LevelTiles[PULLEYROPE].isFloor=false;
LevelTiles[PULLEYROPE].interactable=false;
LevelTiles[PULLEYROPE].tile_Pallete=TILE_GROUND;

LevelTiles[PULLEYROPE].tile_frect.w=16;
LevelTiles[PULLEYROPE].tile_frect.h=16;
LevelTiles[PULLEYROPE].tile_frect.x=51;
LevelTiles[PULLEYROPE].tile_frect.y=67;

//CLOUDTL
LevelTiles[CLOUDTL].layer=1;
LevelTiles[CLOUDTL].tile_type=CLOUDTL;
LevelTiles[CLOUDTL].isFloor=false;
LevelTiles[CLOUDTL].interactable=false;
LevelTiles[CLOUDTL].tile_Pallete=TILE_WATER;

LevelTiles[CLOUDTL].tile_frect.w=16;
LevelTiles[CLOUDTL].tile_frect.h=16;
LevelTiles[CLOUDTL].tile_frect.x=298;
LevelTiles[CLOUDTL].tile_frect.y=16;
//CLOUDTM
LevelTiles[CLOUDTM] = LevelTiles[CLOUDTL];
LevelTiles[CLOUDTM].tile_type = CLOUDTM;
LevelTiles[CLOUDTM].tile_frect.x+=17;
//CLOUDTR
LevelTiles[CLOUDTR] = LevelTiles[CLOUDTM];
LevelTiles[CLOUDTR].tile_type = CLOUDTR;
LevelTiles[CLOUDTR].tile_frect.x+=17;
//CLOUDBL
LevelTiles[CLOUDBL] = LevelTiles[CLOUDTL];
LevelTiles[CLOUDBL].tile_type = CLOUDBL;
LevelTiles[CLOUDBL].tile_frect.y+=17;
//CLOUDBM
LevelTiles[CLOUDBM] = LevelTiles[CLOUDBL];
LevelTiles[CLOUDBM].tile_type = CLOUDBM;
LevelTiles[CLOUDBM].tile_frect.x+=17;
//CLOUDBR
LevelTiles[CLOUDBR] = LevelTiles[CLOUDBM];
LevelTiles[CLOUDBR].tile_type = CLOUDBR;
LevelTiles[CLOUDBR].tile_frect.x+=17;

//WATERTOP
LevelTiles[WATERTOP] = LevelTiles[CLOUDTR];
LevelTiles[WATERTOP].tile_type=WATERTOP;
LevelTiles[WATERTOP].tile_frect.x+=17;

//WATERFULL
LevelTiles[WATERFULL] = LevelTiles[CLOUDBR];
LevelTiles[WATERFULL].tile_type=WATERFULL;
LevelTiles[WATERFULL].tile_frect.x+=17;

//BUSHLEFT
LevelTiles[BUSHLEFT].layer=1;
LevelTiles[BUSHLEFT].tile_type=BUSHLEFT;
LevelTiles[BUSHLEFT].isFloor=false;
LevelTiles[BUSHLEFT].interactable=false;
LevelTiles[BUSHLEFT].tile_Pallete=TILE_PIPES;

LevelTiles[BUSHLEFT].tile_frect.w=16;
LevelTiles[BUSHLEFT].tile_frect.h=16;
LevelTiles[BUSHLEFT].tile_frect.x=0;
LevelTiles[BUSHLEFT].tile_frect.y=213;

//BUSHMIDDLE
LevelTiles[BUSHMIDDLE]=LevelTiles[BUSHLEFT];
LevelTiles[BUSHMIDDLE].tile_type=BUSHMIDDLE;
LevelTiles[BUSHMIDDLE].tile_frect.x+=17;

//BUSHRIGHT
LevelTiles[BUSHRIGHT]=LevelTiles[BUSHMIDDLE];
LevelTiles[BUSHRIGHT].tile_type=BUSHRIGHT;
LevelTiles[BUSHRIGHT].tile_frect.x+=17;

//CORAL
LevelTiles[CORAL]=LevelTiles[BUSHRIGHT];
LevelTiles[CORAL].tile_type=CORAL;
LevelTiles[CORAL].tile_frect.x+=17;
LevelTiles[CORAL].isFloor=true;

//TREELEAVESMALL
LevelTiles[TREELEAVESMALL].layer=1;
LevelTiles[TREELEAVESMALL].tile_type=TREELEAVESMALL;
LevelTiles[TREELEAVESMALL].isFloor=false;
LevelTiles[TREELEAVESMALL].interactable=false;
LevelTiles[TREELEAVESMALL].tile_Pallete=TILE_PIPES;

LevelTiles[TREELEAVESMALL].tile_frect.w=16;
LevelTiles[TREELEAVESMALL].tile_frect.h=16;
LevelTiles[TREELEAVESMALL].tile_frect.x=85;
LevelTiles[TREELEAVESMALL].tile_frect.y=213;

//TREELEAVEBIGBOTTOM
LevelTiles[TREELEAVEBIGBOTTOM]=LevelTiles[TREELEAVESMALL];
LevelTiles[TREELEAVEBIGBOTTOM].tile_type=TREELEAVEBIGBOTTOM;
LevelTiles[TREELEAVEBIGBOTTOM].tile_frect.x+=17;

//TREELEAVEBIGTOP
LevelTiles[TREELEAVEBIGTOP]=LevelTiles[TREELEAVEBIGBOTTOM];
LevelTiles[TREELEAVEBIGTOP].tile_type=TREELEAVEBIGTOP;
LevelTiles[TREELEAVEBIGTOP].tile_frect.y-=17;

//BRIDGERAILING
BRIDGERAILING;
LevelTiles[BRIDGERAILING].layer=1;
LevelTiles[BRIDGERAILING].tile_type=BRIDGERAILING;
LevelTiles[BRIDGERAILING].isFloor=false;
LevelTiles[BRIDGERAILING].interactable=false;
LevelTiles[BRIDGERAILING].tile_Pallete=TILE_PIPES;

LevelTiles[BRIDGERAILING].tile_frect.w=16;
LevelTiles[BRIDGERAILING].tile_frect.h=16;
LevelTiles[BRIDGERAILING].tile_frect.x=0;
LevelTiles[BRIDGERAILING].tile_frect.y=230;

//BOWSERBRIDGECHAIN
LevelTiles[BOWSERBRIDGECHAIN]=LevelTiles[BRIDGERAILING];
LevelTiles[BOWSERBRIDGECHAIN].tile_type=BOWSERBRIDGECHAIN;
LevelTiles[BOWSERBRIDGECHAIN].tile_frect.x+=17;


//HILLSLOPELEFT
LevelTiles[HILLSLOPELEFT].layer=1;
LevelTiles[HILLSLOPELEFT].tile_type=HILLSLOPELEFT;
LevelTiles[HILLSLOPELEFT].isFloor=false;
LevelTiles[HILLSLOPELEFT].interactable=false;
LevelTiles[HILLSLOPELEFT].tile_Pallete=TILE_PIPES;

LevelTiles[HILLSLOPELEFT].tile_frect.w=16;
LevelTiles[HILLSLOPELEFT].tile_frect.h=16;
LevelTiles[HILLSLOPELEFT].tile_frect.x=0;
LevelTiles[HILLSLOPELEFT].tile_frect.y=247;

//HILLHOLELEFT
LevelTiles[HILLHOLELEFT]=LevelTiles[HILLSLOPELEFT];
LevelTiles[HILLHOLELEFT].tile_type=HILLHOLELEFT;
LevelTiles[HILLHOLELEFT].tile_frect.x+=17;

//HILLMIDDLE
LevelTiles[HILLMIDDLE]=LevelTiles[HILLHOLELEFT];
LevelTiles[HILLMIDDLE].tile_type=HILLMIDDLE;
LevelTiles[HILLMIDDLE].tile_frect.x+=17;

//HILLHOLERIGHT
LevelTiles[HILLHOLERIGHT]=LevelTiles[HILLMIDDLE];
LevelTiles[HILLHOLERIGHT].tile_type=HILLHOLERIGHT;
LevelTiles[HILLHOLERIGHT].tile_frect.x+=17;

//HILLSLOPERIGHT
LevelTiles[HILLSLOPERIGHT]=LevelTiles[HILLHOLERIGHT];
LevelTiles[HILLSLOPERIGHT].tile_type=HILLSLOPERIGHT;
LevelTiles[HILLSLOPERIGHT].tile_frect.x+=17;

//HILLPEAK
LevelTiles[HILLPEAK]=LevelTiles[HILLMIDDLE];
LevelTiles[HILLPEAK].tile_type=HILLPEAK;
LevelTiles[HILLPEAK].tile_frect.y-=17;
//!should probly use another system for this
/*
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

//REDKOOPA
LevelTiles[REDKOOPA]=LevelTiles[GREENKOOPA];
LevelTiles[REDKOOPA].tile_type=REDKOOPA;

//BUZZYBEATLE
LevelTiles[BUZZYBEATLE].layer=1;
LevelTiles[BUZZYBEATLE].tile_type=BUZZYBEATLE;
LevelTiles[BUZZYBEATLE].isFloor=false;
LevelTiles[BUZZYBEATLE].interactable=false;

LevelTiles[BUZZYBEATLE].tile_frect.w=16;
LevelTiles[BUZZYBEATLE].tile_frect.h=16;
LevelTiles[BUZZYBEATLE].tile_frect.x=512;
LevelTiles[BUZZYBEATLE].tile_frect.y=16;
*/
}