#include <stdlib.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/game.h"
#include"../include/marioMovement.h"
#include"../include/rendering.h"
#include"../include/constants.h"


const int targetFps = 60;
const int DELAY = 1000 / targetFps;
void manageInput(Player *mario){
    const bool *state = SDL_GetKeyboardState(NULL);
   // bool isInput=false;
    if(state[SDL_SCANCODE_D] == true){
        mario->xSpeed+=subpixel*4;
        //isInput=true;
    }
    if(state[SDL_SCANCODE_A] == true){
        mario->xSpeed-=subpixel*4;
        //isInput=true;        
    }
    if(state[SDL_SCANCODE_S] == true){
        if(mario->y+2+mario->h <= height){
        mario->y+=2;
        //isInput=true;
        }
    }
    if(state[SDL_SCANCODE_W] == true){
        if(mario->y-2 >= 0){
        mario->y-=2;
        //isInput=true;
        }
    }
    acclerate(mario);
    //if(isInput==false){
        friction(mario);
    //}
}
int main(int argc, char* argv[]){
    SDL_Window *window;
    SDL_Renderer *renderer;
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
    initRenderer(renderer);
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
            renderGame(renderer,mario);
            SDL_RenderPresent(renderer);
            ticksElapsed=SDL_GetTicks()-startTicks;
            //delays if frame is done before rendering
            if(DELAY > ticksElapsed){
            SDL_Delay(DELAY-ticksElapsed);
            }else{
                SDL_Log("frame stutter");
            }
    }
    SDL_DestroyWindow(window);
    endRenderer(renderer);
    //SDL_DestroyTexture(marioTexture);
    SDL_Quit();
    return 0;
}