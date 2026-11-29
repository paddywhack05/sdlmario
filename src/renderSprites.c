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
#include "../include/tiles.h"
SDL_FRect getBouncyBlockFrect(BouncyBlock *bouncyBlock){
    //bouncyBlock->copyTile.tile_type;
    SDL_FRect selectFrect={
        .x=0,
        .y=0,
        .w=16,
        .h=16,
    };
    if(bouncyBlock->copyTile.tile_type==BRICKBLOCK||bouncyBlock->copyTile.tile_type==MULTICOINBLOCK||bouncyBlock->copyTile.tile_type==POWERUPBLOCK||bouncyBlock->copyTile.tile_type==STARFULLBLOCK){
        //180 8
        selectFrect.x=180;
        selectFrect.y=8;
        selectFrect.y+=108*gameState.levelPallete;
        return selectFrect;
    }else if(bouncyBlock->copyTile.tile_type==FULLBRICKBLOCK||bouncyBlock->copyTile.tile_type==MULTICOINFULLBLOCK||bouncyBlock->copyTile.tile_type==POWERUPFULLBLOCK||bouncyBlock->copyTile.tile_type==STARFULLBLOCK){
        selectFrect.x=198;
        selectFrect.y=8;
        selectFrect.y+=108*gameState.levelPallete;
        return selectFrect;    
    }
    switch (gameState.levelPallete)
    {
    case OVERWORLD:
        selectFrect.x=216;
        selectFrect.y=8;
        break;
    case UNDERWORLD:

    case CASTLE:
        if(gameState.worldType==OVERWORLD){
        selectFrect.x=216;
        selectFrect.y=224;
        }else{
        selectFrect.x=234;
        selectFrect.y=116;
        }
        break;
    case UNDERWATER:
        //impossible
        selectFrect.x=216;
        selectFrect.y=332;       
        break;
        
    default:
        break;
    }
    return selectFrect;
}

