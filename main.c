#include <stdlib.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "game.h"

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
void manageInput(SDL_Keycode key,Player *mario){
            if(key == SDLK_D){
                mario->x+=2;
            }
            if(key == SDLK_A){
                mario->x-=2;
            }
            if(key == SDLK_S){
                mario->y+=2;
            }
            if(key == SDLK_W){
                mario->y-=2;
            }
}
void insertKey(SDL_Keycode key,SDL_Keycode *currentKeysDown,int *keyIndex){
    if(!(*keyIndex < 8)){
        return;
    }
    for(int i=0;i<=*keyIndex;i++){
        if(currentKeysDown[i]==key){
            return;
        }
    }
    currentKeysDown[*keyIndex] = key;
    printf("\nbefore: %d\n",*keyIndex);
    (*keyIndex)++;
        printf("\nafter: %d\n",*keyIndex);
    //keyIndex++;
    //SDL_Log("input beforre arr %d\n",key);
    LogInput(currentKeysDown,keyIndex);
}
void deleteKey(SDL_Keycode key,SDL_Keycode *currentKeysDown,int *keyIndex){
    int i;
    for(i=0;i<*keyIndex;i++){
        if(currentKeysDown[i]==key){
            currentKeysDown[i]=SDLK_UNKNOWN;
            break;
        }
    }
    if(i==*keyIndex){
        return;
    }
    for(int j=i; j<*keyIndex;j++){
        currentKeysDown[j]=currentKeysDown[j+1];
    }
    (*keyIndex)--;
    LogInput(currentKeysDown,keyIndex);
}
int main(int argc, char* argv[]){
    int width = 640;
    int height = 480;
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
    SDL_CreateWindowAndRenderer("Mario", width, height, SDL_WINDOW_MOUSE_CAPTURE|SDL_WINDOW_RESIZABLE , &window, &renderer);
    if(renderer==NULL||window==NULL){
        printf("err SDL_CreateWindowAndRenderer: %s",SDL_GetError());
        return EXIT_FAILURE;
    }
    bool running=true;
    int keyIndex=0;
    SDL_Keycode currentKeysDown[8]={0};
    while (running) {
        while(SDL_PollEvent(&event)){
            switch(event.type){
            case SDL_EVENT_QUIT:
            running = false;
            break;
            case SDL_EVENT_KEY_DOWN:
            bgColor.b=230;
            //printf("key hit %d\n",event.key.key);
                LogInput(currentKeysDown,&keyIndex);
            insertKey(event.key.key,currentKeysDown,&keyIndex);
            //if(keyIndex<8){
            //    currentKeysDown[keyIndex] = event.key.key;
            //}
            if(event.key.key == SDLK_ESCAPE){
            running = false;
            }
            for(int i =0;i<keyIndex;i++){
                manageInput(currentKeysDown[i],&mario);
            }
            /*
            if(event.key.key == SDLK_D){
                mario.x+=2;
            }
            if(event.key.key == SDLK_A){
                mario.x-=2;
            }
            if(event.key.key == SDLK_S){
                mario.y+=2;
            }
            if(event.key.key == SDLK_W){
                mario.y-=2;
            }
                */
            break;
            case SDL_EVENT_KEY_UP:
            deleteKey(event.key.key,currentKeysDown,&keyIndex);
            break;
        }
        }
        
    surface = IMG_Load("./imgs/characters.gif");

    texture = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_DestroySurface(surface);



            SDL_Rect mario_hitbox;
            mario_hitbox.w = mario.w; 
            mario_hitbox.h = mario.h; 
            mario_hitbox.x = mario.x;
            mario_hitbox.y = mario.y; 
            SDL_FRect mario_hitboxF;
            SDL_RectToFRect(&mario_hitbox,&mario_hitboxF);
            SDL_RenderClear(renderer);
            //SDL_SetRenderDrawColor(renderer,bgColor.r,bgColor.g,bgColor.b,bgColor.a);
            drawColor(renderer,marioColor);
            SDL_RenderRect(renderer,&mario_hitboxF);
            drawColor(renderer,bgColor);
            //SDL_RenderRects();
            //SDL_SetRenderDrawColor(renderer,0,0,0,255);
            //SDL_FillSurfaceRect();
            //SDL_RenderTexture(renderer, texture, NULL, NULL);
            SDL_RenderPresent(renderer);
    }
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}