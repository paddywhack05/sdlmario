#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include"../include/game.h"
#include"../include/animation.h"
#include"../include/level.h"
#include"../include/camera.h"
#include"../include/rendering.h"
#include "../include/renderSprites.h"
#include "../include/textures.h"
#include "../include/enemy.h"

void RenderSprites(SDL_Renderer *renderer,int layer){
    if(gameState.currentEnemyIndex>0){
        for(int i = 0; i<gameState.currentEnemyIndex;i++){
            if(gameState.enemyList[i].layer!=layer) continue;
            SDL_Texture *texture = enemyTexture;
            if(gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==FIREFLOWER){
                texture = spriteTexture;
            }
            SDL_FRect hitbox = gameState.enemyList[i].hitBox;
            hitbox.x-=RcameraPos;
            SDL_FRect destFrect;
            destFrect.h=(float)gameState.enemyList[i].h;
            destFrect.w=(float)gameState.enemyList[i].w;
            destFrect.x=(float)(gameState.enemyList[i].x)-RcameraPos;
            destFrect.y=(float)(gameState.enemyList[i].y);
            destFrect=FRectToFlooredFRect(destFrect);
            float angle=0;
            SDL_FPoint center={
                .x=0.0,
                .y=0.0,
            };
            if(gameState.enemyList[i].rotState==ROT_FLIPPED){
                center.x=gameState.enemyList[i].w/2;
                center.y=gameState.enemyList[i].h/2;
                angle=180;
            }//108
            SDL_FRect selectFrect = gameState.enemyList[i].selectFrect;
            if(texture==enemyTexture){
                switch (gameState.enemyList[i].id)
                {
                    
                case GREENKOOPA:
                    //same as piranha
                case PIRANHAPLANT:
                    if(gameState.levelPallete==CASTLE||gameState.levelPallete==UNDERWORLD){
                        selectFrect.y+=32*UNDERWORLD;
                    }else{
                        goto default_case;
                    }
                    break;  
                case REDKOOPA:
                    selectFrect.y+=32*CASTLE;
                    break;    
                case HAMMERBRO:
                    if(gameState.levelPallete==CASTLE||gameState.levelPallete==UNDERWORLD){
                        selectFrect.y+=32*UNDERWORLD;
                    }else{
                        goto default_case;
                    }
                    break;          
                default:
                    default_case:
                    selectFrect.y+=32*gameState.levelPallete;
                    break;
                }
                //selectFrect.y+=32*gameState.levelPallete;
            }else{
                selectFrect.y+=108*gameState.levelPallete;
            }
            bool success = SDL_RenderTextureRotated(renderer,texture,&selectFrect,&destFrect,angle,&center,(SDL_FlipMode)gameState.enemyList[i].mirrored);
            if(!success){
                SDL_Log("%s",SDL_GetError());
            }
            drawColor(renderer,greenColor);
            SDL_RenderRect(renderer,&hitbox);
            //SDL_RenderTexture(renderer,enemyTexture,&gameState.enemyList[i].selectFrect,&destFrect);
        }
    }
    if(layer==BACKGROUND) return;
    if(gameState.bouncingBlock.tile_pointer!=NULL){
            //SDL_Log("rendering a block");
        SDL_FRect dstFrect;
        dstFrect.h=16;
        dstFrect.w=16;
        dstFrect.x=(float)gameState.bouncingBlock.x-RcameraPos;
        dstFrect.y=(float)(gameState.bouncingBlock.y+gameState.bouncingBlock.yOffset);
        dstFrect=FRectToFlooredFRect(dstFrect);

        SDL_FRect selectFrect = getBlockFrect(gameState.bouncingBlock.selectFRectBox,gameState.bouncingBlock.bouncyPallete);
        SDL_RenderTexture(renderer,blockTexture,&selectFrect,&dstFrect);
    }
    if(gameState.currentSpriteIndex>0){
        //SDL_Log("render the coin animation");
        for(int i = 0;i<gameState.currentSpriteIndex;i++){
            SDL_FRect destFrect;
            destFrect.h=(float)gameState.tempSprites[i].selectFrect.h;
            destFrect.w=(float)gameState.tempSprites[i].selectFrect.w;
            //if you use Rcamera Pos here it looks weird
            destFrect.x=(float)(gameState.tempSprites[i].x)-cameraPos;
            destFrect.y=(float)(gameState.tempSprites[i].y);
            destFrect=FRectToFlooredFRect(destFrect);
            SDL_RenderTexture(renderer,spriteTexture,&gameState.tempSprites[i].selectFrect,&destFrect);
        }
    }
    if(gameState.currentFragmentIndex>0){
        SDL_Log("rendering bricks");
        //180 26
        SDL_FRect selectFrect = {
            .x=180,
            .y=26,
            .w=8,
            .h=8,
        };
        selectFrect.y+=108*gameState.levelPallete;
        for(int i = 0;i<gameState.currentFragmentIndex;i++){
            SDL_FRect destFrect;
            destFrect.h=(float)gameState.fragmentList[i].h;
            destFrect.w=(float)gameState.fragmentList[i].w;
            destFrect.x=(float)(gameState.fragmentList[i].x)-RcameraPos;
            destFrect.y=(float)(gameState.fragmentList[i].y);
            destFrect=FRectToFlooredFRect(destFrect);
            SDL_RenderTexture(renderer,spriteTexture,&selectFrect,&destFrect);
        }
    }

}
void renderFireBalls(SDL_Renderer *renderer){
        if(gameState.currentFireBallIndex>0){
        for(int i = 0;i<gameState.currentFireBallIndex;i++){
            SDL_FRect destFrect;
            SDL_FRect selectfrect = gameState.fireBalls[i].selectFrect;
            selectfrect.x+=gameState.fireBalls[i].rotation*2+(gameState.fireBalls[i].rotation*8);
            destFrect.h=(float)gameState.fireBalls[i].h;
            destFrect.w=(float)gameState.fireBalls[i].w;
            destFrect.x=(float)(gameState.fireBalls[i].x)-RcameraPos;
            destFrect.y=(float)(gameState.fireBalls[i].y);
            destFrect=FRectToFlooredFRect(destFrect);
            SDL_RenderTexture(renderer,spriteTexture,&selectfrect,&destFrect);
        }
    }
}