void RenderSprites(SDL_Renderer *renderer,int layer){
    //if(gameState.currentEnemyIndex>0){
        for(int i = 0; i<6/*gameState.currentEnemyIndex*/;i++){
            if(gameState.enemyList[i].layer!=layer) continue;
            SDL_Texture *texture = enemyTexture;
            if(gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==FIREFLOWER||
                gameState.enemyList[i].id==STAR||gameState.enemyList[i].id==ONEUP
            ){
                texture = spriteTexture;
            }
            if(gameState.enemyList[i].id>PLATFORMSTART&&gameState.enemyList[i].id<PLATFORMEND){
                texture=spriteTexture;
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
                case GREENPARATROOPAJUMP:
                    //also same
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
                case SPINY: 
                case LAKITU:
                break;   
                default:
                    default_case:
                    selectFrect.y+=32*gameState.levelPallete;
                    break;
                }
                //selectFrect.y+=32*gameState.levelPallete;
            }else{
                if((!(gameState.enemyList[i].id==YPLATFORM||gameState.enemyList[i].id==SCALEPLATFORM||gameState.enemyList[i].id==DROPPLATFORM||gameState.enemyList[i].id==RAILPLATFORM))||!(gameState.enemyList[i].id>PLATFORMSTART&&gameState.enemyList[i].id<PLATFORMEND)){
                selectFrect.y+=108*gameState.levelPallete;
                }
            }
            if(gameState.enemyList[i].id==SCALEPLATFORM&&gameState.enemyList[i].state==ALIVE){//draw rope
                ScalePlat *platform = (ScalePlat*)&gameState.enemyList[i];
                int xIndex=(int)(platform->x)+16;
                
                xIndex/=16;
                SDL_FRect pulleyLine;
                int xStart = (xIndex*16);
                pulleyLine.x=xStart-RcameraPos;
                pulleyLine.w=16;
                pulleyLine.y=platform->maxY;//(yIndex*16)+16;
                pulleyLine.h=(platform->y)-(platform->maxY);
                SDL_FRect pulleySelect;
                pulleySelect = getBlockFrect(pLevelTiles[PULLEYROPE].tile_frect,pLevelTiles[PULLEYROPE].tile_Pallete);
                SDL_RenderTexture(renderer,blockTexture,&pulleySelect,&pulleyLine);
            }
            if(gameState.enemyList[i].id==RAILPLATFORM){
                //128 y offset
                Enemy clonePlatform = gameState.enemyList[i];
                Uint8 clonePy= (Uint8)clonePlatform.y;
                clonePy+=128;
                clonePlatform.y=(float)clonePy;
                clonePlatform.hitBox.y=clonePlatform.y;
                SDL_FRect CloneDestFrect;
                CloneDestFrect.h=(float)clonePlatform.h;
                CloneDestFrect.w=(float)clonePlatform.w;
                CloneDestFrect.x=(float)(clonePlatform.x)-RcameraPos;
                CloneDestFrect.y=(float)(clonePlatform.y);
                CloneDestFrect=FRectToFlooredFRect(CloneDestFrect);
                int PlatYindex=((int)clonePlatform.y)/16;
                int PlatXindex=((int)clonePlatform.x+4)/16;
                if(PlatYindex>=0&&PlatYindex<15){
                    if(tileMap[PlatYindex][PlatXindex].tile_type==PULLEYROPE){
                        SDL_RenderTextureRotated(renderer,texture,&selectFrect,&CloneDestFrect,angle,&center,(SDL_FlipMode)gameState.enemyList[i].mirrored);
                    }
                }
                    PlatYindex=((int)gameState.enemyList[i].y)/16;
                    PlatXindex=((int)gameState.enemyList[i].x+4)/16;
                    if(PlatYindex>=0&&PlatYindex<15){
                        if(tileMap[PlatYindex][PlatXindex].tile_type==PULLEYROPE){
                            SDL_RenderTextureRotated(renderer,texture,&selectFrect,&destFrect,angle,&center,(SDL_FlipMode)gameState.enemyList[i].mirrored);
                        }
                    }
                    continue;
            }

            bool success = SDL_RenderTextureRotated(renderer,texture,&selectFrect,&destFrect,angle,&center,(SDL_FlipMode)gameState.enemyList[i].mirrored);
            if(!success){
                SDL_Log("%s",SDL_GetError());
            }
            drawColor(renderer,greenColor);
        if(gameState.enemyList[i].id){
            SDL_RenderRect(renderer,&hitbox);
            if(!SDL_RenderPoint(renderer,(float)((gameState.enemyList[i].x+(gameState.enemyList[i].w/2))-RcameraPos),(float)(gameState.enemyList[i].y+gameState.enemyList[i].h))){
                SDL_Log("failure");
            }
        }
            //SDL_RenderTexture(renderer,enemyTexture,&gameState.enemyList[i].selectFrect,&destFrect);
        }
    //}
    if(layer==BACKGROUND) return;
    if(gameState.bouncingBlock.tile_pointer!=NULL){
            //SDL_Log("rendering a block");
        SDL_FRect dstFrect;
        dstFrect.h=16;
        dstFrect.w=16;
        dstFrect.x=(float)gameState.bouncingBlock.x-RcameraPos;
        dstFrect.y=(float)(gameState.bouncingBlock.y+gameState.bouncingBlock.yOffset);
        dstFrect=FRectToFlooredFRect(dstFrect);

        SDL_FRect selectFrect = getBouncyBlockFrect(&gameState.bouncingBlock);// getBlockFrect(gameState.bouncingBlock.selectFRectBox,gameState.bouncingBlock.bouncyPallete);
        SDL_RenderTexture(renderer,spriteTexture,&selectFrect,&dstFrect);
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
        SDL_Log("rendering bricks %d",gameState.currentFragmentIndex);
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