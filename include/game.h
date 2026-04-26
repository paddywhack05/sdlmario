
#ifndef GAME_H_
#define GAME_H_

#include<SDL3/SDL.h>
extern SDL_FRect baseMarioSprite;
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
    int x;
    int y;
    int w;
    int h;
    float xAcceleration;
    float yAcceleration;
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