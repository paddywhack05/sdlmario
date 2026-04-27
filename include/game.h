
#ifndef GAME_H_
#define GAME_H_
#define subpixel 0.0625
#include<SDL3/SDL.h>
extern SDL_FRect baseMarioSprite;
extern SDL_Color bgColor;
extern SDL_Color marioColor;
extern SDL_Color tileColor;
typedef struct
{
    char name[20];
    int health;
    int state;
    int x;
    int y;
}Enemy;
typedef struct
{
    int lives;
    int state;
    float x;
    float y;
    int w;
    int h;
    float xSpeed;
    float ySpeed;
    bool isBig;
    bool hasFire;
    bool grounded;
}Player;
typedef struct
{
    int timer;
    Enemy enemyList[5];

}game_t;

#endif