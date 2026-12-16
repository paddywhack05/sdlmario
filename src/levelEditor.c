#include "../include/levelEditor.h"
#include "../include/rendering.h"
#include "../include/constants.h"
#include "../include/camera.h"
#include "../include/level.h"
#include "../include/tiles.h"
#include "../include/animation.h"
#include <SDL3/SDL.h>
EditorState editorState;
MouseState mouseState;
void setUpEditorRenderer(SDL_Renderer *renderer){
    SDL_SetRenderLogicalPresentation(renderer,EDITOR_w,EDITOR_h,SDL_LOGICAL_PRESENTATION_DISABLED);
    
}
void initLevelEditor(SDL_Renderer *renderer){
    memset(&editorState.allButtons[0],0,sizeof(Button) * LEVELTILE_MAX);
    for(int i = 0;i<LEVELTILE_MAX;i++){
        editorState.allButtons[i].id=i;
    }

    SDL_GetRenderOutputSize(renderer, &editorState.current_w, &editorState.current_h);
    editorState.worldType=gameState.worldType;
    editorState.levelPallete=gameState.levelPallete;
    editorState.specialPallete=gameState.specialPallete;
    editorState.selectedBlock=0;
}

void renderLevelTexture(SDL_Renderer *renderer,SDL_Texture *windowTexture){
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
    SDL_SetRenderTarget(renderer,NULL);
    SDL_RenderClear(renderer);
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(renderer, 1); 
    SDL_RenderTexture(renderer,windowTexture,NULL,NULL);
    //SDL_FRect gameRect;//where the tile map is rendered
    //SDL_GetRenderLogicalPresentationRect(renderer, &gameRect);
    //return gameRect;
}

void renderEditor(SDL_Renderer *renderer,SDL_Texture *windowTexture){
    drawColor(renderer,greenColor);
    SDL_FRect tst={
        .w=(editorState.current_w-editorState.gameRect.w)-editorState.gameRect.x,
        .h=editorState.current_h,
        .x=0,
        .y=0,
    };
    SDL_RenderRect(renderer,&tst);
    SDL_RenderFillRect(renderer,&tst);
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

void selectBox(SDL_Renderer *renderer){
    float xScaleFactor= editorState.gameRect.w / width;
    float yScaleFactor=editorState.gameRect.h / height;
    float gameMouseX = mouseState.x - editorState.gameRect.x;
    float gameMouseY = mouseState.y - editorState.gameRect.y;

    gameMouseX/=xScaleFactor;
    gameMouseY/=yScaleFactor;

    SDL_Log("game mx:%f,game my:%f",gameMouseX,gameMouseY);
    //width,height;
    SDL_Log("scale x:%f,scale y:%f",xScaleFactor,yScaleFactor);
    //((int)RcameraPos%16)

    int tileX=((int)gameMouseX+((int)RcameraPos%16)) >>4;
    int tileY=(int)gameMouseY>>4;
    SDL_Log("hovered Block Id: %d",tileMap[tileY][tileX+mapOffSet].tile_type);
    SDL_FRect hoveredTile={
        .x=((tileX)<<4)-(int)RcameraPos%16,
        .y=(tileY)<<4,
        .w=16,
        .h=16,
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
    SDL_RenderRect(renderer,&hoveredTile);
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

void runLevelEditor(SDL_Renderer *renderer, SDL_Window *window,const bool *keyboardState,SDL_Texture *windowTexture){
renderLevelTexture(renderer,windowTexture);
    SDL_FRect gameRect;
    SDL_GetRenderLogicalPresentationRect(renderer, &gameRect);
editorState.gameRect = gameRect;
//setUpEditorRenderer(renderer);
SDL_GetRenderOutputSize(renderer, &editorState.current_w, &editorState.current_h);
static bool ctrlSHeld=false;
if(keyboardState[SDL_SCANCODE_LCTRL]&&keyboardState[SDL_SCANCODE_S]){
    if(ctrlSHeld==true){
        SDL_Log("held");
        goto skip;
    }
    ctrlSHeld=true;
    char *levelPath = SDL_malloc(1024);
    SDL_snprintf(levelPath,1024,"%slevels/editorExample.txt",SDL_GetBasePath());
    mapToLevelData(levelPath);
    SDL_free(levelPath);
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
    makeMouseStruct();

    updateMapOffSet();
    updateFlashState();
    SDL_Log("mx: %f, my: %f, rMbtn: %d, mMbtn: %d,lMbtn: %d",mouseState.x,mouseState.y,mouseState.rMouseBtn,mouseState.mMouseBtn,mouseState.lMouseBtn);
    if(mouseState.x>editorState.gameRect.x&&mouseState.x<editorState.gameRect.x+editorState.gameRect.w){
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