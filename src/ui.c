#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <ctype.h>
#include"../include/game.h"
#include"../include/animation.h"
#include "../include/rendering.h"
#include "../include/ui.h"

SDL_Surface *miscSurface;
SDL_Texture *miscTexture;
enum TextValues{
N0, N1, N2, N3, N4, N5, N6, N7, N8, N9, A, B, C, D, E, F,
G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V,
W, X, Y, Z, DASH, COINx, EXCLEMATION, PERIOD, COPYRIGHT,
};
void stringToSelectFrectIndexes(int *selectIndexArray,char *string,int size){
    for(int i = 0; i<size;i++){
        int RealChar = toupper(string[i]);

        if(string[i]!=RealChar/*RealChar>64&&RealChar<90*/){
            selectIndexArray[i] = RealChar - 'A'+10 ;
            continue;
        }
        if(RealChar >= '0' && RealChar<='9'){
            selectIndexArray[i] = '0' - RealChar;
            continue;
        }
        if(RealChar=='-'){
            selectIndexArray[i]=DASH;
            continue;
        }
        if(RealChar=='!'){
            selectIndexArray[i]=EXCLEMATION;
            continue;
        }
        if(RealChar=='.'){
            selectIndexArray[i]=PERIOD;
            continue;
        }
        
        //selectIndexArray[i] = '0' - RealChar;
    }
}
void renderText(SDL_Renderer *renderer,SDL_FRect *CharSelectFrects,int *IndexArray,int size,int x, int y){
    SDL_FRect DestFrect={
        .x=x,
        .y=y,
        .w=8,
        .h=8,
    };
    for(int i=0;i<size;i++){
        SDL_RenderRect(renderer,&DestFrect);
        SDL_RenderTexture(renderer,miscTexture,&CharSelectFrects[IndexArray[i]],&DestFrect);
        DestFrect.x+=8;
    }
}
void InitUI(SDL_Renderer *renderer){
        SDL_Log("ssssss");
    miscSurface = IMG_Load("../imgs/misc-9.png");
    if(miscSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }    SDL_Log("ssssss");
    const SDL_PixelFormatDetails *miscSurfaceFormat = SDL_GetPixelFormatDetails(miscSurface->format);
    SDL_SetSurfaceColorKey(miscSurface,true,SDL_MapRGB(miscSurfaceFormat,NULL,58,58,100));
    miscTexture = SDL_CreateTextureFromSurface(renderer, miscSurface);
    SDL_SetTextureScaleMode(miscTexture,SDL_SCALEMODE_PIXELART);
    SDL_DestroySurface(miscSurface);
        SDL_Log("ssssss");
}
void renderUI(SDL_Renderer *renderer,Player *mario){
//x=264
//y=8
SDL_FRect CharSelectFrects[41];
for (int i = 0;i<40;i++){
        //SDL_Log("aaaaa");
    int yPadding=8;
    int xPadding=(i*8)+264 + i;
    //+9
    if(i>15&&i<31){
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
int MarioIndexArray[5];/* = {M,A,R,I,O};*/
stringToSelectFrectIndexes(MarioIndexArray,"mario",5);
renderText(renderer,CharSelectFrects,MarioIndexArray,5,24,16);

int scoreIndexArray[6];
int score = mario->score;
for(int i=5;i>-1;i--){
    scoreIndexArray[i] = score%10;
    score/=10;
}
renderText(renderer,CharSelectFrects,scoreIndexArray,6,24,24);
int WorldIndexArray[5]={W,O,R,L,D};
renderText(renderer,CharSelectFrects,WorldIndexArray,5,144,16);
int levelIndexArray[3]={gameState.world,DASH,gameState.level};
renderText(renderer,CharSelectFrects,levelIndexArray,3,152,24);
int TimeIndexArray[4]={T,I,M,E};
renderText(renderer,CharSelectFrects,TimeIndexArray,4,200,16);
int TimeNumIndexArray[3]={0};
int time = gameState.timer;
for(int tI=2;tI>-1;tI--){
    TimeNumIndexArray[tI] = time%10;
    time/=10;
}
renderText(renderer,CharSelectFrects,TimeNumIndexArray,3,208,24);
int coinState = getFlashState();
SDL_FRect coinSrcFrect={
    .x=264+(coinState*8)+(coinState*2),
    .y=76,
    .w=8,
    .h=8,
};
SDL_FRect coinDestFrect={
    .x=88,
    .y=24,
    .w=8,
    .h=8,
};
int CoinNumIndex[3];
int coins=mario->coins;
for(int i=2;i>0;i--){
    CoinNumIndex[i] = coins%10;
    coins/=10;
}
CoinNumIndex[0]=COINx;
    SDL_RenderRect(renderer,&coinDestFrect);
    SDL_RenderTexture(renderer,miscTexture,&coinSrcFrect,&coinDestFrect);
    renderText(renderer,CharSelectFrects,CoinNumIndex,3,96,24);
timerTick();
}