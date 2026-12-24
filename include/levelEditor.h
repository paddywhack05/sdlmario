#ifndef LEVELEDITOR_H_
#define LEVELEDITOR_H_
#include<SDL3/SDL.h>
#include "level.h"
#define EDITOR_w 1920
#define EDITOR_h 1080
void runLevelEditor(SDL_Renderer *renderer, SDL_Window *window,const bool *keyboardState,SDL_Texture *windowTexture);
void initLevelEditor(SDL_Renderer *renderer);
typedef struct{
    bool highlighted;
    bool pressed;
    int id;
    SDL_FRect btnFrect;//should be absolute screen position
}Button;
typedef struct{
    int selectedBlock;
    int current_w;
    int current_h;
    int btnOffset;

    SDL_FRect gameRect;
    Button allButtons[LEVELTILE_MAX];
}EditorState;
typedef struct{
    float x;
    float y;
    int scrlWheel;
    bool rMouseBtn;
    bool mMouseBtn;
    bool lMouseBtn;
}MouseState;
extern MouseState mouseState;
#endif