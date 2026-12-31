#include "../include/levelEditor.h"
#include "../include/rendering.h"
#include "../include/renderSprites.h"
#include "../include/textures.h"
#include "../include/constants.h"
#include "../include/camera.h"
#include "../include/level.h"
#include "../include/tiles.h"
#include "../include/animation.h"
#include "../include/enemyData.h"
#include "../include/enemy.h"
#include "../include/ui.h"
#include <SDL3/SDL.h>
EditorState editorState;
MouseState mouseState;
SDL_FRect sideBar={0};
char ** tileDescriptor=NULL;//!you have to free this and everything thats in it n good place now because when ur in the level editor you are stuck
char ** enemyDescriptor=NULL;
#define NUM_BTNS 16
void setUpEditorRenderer(SDL_Renderer *renderer){
    SDL_SetRenderLogicalPresentation(renderer,EDITOR_w,EDITOR_h,SDL_LOGICAL_PRESENTATION_DISABLED);
    
}
void initTileDescriptors(){
    char path[PATHLEN];
    size_t size;
    void *data;
        SDL_Log("%s",SDL_GetError());
        SDL_snprintf(path,PATHLEN,"%sconfig/tiles.txt",SDL_GetBasePath());
        data = SDL_LoadFile(&path[0],&size);
        if(data==NULL){
            SDL_Log("Error loading tile names");
            return;
        }
        char *stringData = (char*)data;//come on down to segfault town
        size_t curIndex=0;
        char buffer[40]={0};//buffer for current enum to be stored
        int bufferIndex=0;
        tileDescriptor = SDL_malloc(sizeof(char*)*(LEVELTILE_MAX+1));//+1 because enums start at 0
        for(size_t i = 0;i<size;i++){
            if(bufferIndex>39){
                SDL_Log("long ass dumb ass name buffer overflow");
                SDL_Quit();
            }
            if(stringData[i]==','){
                char * str = SDL_malloc((bufferIndex+1)*sizeof(char));//I HATE C STRINGS
                strcpy(str,&buffer[0]);
                tileDescriptor[curIndex]=str;
                memset(&buffer[0],0,sizeof(char)*40);
                curIndex++;
                bufferIndex=0;
                continue;
            }
            if(stringData[i]=='\n'||stringData[i]=='\r'||stringData[i]=='\t'||stringData[i]==' '||stringData[i]=='\0'){//horrrrrrayyyyy
                bufferIndex=0;//breaks on windows without his
                continue;
            }
            buffer[bufferIndex]=stringData[i];
            bufferIndex++;
            buffer[bufferIndex]='\0';
        }
        for(size_t j=0;j<curIndex;j++){
            SDL_Log("%s",tileDescriptor[j]);
            if(curIndex==LEVELTILE_MAX+1){
                SDL_Log("perffect");
            }
        }
        SDL_free(data);
}
void initEnemyDescriptors(){
        char path[PATHLEN];
    size_t size;
    void *data;
        SDL_Log("%s",SDL_GetError());
        SDL_snprintf(path,PATHLEN,"%sconfig/enemies.txt",SDL_GetBasePath());
        data = SDL_LoadFile(&path[0],&size);
        if(data==NULL){
            SDL_Log("Error loading enemy names");
            return;
        }
        char *stringData = (char*)data;//come on down to segfault town
        size_t curIndex=0;
        char buffer[40]={0};//buffer for current enum to be stored
        int bufferIndex=0;
        enemyDescriptor = SDL_malloc(sizeof(char*)*(ENEMYEND+1));
        for(size_t i = 0;i<size;i++){
            if(bufferIndex>39){
                SDL_Log("long ass dumb ass name buffer overflow");
                SDL_Quit();
            }
            if(stringData[i]==','){
                char * str = SDL_malloc((bufferIndex+1)*sizeof(char));//I HATE C STRINGS
                strcpy(str,&buffer[0]);
                enemyDescriptor[curIndex]=str;
                memset(&buffer[0],0,sizeof(char)*40);
                curIndex++;
                bufferIndex=0;
                continue;
            }
            if(stringData[i]=='\n'||stringData[i]=='\r'||stringData[i]=='\t'||stringData[i]==' '||stringData[i]=='\0'){//horrrrrrayyyyy
                bufferIndex=0;//breaks on windows without his
                continue;
            }
            buffer[bufferIndex]=stringData[i];
            bufferIndex++;
            buffer[bufferIndex]='\0';
        }
        for(size_t j=0;j<curIndex;j++){
            SDL_Log("%s",enemyDescriptor[j]);
            if(curIndex==ENEMYEND+1){
                SDL_Log("perffect");
            }
        }
        SDL_free(data);
}
static void SDLCALL fileDialogResult(void *userdata, const char * const *filelist, int filter){
    SDL_Log("call returned, %s",*filelist);
    if(*filelist==NULL){
        return;
    }
    if(editorState.levelPath!=NULL){
        SDL_free(editorState.levelPath);
    }
    editorState.levelPath = SDL_strdup(*filelist);
    loadLevelFile(editorState.levelPath);
}
void initLevelEditor(SDL_Renderer *renderer,SDL_Window *window){

    char *levelPath = SDL_malloc(PATHLEN);
    SDL_snprintf(levelPath,PATHLEN,"%slevels/editorExample.txt",SDL_GetBasePath());
    loadLevelFile(levelPath);
    //SDL_free(levelPath);
    memset(&editorState.allButtons[0],0,sizeof(Button) * (LEVELTILE_MAX));
    for(int i = 0;i<LEVELTILE_MAX;i++){
        editorState.allButtons[i].id=i;
    }
    memset(&editorState.enemyButtons[0],0,sizeof(Button) * (ENEMYEND));
    for(int i = 0;i<ENEMYEND;i++){
        editorState.enemyButtons[i].id=i;
    }

    SDL_GetRenderOutputSize(renderer, &editorState.current_w, &editorState.current_h);

    editorState.selectedBlock=0;
    editorState.btnOffset=0;
    editorState.mode=EDITOR_TILEMODE;
    editorState.selectedEnemy=0;
    editorState.enemyOffset=0;
    editorState.levelPath=levelPath;
    initTileDescriptors();
    initEnemyDescriptors();
    
    SDL_Log("%s",enemyDescriptor[2]);
    char *newPath = SDL_malloc(PATHLEN);
    SDL_snprintf(newPath,PATHLEN,"%slevels/",SDL_GetBasePath());
    SDL_ShowOpenFileDialog(fileDialogResult,NULL,NULL,NULL,0,newPath,false);//mutates editorState.levelpath
    SDL_free(newPath);
}

