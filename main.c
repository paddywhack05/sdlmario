#include <stdlib.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "game.h"
int width = 256;
int height = 240;
bool drawColor(SDL_Renderer *renderer,SDL_Color color){
    return SDL_SetRenderDrawColor(renderer,color.r,color.g,color.b,color.a);
}
void LogInput(SDL_Keycode *currentKeysDown,int *keyIndex){
    //SDL_Log("array ");

    printf("keyIndex %d\n",*keyIndex);
    for(int i=0;i<8;i++){
        printf("%d,",currentKeysDown[i]);
    }
    printf("\n");
}
void manageInput(Player *mario){
    const bool *state = SDL_GetKeyboardState(NULL);
    if(state[SDL_SCANCODE_D] == true){
        printf("d");
        if(mario->x+2+mario->w <= width){
        mario->x+=2;
        }
    }
    if(state[SDL_SCANCODE_A] == true){
        if(mario->x-2 >= 0){
        mario->x-=2;
        }
        printf("a");
    }
    if(state[SDL_SCANCODE_S] == true){
        if(mario->y+2+mario->h <= height){
        mario->y+=2;
        }
        printf("s");
    }
    if(state[SDL_SCANCODE_W] == true){
        if(mario->y-2 >= 0){
        mario->y-=2;
        }
        printf("w");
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
    SDL_Color bgColor={
        .r=10,
        .g=150,
        .b=10,
        .a=255,
    };
    SDL_Color marioColor={
        .r=170,
        .g=10,
        .b=10,
        .a=255,
    };
    SDL_Color tileColor={
        .r=0,
        .g=0,
        .b=0,
        .a=255,
    };
    Player mario={
        .lives=3,
        .state=0,
        .x=10,
        .y=10,
        .w=12,
        .h=16,
        .isBig=false,
        .hasFire=false,
    };

    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_EVENTS);
    SDL_CreateWindowAndRenderer("Mario", width, height, SDL_WINDOW_MOUSE_CAPTURE|SDL_WINDOW_RESIZABLE, &window, &renderer);
    //SDL_WINDOW_FULLSCREEN_DESKTOP
    if(renderer==NULL||window==NULL){
        printf("err SDL_CreateWindowAndRenderer: %s",SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    bool running=true;
    SDL_Keycode currentKeysDown[8]={0};
    int keyIndex=0;
    //Uint64 oldTicks=SDL_GetTicks();
    //Uint64 currentTicks=SDL_GetTicks();
    while (running) {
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
        //currentTicks = SDL_GetTicks();
        SDL_PumpEvents();
        //if(currentTicks > oldTicks + 10){
        manageInput(&mario);
        //oldTicks=currentTicks;
        //}
    surface = IMG_Load("./imgs/characters.gif");

    texture = SDL_CreateTextureFromSurface(renderer, surface);

            SDL_DestroySurface(surface);
            SDL_Rect mario_hitbox;
            mario_hitbox.w = mario.w; 
            mario_hitbox.h = mario.h; 
            mario_hitbox.x = mario.x;
            mario_hitbox.y = mario.y; 
            SDL_FRect mario_hitboxF;
            SDL_FRect bg_frect;
            SDL_Rect bg_rect={
                .w=width,
                .h=height,
                .x=0,
                .y=0,
            };
            SDL_RectToFRect(&bg_rect,&bg_frect);
            SDL_SetRenderDrawColor(renderer,0,0,0,255);
            SDL_RenderClear(renderer);
            drawColor(renderer,bgColor);
            //SDL_SetRenderTarget(renderer, NULL);
            //SDL_GetRenderViewport(renderer, &bg_rect);
            SDL_RenderFillRect(renderer,&bg_frect);
           // SDL_FillSurfaceRect()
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
            SDL_RectToFRect(&mario_hitbox,&mario_hitboxF);
            //SDL_SetRenderDrawColor(renderer,bgColor.r,bgColor.g,bgColor.b,bgColor.a);
            drawColor(renderer,marioColor);
            SDL_RenderRect(renderer,&mario_hitboxF);
            //SDL_RenderRects();
            //SDL_SetRenderDrawColor(renderer,0,0,0,255);
            //SDL_FillSurfaceRect();
            //SDL_RenderTexture(renderer, texture, NULL, NULL);
            SDL_RenderPresent(renderer);
            SDL_Delay(10);
    }
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}