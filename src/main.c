#include <stdlib.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/game.h"
#define subpixel 0.0625

const int width = 256;
const int height = 240;
const int targetFps = 60;
const int DELAY = 1000 / targetFps;
void acclerate(Player *mario);
void friction(Player *mario);
  //SDL_RenderTextureRotated();
bool drawColor(SDL_Renderer *renderer,SDL_Color color){
    return SDL_SetRenderDrawColor(renderer,color.r,color.g,color.b,color.a);
}
void manageInput(Player *mario){
    const bool *state = SDL_GetKeyboardState(NULL);
    bool isInput=false;
    if(state[SDL_SCANCODE_D] == true){
        mario->xSpeed+=subpixel;
        isInput=true;
    }
    if(state[SDL_SCANCODE_A] == true){
        mario->xSpeed-=subpixel*2;
        isInput=true;        
    }
    if(state[SDL_SCANCODE_S] == true){
        if(mario->y+2+mario->h <= height){
        mario->y+=2;
        isInput=true;
        }
    }
    if(state[SDL_SCANCODE_W] == true){
        if(mario->y-2 >= 0){
        mario->y-=2;
        isInput=true;
        }
    }
    acclerate(mario);
    if(isInput==false){
        friction(mario);
    }
}
void acclerate(Player *mario){
    float nextpos = mario->x+mario->xSpeed;
    if(nextpos+mario->w<256&&nextpos>0){
    mario->x+=mario->xSpeed;
    }else{
        mario->x = (mario->x > 200) ?256-mario->w : 0;
        mario->xSpeed = 0;
    }
}
void friction(Player *mario){
    if(mario->xSpeed>0){
        mario->xSpeed-=subpixel*2;
        mario->xSpeed = (mario->xSpeed <= 0) ? 0 : mario->xSpeed;
    }else if(mario->xSpeed!=0){
        mario->xSpeed+=subpixel*2;
        mario->xSpeed = (mario->xSpeed >= 0) ? 0 : mario->xSpeed;
    }
}
void speedCheck(Player *mario){
    if(mario->xSpeed>3){

    }
    if(mario->ySpeed<-4){
        mario->ySpeed = -4;
    }
}
int main(int argc, char* argv[]){
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Surface *marioSurface;
    SDL_Texture *marioTexture;
    SDL_Event event;
    Player mario={
        .lives=3,
        .state=0,
        .x=10,
        .y=10,
        .w=16,
        .h=16,
        .xSpeed=0,
        .ySpeed=0,
        .isBig=false,
        .hasFire=false,
        .grounded=false,
    };

    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_EVENTS);
    SDL_CreateWindowAndRenderer("Mario", width, height, SDL_WINDOW_MOUSE_CAPTURE|SDL_WINDOW_RESIZABLE, &window, &renderer);
    //SDL_WINDOW_FULLSCREEN_DESKTOP
    if(renderer==NULL||window==NULL){
        SDL_Log("err SDL_CreateWindowAndRenderer: %s",SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    //const char*path=SDL_GetBasePath();
    //path = SDL_GetBasePath();
    SDL_Log("path is %s",SDL_GetBasePath());
    marioSurface = IMG_Load("../imgs/MarioSpriteSheet.gif");
    if(marioSurface ==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    const SDL_PixelFormatDetails *marioSurfaceFormat = SDL_GetPixelFormatDetails(marioSurface->format);
    SDL_SetSurfaceColorKey(marioSurface,true,SDL_MapRGB(marioSurfaceFormat,NULL,0,128,0));
    marioTexture = SDL_CreateTextureFromSurface(renderer, marioSurface);
    SDL_SetTextureScaleMode(marioTexture,SDL_SCALEMODE_PIXELART);
    if(marioTexture==NULL){
        SDL_Log("%s",SDL_GetError());
    }
    //SDL_DestroySurface(surface);
    bool running=true;
    SDL_Keycode currentKeysDown[8]={0};
    int frameCounter=0;
    int marioAnimationIndex=0;
    Uint64 startTicks;
    Uint64 ticksElapsed;
    while (running) {
        startTicks=SDL_GetTicks();
        while(SDL_PollEvent(&event)){
            switch(event.type){
            case SDL_EVENT_QUIT:
            running = false;
            break;
            case SDL_EVENT_KEY_DOWN:
            bgColor.b=230;
            if(event.key.key == SDLK_ESCAPE){
            running = false;
            }
            break;
            case SDL_EVENT_KEY_UP:
            break;
        }
        }
        SDL_PumpEvents();
        manageInput(&mario);
            SDL_FRect mario_hitboxF;
            mario_hitboxF.w = mario.w; 
            mario_hitboxF.h = mario.h; 
            mario_hitboxF.x = mario.x;
            mario_hitboxF.y = mario.y; 
            SDL_FRect bg_frect={
                .w=width,
                .h=height,
                .x=0,
                .y=0,
            };
            SDL_SetRenderDrawColor(renderer,0,0,0,255);
            SDL_RenderClear(renderer);
            drawColor(renderer,bgColor);
            SDL_RenderFillRect(renderer,&bg_frect);
            drawColor(renderer,tileColor);
            for(int i = 0;i<30;i++){
                for(int j = 0;j<32;j++){
                    SDL_FRect tile_f;
                    SDL_Rect tile={
                        .w=8,
                        .h=8,
                        .x=j*8,
                        .y=i*8,
                    };
                    SDL_RectToFRect(&tile,&tile_f);
                    SDL_RenderRect(renderer,&tile_f);
                }
            }
            //SDL_SetRenderDrawColor(renderer,bgColor.r,bgColor.g,bgColor.b,bgColor.a);
            drawColor(renderer,marioColor);
            SDL_RenderRect(renderer,&mario_hitboxF);
            SDL_FRect currentMarioSprite=baseMarioSprite;
            bool err = SDL_RenderTexture(renderer,marioTexture,&currentMarioSprite,&mario_hitboxF);
            //SDL_RenderTextureRotated()
            SDL_RenderPresent(renderer);
            ticksElapsed=SDL_GetTicks()-startTicks;
            if(DELAY > ticksElapsed){
            SDL_Delay(DELAY-ticksElapsed);
            }else{
                SDL_Log("frame stutter");
            }
    }
    SDL_DestroyWindow(window);
    SDL_DestroyTexture(marioTexture);
    SDL_Quit();
    return 0;
}