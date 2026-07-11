#include <SDL3/SDL.h>
#include "../include/camera.h"
#include "../include/constants.h"
SDL_FRect viewport;
float cameraPos = 0;
float RcameraPos=0;
int mapOffSet = 0;
int cameraLock = 0;
void updateMapOffSet(){
    mapOffSet=cameraPos/16;
}