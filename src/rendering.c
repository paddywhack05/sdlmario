#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "../include/game.h"
#include"../include/constants.h"
#include "../include/animation.h"
#include"../include/level.h"
#include"../include/camera.h"
#include"../include/ui.h"
#include "../include/renderSprites.h"
#include "../include/textures.h"
#include "../include/enemy.h"
#include "../include/mario.h"
//const int width = 256;
//const int height = 240;

SDL_FRect FRectToFlooredFRect(SDL_FRect Frect){
    SDL_FRect returnFRect={
        .x=SDL_floor(Frect.x),
        .y=SDL_floor(Frect.y),
        .w=SDL_floor(Frect.w),
        .h=SDL_floor(Frect.h),
    };
    return returnFRect;
}
bool drawColor(SDL_Renderer *renderer,SDL_Color color){
    return SDL_SetRenderDrawColor(renderer,color.r,color.g,color.b,color.a);
}
void initRenderer(SDL_Renderer *renderer){
    //SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    //SDL_SetRenderVSync(renderer, 1); 
    //const char*path=SDL_GetBasePath();
    //path = SDL_GetBasePath();
    //tile_map = tileMap;
    SDL_Log("path is %s",SDL_GetBasePath());
    initTextures(renderer);
    initTextFrects();
}
void endRenderer(SDL_Renderer *renderer){
    (void)renderer;//for -w
    SDL_DestroyTexture(marioTexture);
    SDL_DestroyTexture(blockTexture);
}
SDL_FRect getBlockFrect(SDL_FRect tile_frect,int tile_Pallete){
    SDL_FRect selectFrect=tile_frect;
        switch (tile_Pallete)
        {
        case TILE_PIPES:
            if(gameState.levelPallete==UNDERWORLD){
                selectFrect.x+=164;
            }
            if(gameState.levelPallete==CASTLE){
                selectFrect.y+=84;
            }
            if(gameState.levelPallete==UNDERWATER){
                selectFrect.x+=164;
                selectFrect.y+=84;
            }
            break;
        case TILE_GROUND:
            if(gameState.levelPallete==UNDERWORLD){
                selectFrect.x+=147;
            }
            if(gameState.levelPallete==CASTLE){
                selectFrect.y+=84;
            }
            if(gameState.levelPallete==UNDERWATER){
                selectFrect.x+=147;
                selectFrect.y+=84;
            }
            break;
        case TILE_WATER:
            selectFrect.x+=96*gameState.levelPallete;
            break;
        case TILE_COINS:
            selectFrect.x+=96*gameState.worldType;
            /* code */
            break;
        default:
            break;
        }
        //Underworld x+147
        //castle y+84
        //underwater x+147  y+84
return selectFrect;
}
SDL_FRect getMarioSprite(Player mario){
    //int offsetX=0;
    //int offsetY=0;
    SDL_FRect marioSprite;
    if(!mario.isBig){
        //48 diff except for first small mario
        //if(mario.pallete==mario)
        marioSprite.y=32*(mario.pallete+1)+(16*mario.pallete);
        marioSprite.x=80;
        marioSprite.w=16;
        marioSprite.h=16;
        switch (mario.animationState)
        {
        case IDLE:

        break;
        case RUN1:
        //offsetX=-1;
        break;
        case RUN2:
        //    offsetX=2;
        break;
        case RUN3:
        //    offsetX=2;
        break;
        case SLOWING:
        //    offsetX=1;
        break;
        case JUMPING:
        //offsetX=3;
        break;
        case DIENG:
       // offsetX=7;
        break;
        }
        marioSprite.x = marioSprite.x+(marioSprite.w*mario.animationState);
        //if(mario.animationState>3){
        //    marioSprite.y = marioSprite.y-1;        
        //}
        return marioSprite;
    }else{
        marioSprite.x=80;
        marioSprite.y=32*(mario.pallete)+(16*mario.pallete);
        marioSprite.w=16;
        marioSprite.h=32;
        switch (mario.animationState)
        {
        case IDLE:

        break;
        case JUMPING:

        break;
        case RUN1:

        break;
        case RUN2:

        break;
        case RUN3:

        break;
        case SLOWING:

        break;
        case CROUCHED:

        break;
        case THROWING:

        break;
        }
        marioSprite.x = marioSprite.x+(marioSprite.w*mario.animationState);
        int throwing=getThrowTime();
        //SDL_Log("%d throw time",throwing);
        if(throwing){
            //if(mario.animationState==IDLE){
            //    marioSprite.x+=16;
            //}
            if(mario.animationState!=CROUCHED){
               // SDL_Log("got through");
                
                marioSprite.x+=256;
                if(mario.animationState==JUMPING){
                    //SDL_Log("got through further");
                    marioSprite.x=336;
                }
            }
        }
        //if(mario.animationState>3){
        //    marioSprite.y = marioSprite.y-1;        
        //}
        return marioSprite;
    }
    /*if(mario.grounded==false){
        marioSprite->x = marioSprite->x+(baseMarioSprite.w*mario.animationState)+3;//+84;
        marioSprite->y = marioSprite->y-1;
    }*/
}
SDL_FRect blockSourceRect={
    .h=16,
    .w=16,
    .x=0,
    .y=16,
};
void renderMarioSprite(SDL_Renderer *renderer,Player mario){
    
    mario.x=SDL_floor(mario.x);
    mario.y=SDL_floor(mario.y);
    SDL_FRect mario_hitboxF;
    mario_hitboxF.w = mario.w; 
    mario_hitboxF.h = mario.h; 
    mario_hitboxF.x = mario.x;
    mario_hitboxF.y = mario.y;

    //mario_hitboxF = FRectToFlooredFRect(mario_hitboxF);
    makeMarioHitbox(&mario);
    mario.marioEnemyHitbox = FRectToFlooredFRect(mario.marioEnemyHitbox);
        drawColor(renderer,marioColor);

    SDL_FRect marioSprite=getMarioSprite(mario);
    SDL_FPoint center={
        .x=0.0,
        .y=0.0,
    };
    bool marioMirror = mario.mirrored;
    if(!(mario.invincible%2)){
        //if(mario.animationState==SLOWING){
        //    marioMirror = !marioMirror;
        //}
    SDL_RenderTextureRotated(renderer,marioTexture,&marioSprite,&mario_hitboxF,0.0,&center,(SDL_FlipMode)marioMirror);
    }
    //SDL_RenderTextureRotated(renderer,marioTexture,&marioSprite,&mario_hitboxF,0.0,&center,(SDL_FlipMode)mario.mirrored);
    drawColor(renderer,greenColor);
    //SDL_RenderRect(renderer,&mario.marioEnemyHitbox);
        drawColor(renderer,marioColor);
    //SDL_RenderRect(renderer,&mario_hitboxF);
        drawColor(renderer,greenColor);
        
        SDL_FPoint pointArray[7];
        int pointArrSize = getMarioPoints(&mario,pointArray);
        for(int i = 0;i<pointArrSize;i++){
            SDL_RenderPoint(renderer,pointArray[i].x,pointArray[i].y);
        }
}
void renderTileMap(SDL_Renderer *renderer){
            int tilediff=(int)RcameraPos%16;
    for(int i = 0;i<15;i++){
        for(int j = 0;j<18;j++){
/*            SDL_FRect grid={
                .x=j*16,
                .y=i*16,
                .w=16,
                .h=16,
            };
            SDL_RenderRect(renderer,&grid);*/
            if(tileMap[i][j+mapOffSet].tile_type==NONE){
                continue;
            }
            //SDL_FRect tile_f;
            SDL_FRect selectFrect = tileMap[i][j+mapOffSet].tile_frect;
            //tileMap[i][j+mapOffSet].tile_Pallete
            if(gameState.specialPallete&&tileMap[i][j+mapOffSet].tile_Pallete==TILE_PIPES){
                switch(gameState.specialPallete){
                    case MUSHROOM_SPECIAL:
                    selectFrect.y+=168;
                    break;
                    case SNOW_SPECIAL:
                    selectFrect.y+=168;
                    selectFrect.x+=164;
                    break;
                }
            }
            else if(gameState.levelPallete){
                selectFrect=getBlockFrect(tileMap[i][j+mapOffSet].tile_frect,tileMap[i][j+mapOffSet].tile_Pallete);
            }
            if(tileMap[i][j+mapOffSet].tile_type==COIN||tileMap[i][j+mapOffSet].tile_type==QUESTIONBLOCK||tileMap[i][j+mapOffSet].tile_type==COINQUESTIONBLOCK||tileMap[i][j+mapOffSet].tile_type==POWERQUESTIONBLOCK||tileMap[i][j+mapOffSet].tile_type==STARQUESTIONBLOCK){
                selectFrect.x+=getFlashOffset();
            }
            SDL_FRect tile_f={
                .w=16,
                .h=16,
                .x=(j*16)-tilediff,//SDL_fmod(cameraPos,16.0),
                .y=i*16,
            };
            //SDL_RectToFRect(&tile,&tile_f);
            //SDL_RenderRect(renderer,&tile_f);
            SDL_RenderTexture(renderer,blockTexture,&selectFrect,&tile_f);
            //SDL_RenderRect(renderer,&tile_f);
        }
    }
}
void renderGame(SDL_Renderer *renderer,Player mario,SDL_Texture *windowTexture){

    SDL_FRect bg_frect={
        .w=width,
        .h=height,
        .x=0,
        .y=0,
    };
    //SDL_RenderPoint();
    drawColor(renderer,gameState.backgroundColor);
    SDL_RenderFillRect(renderer,&bg_frect);
    drawColor(renderer,tileColor);
    //updateMapOffSet();
    //render meta tiles
    
        //double tilediff=SDL_floor(SDL_fmod(cameraPos,16.0));

    RenderSprites(renderer,BACKGROUND);
    renderTileMap(renderer);
    RenderSprites(renderer,FOREGROUND);
    renderFireBalls(renderer);
    renderMarioSprite(renderer,mario);
    
    
    //no green border
    drawColor(renderer,tileColor);
    renderUI(renderer,&mario);
    if(gameState.inMenu){
    renderSelectUi(renderer);
    }

    //finish up
    SDL_SetRenderTarget(renderer,NULL);
    SDL_RenderClear(renderer);
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(renderer, 1); 
    SDL_RenderTexture(renderer,windowTexture,NULL,NULL);


}
void renderLevelEditor(SDL_Renderer *renderer){
    SDL_FRect bg_frect={
        .w=width,
        .h=height,
        .x=0,
        .y=0,
    };
    //SDL_RenderPoint();
    drawColor(renderer,tileColor);
    SDL_RenderFillRect(renderer,&bg_frect);
    renderWipText(renderer);
}