void renderEnemy(SDL_Renderer *renderer,int id,Enemy *enemy){
        //SDL_Log("enemy %d",id);//why keep id if the enemy struct contains the id i hear the crowd SCREAM
        //because the id the enemy map stores and the one the array of Enemy structs gives you are different for platforms
        //big diff no but still if you want to know if a platform moves up or down you wouldnt be able to tell with just the enemy.id
    SDL_FRect  selectFrect=enemy->selectFrect;
    SDL_Texture *texture=enemyTexture;
    if(id>PLATFORMSTART&&id<PLATFORMEND){
        texture=spriteTexture;
    }
    getEnemySelectFrect(id,&selectFrect);
    
    SDL_FRect destFrect;
    destFrect.h=enemy->h;
    destFrect.w=enemy->w;
    destFrect.x=(enemy->x);
    destFrect.y=(enemy->y);
    //SDL_RenderFillRect(renderer,&destFrect);
    SDL_RenderTexture(renderer,texture,&selectFrect,&destFrect);
}
void renderFrenzy(SDL_Renderer *renderer,Enemy *enemy, int numSpawn,float xOffset){
    for(int i=0;i<numSpawn;i++){
        SDL_Log("%d",i);
        renderEnemy(renderer,enemy->id,enemy);
        enemy->x+=xOffset;
    }
}
void renderEnemyMap(SDL_Renderer *renderer){
    drawColor(renderer,greenColor);
    for(int i = 0;i<15;i++){
        for(int j = 0;j<18;j++){
            if(enemyMap[i][j+mapOffSet]>0&&enemyMap[i][j+mapOffSet]<ENEMYEND){

                if(enemyMap[i][j+mapOffSet]>ENMEMYMULTIS){
                    Enemy enemy={0};
                    int amount = getEnemyMulti(enemyMap[i][j+mapOffSet],&enemy);
                    enemy.x+=((j+mapOffSet)*16)-RcameraPos;
                    enemy.y+=i*16;

                    renderFrenzy(renderer,&enemy,amount,24);//24 is the game amount Nes hardcode unscaled
                    SDL_RenderRect(renderer,&(SDL_FRect){.x=(j*16)-(int)RcameraPos%16,.y=i*16,.w=16,.h=16});
                    continue;
                }

                Enemy enemy = pEnemyStructArray[enemyMap[i][j+mapOffSet]];
                enemy.x+=((j+mapOffSet)*16)-RcameraPos;
                enemy.y+=i*16;
                enemy.hitBox.x+=enemy.x;
                enemy.hitBox.y+=enemy.y;
                renderEnemy(renderer,enemyMap[i][j+mapOffSet],&enemy);
                SDL_RenderRect(renderer,&(SDL_FRect){.x=(j*16)-(int)RcameraPos%16,.y=i*16,.w=16,.h=16});
                if(enemy.id==SCALEPLATFORM){
                    for(int i=14/*(int)(platform->y)%16*/; i>0; i--){
                        if(tileMap[i][j+mapOffSet].tile_type==PULLEYLEFT||tileMap[i][j+mapOffSet].tile_type==PULLEYRIGHT){
                            int maxY=i*16+16;
                            SDL_FRect pulleyLine;
                            int xStart = ((j+mapOffSet)*16);
                            pulleyLine.x=xStart-RcameraPos;
                            pulleyLine.w=16;
                            pulleyLine.y=maxY;//(yIndex*16)+16;
                            pulleyLine.h=(enemy.y)-(maxY);
                            SDL_FRect pulleySelect;
                            pulleySelect = getBlockFrect(pLevelTiles[PULLEYROPE].tile_frect,pLevelTiles[PULLEYROPE].tile_Pallete);
                            SDL_RenderTexture(renderer,blockTexture,&pulleySelect,&pulleyLine);
                            break;
                        }
                    }
                }
            }
            //whoever made DRY im sorry
            //enemyMap[i][j+mapOffSet];
        }
    }
        drawColor(renderer,tileColor);
}
SDL_FRect renderLevelTexture(SDL_Renderer *renderer,SDL_Texture *windowTexture){
        SDL_FRect bg_frect={
        .w=width,
        .h=height,
        .x=0,
        .y=0,
    };
    drawColor(renderer,gameState.backgroundColor);
    SDL_RenderFillRect(renderer,&bg_frect);
    drawColor(renderer,tileColor);
    renderTileMap(renderer);
    renderEnemyMap(renderer);
    SDL_SetRenderTarget(renderer,NULL);
    SDL_RenderClear(renderer);
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    //SDL_SetRenderVSync(renderer, 1); 
    //windowTexture->h

    SDL_FRect gameRect;
    SDL_GetRenderLogicalPresentationRect(renderer, &gameRect);

//setUpEditorRenderer(renderer);
SDL_GetRenderOutputSize(renderer, &editorState.current_w, &editorState.current_h);

    SDL_FRect newGameRect={
        .w=gameRect.w,
        .h=editorState.current_h,
        .x=((editorState.current_w-gameRect.w)-gameRect.x)*2,
        .y=0,
    };
    SDL_SetRenderLogicalPresentation(renderer,editorState.current_w,editorState.current_h,SDL_LOGICAL_PRESENTATION_DISABLED);
    SDL_RenderTexture(renderer,windowTexture,NULL,&newGameRect);
    //SDL_FRect gameRect;//where the tile map is rendered
    //SDL_GetRenderLogicalPresentationRect(renderer, &gameRect);
    return newGameRect;
}
void renderTileBtns(SDL_Renderer *renderer){
       SDL_Color grey ={
        .r=50,
        .g=50,
        .b=50,
        .a=255,
    };
    SDL_FRect CharSelectFrects[41];
if(sideBar.w>(2*editorState.current_h/15)+20){
    for (int i = 0;i<40;i++){
            //SDL_Log("aaaaa");
        int yPadding=8;
        int xPadding=(i*8)+264 + i;
        //+9
        if(i>15&&i<32){
            yPadding+=9;
            xPadding-=(16*8)+16;
        }else if(i>31){
            yPadding+=18;
            xPadding-=(32*8)+32;
        }
        CharSelectFrects[i].x=(float)xPadding;
        CharSelectFrects[i].y=(float)yPadding;
        CharSelectFrects[i].w=8;
        CharSelectFrects[i].h=8;
    } 
}
    for(int i=editorState.btnOffset;i<editorState.btnOffset+NUM_BTNS;i++){
        if(i>=LEVELTILE_MAX){//i dont think the game trips to much about this one tho
            break;
        }
    SDL_FRect selectFrect = pLevelTiles[i].tile_frect;

        if(gameState.specialPallete&&pLevelTiles[i].tile_Pallete==TILE_PIPES){
        switch(gameState.specialPallete){
            case MUSHROOM_SPECIAL:
            selectFrect.y+=168;
            break;
            case SNOW_SPECIAL:
            selectFrect.y+=168;
            selectFrect.x+=164;
            break;
        }
        }else{
            selectFrect = getBlockFrect(pLevelTiles[i].tile_frect,pLevelTiles[i].tile_Pallete);
        }
        /*SDL_FRect btn={
            .h=(editorState.current_h/5)/3,
            .w=(editorState.current_h/5)/3,
            .x=10,
            .y=(((editorState.current_h/15)+10)*(i-btnoffset)),
        };*/
        SDL_FRect btn=editorState.allButtons[i].btnFrect;
    SDL_RenderRect(renderer,&btn);
    SDL_RenderTexture(renderer,blockTexture,&selectFrect,&btn);
    if(sideBar.w>(2*editorState.current_h/15)+20){//welcome to segfault town

    size_t strsize = strlen(tileDescriptor[i]);
    int *IndexArray=SDL_malloc((strsize)*sizeof(int));
    stringToSelectFrectIndexes(IndexArray,tileDescriptor[i],strsize);
    float textWidth=btn.w/6;
    float totalLen = (textWidth)*strsize;
    float startX=btn.x+(btn.w/2) - totalLen/2;
    if(startX<0){
        startX=0;
    }
    SDL_FRect dstFrect={
        .x=startX,
        .y=btn.y+btn.h+5,
        .w=textWidth,
        .h=textWidth,
    };
    if(i%2==1){
        dstFrect.y+=dstFrect.h;
    }
    renderText(renderer,&CharSelectFrects[0],IndexArray,strsize,&dstFrect);
    SDL_free(IndexArray);
    }
    }
    drawColor(renderer,grey);
}
void renderEnemyBtns(SDL_Renderer *renderer){
    SDL_FRect CharSelectFrects[41];
        for (int i = 0;i<40;i++){
            //SDL_Log("aaaaa");
        int yPadding=8;
        int xPadding=(i*8)+264 + i;
        //+9
        if(i>15&&i<32){
            yPadding+=9;
            xPadding-=(16*8)+16;
        }else if(i>31){
            yPadding+=18;
            xPadding-=(32*8)+32;
        }
        CharSelectFrects[i].x=(float)xPadding;
        CharSelectFrects[i].y=(float)yPadding;
        CharSelectFrects[i].w=8;
        CharSelectFrects[i].h=8;
    } 

for(int i=editorState.enemyOffset;i<editorState.enemyOffset+NUM_BTNS;i++){
    if(i>=ENEMYEND){
        break;
    }

    Button btn = editorState.enemyButtons[i];
    Enemy enemy = pEnemyStructArray[btn.id];
    getEnemyMulti(i,&enemy);//if enemy is multi change enemy
    enemy.x=btn.btnFrect.x;
    enemy.y=btn.btnFrect.y;
    enemy.w=btn.btnFrect.w;
    enemy.h=btn.btnFrect.h;
    renderEnemy(renderer,enemy.id,&enemy);
    SDL_RenderRect(renderer,&btn.btnFrect);
    //SDL_RenderTexture(renderer,texture,&selectFrect,&btn.btnFrect);
    size_t strsize = strlen(enemyDescriptor[i]);
    int *IndexArray=SDL_malloc((strsize+1)*sizeof(int));
    stringToSelectFrectIndexes(IndexArray,enemyDescriptor[i],strsize);
    float xScaleFactor= editorState.gameRect.w / width;

    float textWidth=3*xScaleFactor;//need to keep size consistent
    float totalLen = (textWidth)*strsize;
    float startX=btn.btnFrect.x+(btn.btnFrect.w/2) - totalLen/2;
    if(startX<0){
        startX=0;
    }
    SDL_FRect dstFrect={
        .x=startX,
        .y=btn.btnFrect.y+btn.btnFrect.h,
        .w=textWidth,
        .h=textWidth,
    };
        //dstFrect.y+=dstFrect.h;
    renderText(renderer,&CharSelectFrects[0],IndexArray,strsize,&dstFrect);
    }
}
void renderEditor(SDL_Renderer *renderer,SDL_Texture *windowTexture){
       SDL_Color grey ={
        .r=50,
        .g=50,
        .b=50,
        .a=255,
    };
    drawColor(renderer,grey);
//(editorState.current_w-editorState.gameRect.w)-editorState.gameRect.x
    SDL_RenderRect(renderer,&sideBar);
    SDL_RenderFillRect(renderer,&sideBar);
    drawColor(renderer,greenColor);
if(editorState.mode==EDITOR_TILEMODE){
    renderTileBtns(renderer);
}else if(editorState.mode==EDITOR_ENEMYMODE){
    renderEnemyBtns(renderer);
}
}
void makeTileBtns(){
    if(sideBar.w>(2*editorState.current_h/15)+20){
        for(int i=editorState.btnOffset;i<editorState.btnOffset+NUM_BTNS;i++){
        if(i>=LEVELTILE_MAX){//if you want the game to freak out make it just a greater than
            break;
        }
        //stagger
        if(i%2==0){
        SDL_FRect btn={
            .h=(editorState.current_h/5)/3,
            .w=(editorState.current_h/5)/3,
            .x=0,
            .y=(((editorState.current_h/15))*((i)-editorState.btnOffset)),
        };
        editorState.allButtons[i].id=i;
        editorState.allButtons[i].btnFrect=btn;
        }else{
            SDL_FRect btn={
            .h=(editorState.current_h/5)/3,
            .w=(editorState.current_h/5)/3,
            .x=10*(sideBar.w/100)+(editorState.current_h/5)/3,
            .y=(((editorState.current_h/15))*((i-1)-editorState.btnOffset)),
        };
        editorState.allButtons[i].id=i;
        editorState.allButtons[i].btnFrect=btn;
        }
    }
    sideBar.x=0;
    sideBar.y=0;
    return;
    }
    for(int i=editorState.btnOffset;i<editorState.btnOffset+NUM_BTNS;i++){
        if(i>=LEVELTILE_MAX){//if you want the game to freak out make it just a greater than
            break;
        }
        SDL_FRect btn={
            .h=(editorState.current_h/5)/3,
            .w=(editorState.current_h/5)/3,
            .x=0,
            .y=(((editorState.current_h/15))*((i)-editorState.btnOffset)),
        };
        editorState.allButtons[i].id=i;
        editorState.allButtons[i].btnFrect=btn;
    }
    //    SDL_RenderRect(renderer,&btn);
    //SDL_RenderTexture(renderer,blockTexture,&selectFrect,&btn);
        sideBar.x=0;
    sideBar.y=0;
}
void makeEnemyBtns(){
    for(int i=editorState.enemyOffset;i<editorState.enemyOffset+NUM_BTNS;i++){
        if(i>=ENEMYEND){//if you want the game to freak out make it just a greater than
            break;
        }
        float xScaleFactor= editorState.gameRect.w / width;
        float yScaleFactor= editorState.gameRect.h / height;
        //if(){

        //}
        Enemy enemy = pEnemyStructArray[i];
        getEnemyMulti(i,&enemy);//should only change to enemy if its a multi
        
        SDL_FRect btn={
            .h=enemy.h*yScaleFactor,//(editorState.current_h/5)/3,
            .w=enemy.w*xScaleFactor,//(editorState.current_h/5)/3,
            .x=0,
            .y=32*yScaleFactor*(i-editorState.enemyOffset-GOOMBA),//24 -GOOMBA because its the first enemy you can put in enemy map
        };
        editorState.enemyButtons[i].id=i;
        editorState.enemyButtons[i].btnFrect=btn;
    }
    //    SDL_RenderRect(renderer,&btn);
    //SDL_RenderTexture(renderer,blockTexture,&selectFrect,&btn);
        sideBar.x=0;
    sideBar.y=0;

}
void makeButtons(){
    if(editorState.mode==EDITOR_TILEMODE){
        makeTileBtns();
    }else if(editorState.mode==EDITOR_ENEMYMODE){
        makeEnemyBtns();
    }
}
void makeMouseStruct(){
    SDL_PumpEvents();
    SDL_MouseButtonFlags mouseBtns;
    mouseBtns = SDL_GetMouseState(&mouseState.x,&mouseState.y);
    if(mouseBtns & SDL_BUTTON_MASK(SDL_BUTTON_LEFT)){
        SDL_Log("left mouse");
        mouseState.lMouseBtn=true;
    }else{
        mouseState.lMouseBtn=false;
    }
    if(mouseBtns & SDL_BUTTON_MASK(SDL_BUTTON_RIGHT)){
        SDL_Log("right mouse"); 
        mouseState.rMouseBtn=true;
    }else{
        mouseState.rMouseBtn=false;
    }
    if(mouseBtns & SDL_BUTTON_MASK(SDL_BUTTON_MIDDLE)){
        SDL_Log("middle mouse");
        mouseState.mMouseBtn=true;
    }else{
        mouseState.mMouseBtn=false;
    }
}
void tileSelect(SDL_Renderer *renderer,int tileX,int tileY,float xScaleFactor,float yScaleFactor){

    //SDL_Log("hovered Block Id: %d",tileMap[tileY][tileX+mapOffSet].tile_type);
    SDL_FRect hoveredTile={
        .x=(((tileX<<4)-(int)RcameraPos%16)*xScaleFactor)+editorState.gameRect.x,//scale it up then offset it right
        .y=(((tileY)<<4)*yScaleFactor)+editorState.gameRect.y,
        .w=16*xScaleFactor,//scale up no longer renders in the texture
        .h=16*yScaleFactor,//unscale
    };
    SDL_FRect selectFrect = pLevelTiles[editorState.selectedBlock].tile_frect;
        if(gameState.specialPallete&&pLevelTiles[editorState.selectedBlock].tile_Pallete==TILE_PIPES){
        switch(gameState.specialPallete){
            case MUSHROOM_SPECIAL:
            selectFrect.y+=168;
            break;
            case SNOW_SPECIAL:
            selectFrect.y+=168;
            selectFrect.x+=164;
            break;
        }
        }else{
            selectFrect = getBlockFrect(pLevelTiles[editorState.selectedBlock].tile_frect,pLevelTiles[editorState.selectedBlock].tile_Pallete);
        }
    SDL_SetTextureAlphaMod(blockTexture, 128);
    SDL_RenderTexture(renderer,blockTexture,&selectFrect,&hoveredTile);
    SDL_SetTextureAlphaMod(blockTexture, 255);
    drawColor(renderer,greenColor);
    SDL_RenderRect(renderer,&hoveredTile);
    //SDL_RenderFillRect(renderer,&hoveredTile);
    if(mouseState.lMouseBtn){
        if(tileMap[tileY][tileX+mapOffSet].tile_type!=editorState.selectedBlock){
        tileMap[tileY][tileX+mapOffSet] = pLevelTiles[editorState.selectedBlock];
        }
    }else if(mouseState.rMouseBtn){
        if(tileMap[tileY][tileX+mapOffSet].tile_type!=editorState.selectedBlock){
        editorState.selectedBlock = tileMap[tileY][tileX+mapOffSet].tile_type;
        }
    }
    //SDL_RenderFillRect(renderer,&hoveredTile);
    //SDL_Log("tile hovered:x %d,y %d",((int)gameMouseX+((int)RcameraPos%16)) >>4,(int)gameMouseY>>4);
    //SDL_RenderRect();
}
void enemySelect(SDL_Renderer *renderer,int tileX,int tileY,float xScaleFactor,float yScaleFactor){

    SDL_Texture *texture=enemyTexture;
    if(editorState.selectedEnemy>PLATFORMSTART&&editorState.selectedEnemy<PLATFORMEND){
        texture=spriteTexture;
    }
    SDL_FRect hoveredTile={
        .x=(((tileX<<4)-(int)RcameraPos%16)*xScaleFactor)+editorState.gameRect.x,//scale it up then offset it right
        .y=(((tileY)<<4)*yScaleFactor)+editorState.gameRect.y,
        .w=16*xScaleFactor,//scale up no longer renders in the texture
        .h=16*yScaleFactor,//unscale
    };
    Enemy enemy=pEnemyStructArray[editorState.selectedEnemy];

    int amount = getEnemyMulti(editorState.selectedEnemy,&enemy);
    SDL_FRect destFrect;
    destFrect.h=enemy.h*yScaleFactor;
    destFrect.w=enemy.w*xScaleFactor;
    destFrect.x=((enemy.x)*xScaleFactor)+hoveredTile.x;
    destFrect.y=((enemy.y)*yScaleFactor)+hoveredTile.y;

    SDL_SetTextureAlphaMod(texture, 128);
        if(enemy.id==SCALEPLATFORM){
            enemy.y=tileY<<4;//so the drawing works
        for(int i=0/*(int)(platform->y)%16*/; i<14; i++){
            if(tileMap[i][tileX+mapOffSet].tile_type==PULLEYLEFT||tileMap[i][tileX+mapOffSet].tile_type==PULLEYRIGHT){
                int maxY=i*16+16;
                SDL_FRect pulleyLine;
                int xStart = ((tileX+mapOffSet)*16);
                pulleyLine.x=(xStart-RcameraPos)*xScaleFactor;
                pulleyLine.w=16*xScaleFactor;
                pulleyLine.y=maxY*yScaleFactor;//(yIndex*16)+16;
                pulleyLine.h=((enemy.y)-(maxY))*yScaleFactor;
                SDL_FRect pulleySelect;
                pulleySelect = getBlockFrect(pLevelTiles[PULLEYROPE].tile_frect,pLevelTiles[PULLEYROPE].tile_Pallete);
                SDL_SetTextureAlphaMod(blockTexture, 128);
                SDL_RenderTexture(renderer,blockTexture,&pulleySelect,&pulleyLine);
                SDL_SetTextureAlphaMod(blockTexture, 255);
                break;
            }
        }
    }
    if(amount){
        enemy.x=destFrect.x;
        enemy.y=destFrect.y;
        enemy.w=destFrect.w;
        enemy.h=destFrect.h;
        renderFrenzy(renderer,&enemy,amount,24*xScaleFactor);
    }else{
        enemy.x=destFrect.x;
        enemy.y=destFrect.y;
        enemy.w=destFrect.w;
        enemy.h=destFrect.h;
        renderEnemy(renderer,enemy.id,&enemy);
    }
    SDL_SetTextureAlphaMod(texture, 255);
    drawColor(renderer,greenColor);
    SDL_RenderRect(renderer,&hoveredTile);
    //SDL_RenderFillRect(renderer,&hoveredTile);
    if(mouseState.lMouseBtn){
        if(enemyMap[tileY][tileX+mapOffSet]!=editorState.selectedEnemy){
        enemyMap[tileY][tileX+mapOffSet] = editorState.selectedEnemy;//no need for the struct cause enemy map is just Uint8 array of pointers and it breaks platforms
        }
    }else if(mouseState.rMouseBtn){
        if(enemyMap[tileY][tileX+mapOffSet]!=editorState.selectedEnemy){
        editorState.selectedEnemy = enemyMap[tileY][tileX+mapOffSet];
        }
    }
    
    //SDL_RenderFillRect(renderer,&hoveredTile);
    //SDL_Log("tile hovered:x %d,y %d",((int)gameMouseX+((int)RcameraPos%16)) >>4,(int)gameMouseY>>4);
    //SDL_RenderRect();
}
void selectBox(SDL_Renderer *renderer){
    float xScaleFactor= editorState.gameRect.w / width;
    float yScaleFactor= editorState.gameRect.h / height;
    float gameMouseX = mouseState.x-editorState.gameRect.x;
    float gameMouseY = mouseState.y-editorState.gameRect.y;

    gameMouseX/=xScaleFactor;//scale big thing to <256
    gameMouseY/=yScaleFactor;//to <240

    //SDL_Log("game mx:%f,game my:%f",gameMouseX,gameMouseY);
    //width,height;
   // SDL_Log("scale x:%f,scale y:%f",xScaleFactor,yScaleFactor);
    //((int)RcameraPos%16)

    int tileX=((int)gameMouseX+((int)RcameraPos%16)) >>4;
    int tileY=(int)gameMouseY>>4;
    if(tileX<0||tileX>15||tileY>14||tileY<0){

        return;
    }
    if(editorState.mode==EDITOR_TILEMODE){
        tileSelect(renderer,tileX,tileY,xScaleFactor,yScaleFactor);
    }else if(editorState.mode==EDITOR_ENEMYMODE){
        enemySelect(renderer,tileX,tileY,xScaleFactor,yScaleFactor);
    }
}
void scaleSideBar(){
   // sideBar
       sideBar.w=editorState.current_w/5;
       sideBar.h=editorState.current_h;
       sideBar.x=0;
       sideBar.y=0;
}

