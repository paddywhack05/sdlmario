#include<SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include"../include/game.h"
#include"../include/animation.h"
#include "../include/rendering.h"
#include "../include/ui.h"
#include "../include/textures.h"
#include "../include/camera.h"
//SDL_Surface *miscSurface;
//SDL_Texture *miscTexture;
enum TextValues{
N0, N1, N2, N3, N4, N5, N6, N7, N8, N9, A, B, C, D, E, F,
G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V,
W, X, Y, Z, DASH, COINx, EXCLEMATION, PERIOD, COPYRIGHT,
};
void stringToSelectFrectIndexes(int *selectIndexArray,char *string,int size){
    for(int i = 0; i<size;i++){
        int RealChar = SDL_toupper(string[i]);
        
        if(string[i]!=RealChar||(RealChar>64&&RealChar<=90)){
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
SDL_FRect *CharSelectFrects = NULL;
void initTextFrects(){
if(CharSelectFrects == NULL){
    CharSelectFrects = SDL_calloc(41,sizeof(SDL_FRect));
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
}
void freeTextFrects(){
    if(CharSelectFrects!=NULL){
        SDL_free(CharSelectFrects);
        CharSelectFrects=NULL;
    }
}
void renderText(SDL_Renderer *renderer,int *IndexArray,int size,SDL_FRect *DestFrect){
    /*SDL_FRect DestFrect={
        .x=x,
        .y=y,
        .w=8,
        .h=8,
    };*/
    if(DestFrect==NULL){
        return;
    }
    for(int i=0;i<size;i++){
        //SDL_RenderRect(renderer,&DestFrect);
        if(!(IndexArray[i]==-1)){
        if(!SDL_RenderTexture(renderer,miscTexture,&CharSelectFrects[IndexArray[i]],DestFrect)){
            SDL_Log("%s",SDL_GetError());
        }
    }
        DestFrect->x+=DestFrect->w;
    }
}

void renderUI(SDL_Renderer *renderer,Player *mario){
//x=264
//y=8

int MarioIndexArray[5];/* = {M,A,R,I,O};*/
stringToSelectFrectIndexes(MarioIndexArray,"mario",5);
renderText(renderer,MarioIndexArray,5,&(SDL_FRect){.x=24,.y=16,.w=8,.h=8});(SDL_FRect){.x=24,.y=16,.w=8,.h=8};

int scoreIndexArray[6];
int score = mario->score;
for(int i=5;i>-1;i--){
    scoreIndexArray[i] = score%10;
    score/=10;
}
renderText(renderer,scoreIndexArray,6,&(SDL_FRect){.x=24,.y=24,.w=8,.h=8});
int WorldIndexArray[5]={W,O,R,L,D};
renderText(renderer,WorldIndexArray,5,&(SDL_FRect){.x=144,.y=16,.w=8,.h=8});
int levelIndexArray[3]={gameState.world,DASH,gameState.level};
renderText(renderer,levelIndexArray,3,&(SDL_FRect){.x=152,.y=24,.w=8,.h=8});
int TimeIndexArray[4]={T,I,M,E};
renderText(renderer,TimeIndexArray,4,&(SDL_FRect){.x=200,.y=16,.w=8,.h=8});
int TimeNumIndexArray[3]={0};
int time = gameState.timer;
for(int tI=2;tI>-1;tI--){
    TimeNumIndexArray[tI] = time%10;
    time/=10;
}
renderText(renderer,TimeNumIndexArray,3,&(SDL_FRect){.x=208,.y=24,.w=8,.h=8});
int coinState = getFlashState();
SDL_FRect coinSrcFrect={
    .x=264+(coinState*8)+(coinState*2),
    .y=76,
    .w=8,
    .h=8,
};
if(gameState.levelPallete==UNDERWORLD){
    coinSrcFrect.y+=16;
}else if(gameState.levelPallete==CASTLE){
    coinSrcFrect.x+=81;
}else if(gameState.levelPallete==UNDERWATER){
    coinSrcFrect.y+=16;
    coinSrcFrect.x+=81;
}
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
    //SDL_RenderRect(renderer,&coinDestFrect);
    SDL_RenderTexture(renderer,miscTexture,&coinSrcFrect,&coinDestFrect);
    renderText(renderer,CoinNumIndex,3,&(SDL_FRect){.x=96,.y=24,.w=8,.h=8});
}
void renderSelectUi(SDL_Renderer *renderer){
    //x 40, y 140
    //w 176, h 88
    SDL_FRect MarioLogoSelect = {
        .x=40,
        .y=144,
        .w=176,
        .h=88,
    };

    //x40 y32
    SDL_FRect MarioLogoDst={
        .x=40-RcameraPos,
        .y=32,
        .w=176,
        .h=88,
    };
    SDL_RenderTexture(renderer,miscTexture,&MarioLogoSelect,&MarioLogoDst);
    //x88 y256
    int onePlayerText[13]={N1,-1,P,L,A,Y,E,R,-1,G,A,M,E};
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
    renderText(renderer,&onePlayerText[0],13,&(SDL_FRect){.x=(88-RcameraPos),.y=144,.w=8,.h=8});&(SDL_FRect){.x=(88-RcameraPos),.y=144,.w=8,.h=8};
    onePlayerText[0]=N2;
    renderText(renderer,&onePlayerText[0],13,&(SDL_FRect){.x=(88-RcameraPos),.y=160,.w=8,.h=8});

    int LevelEditorText[12]={L,E,V,E,L,-1,E,D,I,T,O,R};
    renderText(renderer,&LevelEditorText[0],12,&(SDL_FRect){.x=(88-RcameraPos),.y=176,.w=8,.h=8});

    int LevelSelect[12]={L,E,V,E,L,-1,S,E,L,E,C,T};
    renderText(renderer,&LevelSelect[0],12,&(SDL_FRect){.x=(88-RcameraPos),.y=192,.w=8,.h=8});
    //x0,y360
    //10*gameState.levelPallete
    SDL_FRect mushroomSelectFrect = {
        .x=10*gameState.levelPallete,
        .y=360,
        .w=8,
        .h=8,
    };
    SDL_FRect mushDstFrect={
        .x=(72-RcameraPos),
        .y=144+(gameState.menuMode*16),
        .w=8,
        .h=8,
    };
    //(72-RcameraPos);
    SDL_RenderTexture(renderer,miscTexture,&mushroomSelectFrect,&mushDstFrect);
}
void renderWipText(SDL_Renderer *renderer){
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
    int wipText[7]={W,I,P,-1,E,S,C};
    renderText(renderer,&wipText[0],7,&(SDL_FRect){.x=100,.y=120,.w=8,.h=8});
}