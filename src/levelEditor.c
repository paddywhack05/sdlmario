#include "../include/levelEditor.h"
#include "../include/rendering.h"
#include "../include/constants.h"
#include "../include/camera.h"
#include "../include/level.h"
#include <SDL3/SDL.h>
EditorState editorState;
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
    editorState.selectedBlock=-1;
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
    SDL_SetRenderTarget(renderer,NULL);
    SDL_RenderClear(renderer);
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(renderer, 1); 
    SDL_RenderTexture(renderer,windowTexture,NULL,NULL);
    SDL_FRect gameRect;//where the tile map is rendered
    SDL_GetRenderLogicalPresentationRect(renderer, &gameRect);
    return gameRect;
}

void renderEditor(SDL_Renderer *renderer,SDL_Texture *windowTexture){
    setUpEditorRenderer(renderer);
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

void runLevelEditor(SDL_Renderer *renderer, SDL_Window *window,const bool *keyboardState,SDL_Texture *windowTexture){
editorState.gameRect = renderLevelTexture(renderer,windowTexture);
SDL_GetRenderOutputSize(renderer, &editorState.current_w, &editorState.current_h);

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
    updateMapOffSet();
    //SDL_Log("%f,%f,%f,%f",gameRect.h,gameRect.w,gameRect.x,gameRect.y);
    renderEditor(renderer,windowTexture);
    //setUpEditorRenderer(renderer);



    //revertToGameRenderer(renderer,windowTexture);
}