void sideBarSelect(){
if(editorState.mode==EDITOR_TILEMODE){
    if(mouseState.lMouseBtn||mouseState.rMouseBtn){
        for(int i = editorState.btnOffset;i<editorState.btnOffset+NUM_BTNS;i++){
            SDL_FRect btn = editorState.allButtons[i].btnFrect;
            if(mouseState.y>btn.y&&mouseState.y<btn.y+btn.h){
                if(mouseState.x>btn.x&&mouseState.x<btn.w+btn.x){
                    editorState.selectedBlock = i;
                }
            }
        }
    }
}else if(editorState.mode==EDITOR_ENEMYMODE){
        if(mouseState.lMouseBtn||mouseState.rMouseBtn){
        for(int i = editorState.enemyOffset;i<editorState.enemyOffset+NUM_BTNS;i++){
            SDL_FRect btn = editorState.enemyButtons[i].btnFrect;
            if(mouseState.y>btn.y&&mouseState.y<btn.y+btn.h){
                if(mouseState.x>btn.x&&mouseState.x<btn.w+btn.x){
                    editorState.selectedEnemy = i;
                }
            }
        }
    }
}
}
void endLevelEditor(){
    if(editorState.levelPath!=NULL){
    SDL_free(editorState.levelPath);
    editorState.levelPath=NULL;
    }
    if(tileDescriptor!=NULL){
        for(int i = 0;i<LEVELTILE_MAX+1;i++){
            if(tileDescriptor[i]!=NULL){
                SDL_free(tileDescriptor[i]);
            }
        }
        SDL_free(tileDescriptor);
    }
        if(enemyDescriptor!=NULL){
        for(int i = 0;i<ENEMYEND+1;i++){
            if(enemyDescriptor[i]!=NULL){
                SDL_free(enemyDescriptor[i]);
            }
        }
        SDL_free(enemyDescriptor);
    }
}
void runLevelEditor(SDL_Renderer *renderer, SDL_Window *window,const bool *keyboardState,SDL_Texture *windowTexture){
editorState.gameRect = renderLevelTexture(renderer,windowTexture);
    //SDL_FRect gameRect;
    //SDL_GetRenderLogicalPresentationRect(renderer, &gameRect);
//editorState.gameRect = gameRect;
//setUpEditorRenderer(renderer);
SDL_GetRenderOutputSize(renderer, &editorState.current_w, &editorState.current_h);
scaleSideBar();
static bool ctrlSHeld=false;
if(keyboardState[SDL_SCANCODE_LCTRL]&&keyboardState[SDL_SCANCODE_S]){
    if(ctrlSHeld==true){
        SDL_Log("held");
        goto skip;
    }
    ctrlSHeld=true;
    if(editorState.levelPath!=NULL){
    mapToLevelData(editorState.levelPath);
    }
goto skip;
}else{
    ctrlSHeld=false;
}
    int moveSpeed=1.5;
    if(keyboardState[SDL_SCANCODE_LSHIFT]){
        moveSpeed=3;
    }
    if(keyboardState[SDL_SCANCODE_A]){
        cameraPos-=moveSpeed;
        RcameraPos=SDL_floor(cameraPos);
    }else if(keyboardState[SDL_SCANCODE_D]){
        cameraPos+=moveSpeed;
        RcameraPos=SDL_floor(cameraPos);
    }
    if(keyboardState[SDL_SCANCODE_DOWN]){//i know up is down again
        if(editorState.btnOffset<LEVELTILE_MAX&&editorState.mode==EDITOR_TILEMODE){
            editorState.btnOffset++;
            
        }else if(editorState.mode==EDITOR_ENEMYMODE&&editorState.enemyOffset<ENEMYEND){
        editorState.enemyOffset++;
        }
    }else if(keyboardState[SDL_SCANCODE_UP]){
        if(editorState.btnOffset>0&&editorState.mode==EDITOR_TILEMODE){
            editorState.btnOffset--;
        }else if(editorState.enemyOffset>0&&editorState.mode==EDITOR_ENEMYMODE){
            editorState.enemyOffset--;
        }

    }
    static bool ePress=0;
    if(keyboardState[SDL_SCANCODE_E]){
        if(!ePress){
        ePress=true;
        editorState.mode=!editorState.mode;//should flip 0 to 1 1 to 0
        }
    }else{
        ePress=false;
    }
    if(editorState.mode==EDITOR_TILEMODE&&mouseState.scrlWheel&&editorState.btnOffset-mouseState.scrlWheel>=0&&editorState.btnOffset-mouseState.scrlWheel<LEVELTILE_MAX){//the negatives are because up is down
        editorState.btnOffset-=mouseState.scrlWheel;
    }else if(editorState.mode==EDITOR_ENEMYMODE&&mouseState.scrlWheel&&editorState.enemyOffset-mouseState.scrlWheel>=0&&editorState.enemyOffset-mouseState.scrlWheel<ENEMYEND){
        editorState.enemyOffset-=mouseState.scrlWheel;
    }
    //SDL_Log("selected enemy %d",editorState.selectedEnemy);
    makeMouseStruct();
    updateMapOffSet();
    updateFlashState();
    makeButtons();
    //SDL_Log("mx: %f, my: %f, rMbtn: %d, mMbtn: %d,lMbtn: %d",mouseState.x,mouseState.y,mouseState.rMouseBtn,mouseState.mMouseBtn,mouseState.lMouseBtn);
    if(mouseState.x>sideBar.x&&mouseState.x<sideBar.x+sideBar.w){
        //SDL_Log("sidebar");
        sideBarSelect();
    }
    else if(mouseState.x>editorState.gameRect.x&&mouseState.x<editorState.gameRect.x+editorState.gameRect.w){
        if(mouseState.y>editorState.gameRect.y&&mouseState.y<editorState.gameRect.y+editorState.gameRect.h){
            //SDL_Log("mouse over level");
            selectBox(renderer);
        }
    }
    //SDL_Log("%f,%f,%f,%f",gameRect.h,gameRect.w,gameRect.x,gameRect.y);
    skip:
    setUpEditorRenderer(renderer);
    renderEditor(renderer,windowTexture);
    //setUpEditorRenderer(renderer);



    //revertToGameRenderer(renderer,windowTexture);
}